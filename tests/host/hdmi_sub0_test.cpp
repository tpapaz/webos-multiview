#include "../../native/phase2-hdmi-sub0/session.h"
#include <cassert>
#include <cstdio>

using namespace inset;
bool holding();
int runPicture(Platform&,const std::string&,bool,bool&);

struct Fake : Platform {
    std::string scenario;
    bool main = false, sub = false, stopped = false, trace = false;
    int disconnects = 0, waits = 0, removed = 0, writes = 0;
    bool wait(int ms) override {
        assert(holding() && sub && ms==750);
        if (trace) std::printf("wait %d\n",ms);
        ++waits;
        if (scenario=="takeover") main=true;
        stopped=scenario=="cancel";
        return !stopped;
    }
    std::string call(const char* method, const std::string& body, bool cleanup) override {
        const std::string op(method);
        if (trace) std::printf("%s %s\n",method,body.c_str());
        if (op=="getStatus") {
            // A scaler grant can arrive while a different display context still owns SUB0.
            const bool foreign = holding() && (scenario=="busy-after-grant" ||
                (scenario=="busy-after-register" && writes==1));
            if (foreign) sub=true;
            std::string status = R"({"returnValue":true,"video":[{"sink":"MAIN","context":"","connected":)";
            status += main ? "true" : "false";
            status += R"(},{"sink":"SUB0","connected":)";
            status += sub ? "true" : "false";
            status += R"(,"connectedSource":"HDMI","connectedSourcePort":3,"appId":")";
            status += app;
            status += R"(","context":")";
            if (!sub) status += disconnects && scenario=="stale" ? "_own1" : "unknown";
            else status += foreign || (waits && scenario=="replaced") ? "replacement" : "_own1";
            return status + "\"}]}";
        }
        ++writes;
        if (scenario=="busy-after-register") assert(op=="register" && writes==1);
        assert(holding() && body.find("MAIN")==std::string::npos);
        assert(body.find(R"("context":"_own1")")!=std::string::npos);
        if (op=="connect") {
            assert(!sub && !cleanup && body.find(R"("sourcePort":3)")!=std::string::npos);
            sub=true;
            if (scenario=="lost-connect") return {};
            return R"({"returnValue":true,"planeID":45})";
        }
        if (op=="display/setDisplayWindow") {
            assert(videoUri(method)=="luna://com.webos.service.videooutput/display/setDisplayWindow");
            if (scenario=="window") return R"({"returnValue":false})";
        }
        if (op=="disconnect") {
            assert(cleanup && sub && ++disconnects==1);
            if (scenario=="pending") return {};
            if (scenario=="reject") return R"({"returnValue":false,"errorCode":20})";
            sub=scenario=="still-on";
            if (scenario=="lost") return {};
            if (scenario=="duplicate") return R"({"returnValue":false,"returnValue":true})";
        }
        if (op=="unregister") {
            assert(cleanup && !sub && disconnects==1 && ++removed==1);
            if (scenario=="unregister") return {};
        }
        return R"({"returnValue":true})";
    }
};
static void check(const std::string& scenario,int expected,int disconnects,int removed,bool trace=false) {
    Fake d;
    d.trace=trace;
    d.main=scenario=="busy-main";
    d.sub=scenario=="busy-sub";
    d.scenario=scenario;
    const int result=runPicture(d,scenario,trace,d.stopped);
    if (trace) std::printf("result %d\n",result);
    assert(result==expected && d.disconnects==disconnects && d.removed==removed);
    if (!expected) assert(d.waits==8 && d.writes==6);
    if (expected==80 || expected==81) assert(!d.writes);
    if (scenario=="busy-after-grant") assert(d.sub && !d.writes);
    if (scenario=="busy-after-register") assert(d.sub && d.writes==1);
}
int main(int argc,char** argv) {
    MainOwners main;
    const std::string last=R"({"data":"pipeline empty","errorCode":0,"returnValue":true,"errorText":"No Error","mediaId":"<anonymous>"})";
    assert(inventory(last,"_own1",Snapshot::Removed,main));
    for (auto stage: {Snapshot::Initial,Snapshot::Vacant,Snapshot::Held})
        assert(!inventory(last,"_own1",stage,main));
    assert(!inventory(R"({"returnValue":true})","_own1",Snapshot::Removed,main));
    main.emplace(0,"other");
    assert(!inventory(last,"_own1",Snapshot::Removed,main));
    // A negative reply must remain distinct from an unusable status snapshot.
    assert(inspect(R"({"returnValue":false,"errorCode":1})") == State::Rejected);
    assert(inspect(R"({"returnValue":"false"})") == State::Unknown);
    assert(inspect(R"({"returnValue":true,"video":[{"sink":"MAIN","connected":false,"context":""},
        {"sink":"SUB0","connected":true,"connected":false,"context":"unknown"}]})") == State::Unknown);
    assert(inspect(R"({"returnValue":true,"video":[{"sink":"MAIN","connected":false,"context":""},
        {"sink":"SUB0","connected":false,"context":"unknown"}]})") == State::Idle);
    assert(inspect(R"({"returnValue":true,"video":[{"sink":"MAIN","connected":false,"context":""},
        {"sink":"SUB0","connected":false,"context":""},{"sink":"SUB0","connected":true}]})") == State::Unknown);
    assert(inspect(R"({"returnValue":true,"video":[{"sink":"MAIN","connected":false}]})") == State::Unknown);
    assert(inspect(R"({"returnValue":true,"video":[{"sink":"MAIN","context":"","connected":false},
        {"sink":"SUB0","context":"pending","connected":false}]})") == State::Busy);
    if (argc>1) assert(std::string(argv[1])=="--trace");
    auto run = [&](const std::string& scenario,int result,int disconnects,int removed) {
        const bool selected=argc==1 || scenario==(argc==2 ? "normal" : argv[2]);
        if (selected) check(scenario,result,disconnects,removed,argc>1);
    };
    run("normal",0,1,1);
    for (auto s: {"busy-main","busy-sub","main-owner"}) run(s,80,0,0);
    run("busy-after-grant",86,0,0);
    run("busy-after-register",85,0,0);
    run("missing",81,0,0);
    for (auto s: {"lost-lease","new-main","lost-bus","replaced"}) run(s,85,0,0);
    for (auto s: {"pending","reject","lost","still-on","stale","duplicate","takeover"}) run(s,85,1,0);
    run("unregister",85,1,1);
    run("cancel",26,1,1);
    run("window",86,1,1);
    run("lost-connect",86,1,1);
    run("lost-release",83,1,1);
    run("lost-removal",79,1,1);
}
