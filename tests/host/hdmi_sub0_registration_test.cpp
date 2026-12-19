// Real registration code and GLib dispatch. No hub, display or media service.
#include "../../native/phase2-hdmi-sub0/ls2.h"
#include <cassert>
#include <sys/wait.h>

struct LSMessage {
    LSMessageToken token;
    const char* text;
    const char* sender = ":media";
    const char* service = "com.webos.media";
    bool hubError = false;
};
namespace {
enum class Case { Normal, Denied, WrongName, MissingID, UnsafeID, Back, SendFailed,
    OnlyAck, Reversed, DuplicateKey, WrongToken, WrongSender, WrongService, HubError,
    ExtraReply, LostRemoval, WrongID, Rejected, CancelFailed, CloseFailed, Disconnect };
Case scenario;
LSHandle resource;
GMainContext* context;
std::string instance, steps;
LSFilterFunc subscribed;
void* subscriptionData;
void (*lost)(LSHandle*,void*);
void* lostData;
constexpr char ack[] = R"({"subscription":true})";
constexpr char success[] = R"({"returnValue":true,"mediaId":"_own1","errorCode":0,"errorText":"No Error"})";

void deliver(LSFilterFunc fn, void* data, LSMessage message) {
    struct Delivery { LSFilterFunc fn; void* data; LSMessage message; };
    auto* source = g_idle_source_new();
    g_source_set_callback(source, [](void* raw) {
        auto& d = *static_cast<Delivery*>(raw);
        assert(g_main_context_is_owner(context));
        assert(d.fn(&resource, &d.message, d.data));
        return 0;
    }, new Delivery{fn,data,message}, [](void* raw) { delete static_cast<Delivery*>(raw); });
    assert(g_source_attach(source, context));
    g_source_unref(source);
}
}
extern "C" {
void LSErrorInit(LSError*) {}
void LSErrorFree(LSError*) {}
bool LSRegisterPubPriv(const char* name, LSHandle** out, bool pub, LSError*) {
    assert(!pub && steps.empty());
    instance = name;
    const std::string prefix = "com.webos.rm.client._";
    assert(instance.find(prefix)==0 && instance.size()==prefix.size()+14);
    steps += 'O';
    if (scenario==Case::Denied) return false;
    *out = &resource;
    return true;
}
const char* LSHandleGetName(LSHandle*) { return scenario==Case::WrongName ? inset::app : instance.c_str(); }
bool LSSetDisconnectHandler(LSHandle*, void(*fn)(LSHandle*,void*), void* arg, LSError*) {
    lost=fn; lostData=arg; return true;
}
bool LSGmainContextAttach(LSHandle*, GMainContext* c, LSError*) { context=c; return true; }
const char* LSMessageGetPayload(LSMessage* m) { return m->text; }
const char* LSMessageGetSender(LSMessage* m) { return m->sender; }
const char* LSMessageGetSenderServiceName(LSMessage* m) { return m->service; }
LSMessageToken LSMessageGetResponseToken(LSMessage* m) { return m->token; }
bool LSMessageIsHubErrorMessage(LSMessage* m) { return m->hubError; }
bool LSCallOneReply(LSHandle* h, const char* uri, const char* body, LSFilterFunc fn,
                    void* data, LSMessageToken* token, LSError*) {
    assert(h==&resource);
    if (steps=="O") {
        assert(!std::strcmp(uri,"luna://com.webos.media/registerPipeline"));
        assert(!std::strcmp(body,R"({"type":"media","appId":"","reserved":false})"));
        steps += 'R';
        *token=1;
        if (scenario!=Case::MissingID)
            deliver(fn,data,{1,scenario==Case::UnsafeID ? R"({"connectionId":"a/b"})" : R"({"connectionId":"_own1"})"});
    } else {
        assert(steps=="ORS" || (steps=="OR" && scenario==Case::Back));
        assert(!std::strcmp(uri,"luna://com.webos.media/unregisterPipeline"));
        assert(!std::strcmp(body,R"({"connectionId":"_own1"})"));
        steps += 'U';
        *token=3;
        if (scenario==Case::ExtraReply) deliver(subscribed,subscriptionData,{2,success});
        if (scenario!=Case::LostRemoval) {
            LSMessage msg{3,success};
            if (scenario==Case::WrongID)
                msg.text=R"({"returnValue":true,"mediaId":"other","errorCode":0,"errorText":"No Error"})";
            if (scenario==Case::Rejected)
                msg.text=R"({"returnValue":false,"mediaId":"_own1","errorCode":0,"errorText":"No Error"})";
            deliver(fn,data,msg);
        }
    }
    return true;
}
bool LSCall(LSHandle* h, const char* uri, const char* body, LSFilterFunc fn,
            void* data, LSMessageToken* token, LSError*) {
    assert(h==&resource && steps=="OR");
    assert(!std::strcmp(uri,"luna://com.webos.media/subscribe"));
    assert(!std::strcmp(body,R"({"mediaId":"_own1"})"));
    steps += 'S';
    if (scenario==Case::SendFailed) return false;
    subscribed=fn;
    subscriptionData=data;
    *token=2;
    if (scenario==Case::Disconnect) { lost(h,lostData); return true; }
    LSMessage first{2,ack}, second{2,success};
    if (scenario==Case::Reversed) std::swap(first,second);
    if (scenario==Case::DuplicateKey) first.text=R"({"subscription":false,"subscription":true})";
    if (scenario==Case::WrongToken) second.token=1;
    if (scenario==Case::WrongSender) second.sender=":different";
    if (scenario==Case::WrongService) second.service=nullptr;
    if (scenario==Case::HubError) second.hubError=true;
    deliver(fn,data,first);
    if (scenario!=Case::OnlyAck) deliver(fn,data,second);
    return true;
}
bool LSCallCancel(LSHandle* h, LSMessageToken token, LSError*) {
    assert(h==&resource);
    if (token==1) assert(scenario==Case::MissingID);
    else if (token==3) assert(scenario==Case::LostRemoval);
    else assert(token==2 && steps.find('U')!=std::string::npos);
    steps += 'C';
    return scenario!=Case::CancelFailed;
}
bool LSUnregister(LSHandle* h, LSError*) {
    assert(h==&resource);
    steps += 'X';
    return scenario!=Case::CloseFailed;
}
}
static void check(Case test, int expected, const char* order="ORSUCX") {
    scenario=test;
    steps.clear();
    inset::Progress progress;
    inset::DirectClient client(progress);
    const int result=client.run([] { return scenario==Case::Back && steps=="OR"; });
    assert(result==expected && steps==order);
}
int main() {
    check(Case::Normal,0);
    check(Case::Denied,77,"O");
    check(Case::WrongName,77,"OX");
    check(Case::MissingID,78,"ORCX");
    check(Case::UnsafeID,78,"ORX");
    check(Case::Back,26,"ORUX");
    check(Case::SendFailed,76,"ORSUX");
    for (auto test : {Case::OnlyAck, Case::Reversed, Case::DuplicateKey, Case::WrongToken,
                      Case::WrongSender, Case::WrongService, Case::HubError, Case::ExtraReply})
        check(test,76);
    check(Case::LostRemoval,79,"ORSUCCX");
    check(Case::WrongID,79);
    check(Case::Rejected,79);
    check(Case::CancelFailed,79);
    check(Case::Disconnect,79,"ORSX");
    const auto pid=fork();
    assert(pid>=0);
    if (!pid) { check(Case::CloseFailed,0); _exit(1); }
    int status;
    assert(waitpid(pid,&status,0)==pid && WIFEXITED(status) && WEXITSTATUS(status)==75);
}
