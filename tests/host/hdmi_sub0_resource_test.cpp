// Exercise the packaged direct client on a private GLib context. No LS2 bus.
#include "../../native/phase2-hdmi-sub0/ls2.h"
#include <cassert>

struct LSMessage {
    LSMessageToken token;
    std::string text;
    const char* sender = ":media";
};
namespace {
LSHandle resource;
GMainContext* context;
LSFilterFunc notify;
void* receiver;
void (*lost)(LSHandle*,void*);
void* lostData;
std::string instance, scenario, steps;
LSMessageToken serial;
#ifdef SUB0_PICTURE
unsigned confirmations;
bool trace;
#endif
constexpr char success[] = R"({"returnValue":true,"mediaId":"_own1","errorCode":0,"errorText":"No Error"})";
constexpr char ok[] = R"({"returnValue":true})";
constexpr char mainRow[] = R"({"id":"prior","resource":[{"resource":"MAIN_SCALER","index":0}]})";
constexpr char units[] = R"([{"resource":"SUB_SCALER","index":2},{"resource":"SUB_SCALER","index":1},{"resource":"SUB_SCALER","index":0}])";
constexpr char notice[] = R"({"connectionId":"_own1","state":true,"resources":[{"resource":"SUB_SCALER","qty":1,"index":2},{"resource":"SUB_SCALER","qty":1,"index":1},{"resource":"SUB_SCALER","qty":1,"index":0}]})";

void deliver(LSFilterFunc fn, void* data, LSMessage m) {
    struct Event { LSFilterFunc fn; void* data; LSMessage msg; };
    auto* source = g_idle_source_new();
    g_source_set_callback(source, [](void* raw) {
        auto& e = *static_cast<Event*>(raw);
        assert(e.fn(&resource, &e.msg, e.data));
        return 0;
    }, new Event{fn,data,m}, [](void* p) { delete static_cast<Event*>(p); });
    assert(g_source_attach(source,context));
    g_source_unref(source);
}
std::string snapshot(char phase) {
#ifdef SUB0_PICTURE
    if (scenario!="main-owner") {
        if (phase=='D') return R"({"data":"pipeline empty","errorCode":0,"returnValue":true,"errorText":"No Error","mediaId":"<anonymous>"})";
        const bool held = phase=='H' && !(scenario=="lost-lease" && confirmations==7);
        std::string rows = R"([{"id":"_own1","resource":)" + std::string(held ? units : "[]") + "}";
        if (scenario=="new-main" && confirmations>=7) rows += "," + std::string(mainRow);
        return rows + "]";
    }
#endif
    std::string other = mainRow;
    if ((phase=='V' && scenario=="drift") || (phase=='H' && scenario=="changed"))
        other.replace(other.find("prior"),5,"other");
    if (phase=='B' && scenario=="busy") other.replace(other.find("MAIN"),4,"SUB");
    if (phase=='B' && scenario=="denied") return R"({"returnValue":false})";
    if (scenario=="idle" && phase=='D') return "[]";
    if ((phase=='D' && scenario!="lingering") || (phase=='E' && scenario=="vanished"))
        return "[" + other + "]";
    const bool held = phase=='H' || (phase=='E' && (scenario=="retained" || scenario=="rejected"));
    auto list = held ? std::string(units) : "[]";
    if (phase=='H' && scenario=="partial") list=R"([{"resource":"SUB_SCALER","index":2}])";
    if (phase=='H' && scenario=="nested") list.insert(2,R"("index":0,)");
    std::string own = R"({"id":"_own1","resource":)" + list + "}";
    if (phase=='B' && scenario=="duplicate") other=own;
    if (scenario=="idle") return "[" + own + "]";
    return "[" + other + "," + own + "]";
}
}
extern "C" {
void LSErrorInit(LSError*) {}
void LSErrorFree(LSError*) {}
bool LSRegisterPubPriv(const char* name, LSHandle** out, bool pub, LSError*) {
    assert(!pub && steps.empty());
    instance=name;
    *out=&resource;
    return true;
}
const char* LSHandleGetName(LSHandle*) { return instance.c_str(); }
bool LSRegisterCategory(LSHandle*,const char* path,LSMethod* methods,LSSignal*,LSProperty*,LSError*) {
    assert(!std::strcmp(path,"/") && !std::strcmp(methods[0].name,"acquireComplete") && !methods[1].name);
    notify=methods[0].function;
    return scenario!="handler";
}
bool LSCategorySetData(LSHandle*,const char*,void* data,LSError*) { receiver=data; return true; }
bool LSSetDisconnectHandler(LSHandle*,void(*fn)(LSHandle*,void*),void* data,LSError*) {
    lost=fn; lostData=data; return true;
}
bool LSGmainContextAttach(LSHandle*,GMainContext* c,LSError*) { context=c; return true; }
const char* LSMessageGetCategory(LSMessage*) { return "/"; }
const char* LSMessageGetMethod(LSMessage*) { return "acquireComplete"; }
const char* LSMessageGetPayload(LSMessage* m) { return m->text.c_str(); }
const char* LSMessageGetSender(LSMessage* m) { return m->sender; }
const char* LSMessageGetSenderServiceName(LSMessage*) { return "com.webos.media"; }
LSMessageToken LSMessageGetResponseToken(LSMessage* m) { return m->token; }
bool LSMessageIsHubErrorMessage(LSMessage*) { return false; }
bool LSCall(LSHandle*,const char* uri,const char* body,LSFilterFunc fn,void* data,LSMessageToken* token,LSError*) {
    assert(!std::strcmp(uri,"luna://com.webos.media/subscribe") && !std::strcmp(body,R"({"mediaId":"_own1"})"));
    steps+='S';
    *token=++serial;
    deliver(fn,data,{serial,R"({"subscription":true})"});
    if (scenario!="ack") deliver(fn,data,{serial,success});
    return true;
}
bool LSCallOneReply(LSHandle*,const char* uri,const char* body,LSFilterFunc fn,void* data,
                    LSMessageToken* token,LSError*) {
    const std::string method=uri;
#ifdef SUB0_PICTURE
    if (trace) std::printf("%s %s\n",method.substr(method.rfind('/')+1).c_str(),body);
#endif
    *token=++serial;
    if (method=="luna://com.webos.media/registerPipeline") {
        steps+='R';
        deliver(fn,data,{serial,R"({"connectionId":"_own1"})"});
    } else if (method=="luna://com.webos.media/getActivePipelines") {
        assert(!std::strcmp(body,"{}"));
        const char phase = steps.back()=='S' ? 'B' : steps.back()=='B' ? 'V' :
                           steps.back()=='A' || steps.back()=='H' ? 'H' : steps.back()=='L' ? 'E' : 'D';
#ifdef SUB0_PICTURE
        if (phase=='H') {
            ++confirmations;
            if (scenario=="lost-bus" && confirmations==7) { lost(&resource,lostData); return true; }
        }
#endif
        if (phase!='H' || steps.back()!='H') steps+=phase;
        if (phase=='B' && scenario=="timeout") return true;
        deliver(fn,data,{serial,snapshot(phase)});
    } else if (method=="luna://com.webos.media/tryAcquire") {
        assert(steps=="RSBV");
        assert(!std::strcmp(body,R"({"connectionId":"_own1","resources":"[{\"resource\":\"SUB_SCALER\",\"qty\":3}]"})"));
        steps+='A';
        if (scenario=="disconnect") { lost(&resource,lostData); return true; }
        LSMessage m{0,notice};
        if (scenario=="peer") m.sender=":other";
        if (scenario=="wrong-id") m.text.replace(m.text.find("_own1"),5,"other");
        if (scenario=="duplicate-unit") m.text[m.text.find("2")]='1';
        if (scenario=="early") deliver(notify,receiver,m);
        if (scenario!="lost-ack") deliver(fn,data,{serial,ok});
        if (scenario!="early" && scenario!="missing" && scenario!="late") deliver(notify,receiver,m);
        if (scenario=="twice") deliver(notify,receiver,m);
    } else if (method=="luna://com.webos.media/release") {
        assert(steps=="RSBVAH");
        assert(!std::strcmp(body,R"({"connectionId":"_own1","resources":"[{\"resource\":\"SUB_SCALER\",\"qty\":1,\"index\":0},{\"resource\":\"SUB_SCALER\",\"qty\":1,\"index\":1},{\"resource\":\"SUB_SCALER\",\"qty\":1,\"index\":2}]"})"));
        steps+='L';
        if (scenario=="send") return false;
        if (scenario!="lost-release")
            deliver(fn,data,{scenario=="stale" ? serial-1 : serial,scenario=="rejected" ? R"({"returnValue":false})" : ok});
    } else {
        assert(method=="luna://com.webos.media/unregisterPipeline" && !std::strcmp(body,R"({"connectionId":"_own1"})"));
        steps+='U';
        if (scenario=="late") deliver(notify,receiver,{0,notice});
        if (scenario!="lost-removal") deliver(fn,data,{serial,success});
    }
    return true;
}
bool LSCallCancel(LSHandle*,LSMessageToken token,LSError*) {
    assert(steps.find('U')!=std::string::npos && token);
    if (token==2) steps+='C';
    return true;
}
bool LSUnregister(LSHandle*,LSError*) { steps+='X'; return true; }
}
#ifdef SUB0_PICTURE
bool holding() { return steps=="RSBVAH"; }
int runPicture(inset::Platform& display,const std::string& name,bool verbose,bool& stopped) {
    steps.clear();
    serial=confirmations=0;
    trace=verbose;
    scenario=name;
    inset::Progress progress;
    inset::DirectClient client(progress,display);
    const int result=client.run([&] { return stopped; });
    if (result==85) {
        assert(holding()); // No release, unregister, cancellation or close.
        g_main_context_unref(context); // End the simulated process.
    } else if (result==80) {
        assert(steps.empty() || steps=="RSBVUDCX");
    } else if (result==81) {
        assert(steps=="RSBVAUDCX");
    } else {
        assert(steps=="RSBVAHLEUDCX");
        if (!result) assert(confirmations==16);
    }
    return result;
}
#else
static void check(const char* name,int expected,const char* order="RSBVAHLEUDCX") {
    steps.clear();
    serial=0;
    scenario=name;
    inset::Progress progress;
    inset::DirectClient client(progress);
    const int result=client.run([] {
        return (scenario=="back" && steps=="RSBV") || (scenario=="stop" && steps=="RSBVA");
    });
    if (result!=expected || steps!=order) std::fprintf(stderr,"%s %d %s\n",name,result,steps.c_str());
    assert(result==expected && steps==order);
}
int main() {
    check("normal",0);
    check("idle",0);
    check("early",0);
    check("handler",77,"X");
    check("ack",76,"RSUCX");
    for (auto s: {"denied","duplicate","busy","timeout"}) check(s,80,"RSBUCX");
    check("drift",80,"RSBVUDCX");
    check("back",26,"RSBVUDCX");
    check("stop",26);
    for (auto s: {"missing","late","lost-ack","wrong-id","duplicate-unit","peer","twice"}) check(s,81,"RSBVAUDCX");
    check("disconnect",79,"RSBVAX");
    for (auto s: {"changed","partial","nested"}) check(s,82,"RSBVAHUDCX");
    for (auto s: {"retained","vanished","rejected","lost-release","stale","send"}) check(s,83);
    check("lost-removal",79);
    check("lingering",84);
}
#endif
