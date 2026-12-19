#include "../../native/phase2-hdmi-sub0/session.h"
#include <cassert>
#include <cstdio>
#include <vector>

using namespace inset;
// Synthetic LS2 endpoints. Bodies follow the two separate responses emitted
// in the saved upDisconnect replay, before the resource request.
static const std::string exchange =
    R"({"type":"call","transport":"TX","sender":"com.webos.rm.client._test","destination":"com.webos.media","senderUniqueName":":a","destinationUniqueName":":b","token":1,"method":"registerPipeline","payload":{"type":"media","appId":"","reserved":false}})" "\n"
    R"({"type":"return","transport":"RX","senderUniqueName":":b","destinationUniqueName":":a","replyToken":1,"payload":{"connectionId":"pane1"}})" "\n"
    R"({"type":"call","transport":"TX","sender":"com.webos.rm.client._test","destination":"com.webos.media","senderUniqueName":":a","destinationUniqueName":":b","token":2,"method":"subscribe","payload":{"mediaId":"pane1"}})" "\n"
    R"({"type":"return","transport":"RX","senderUniqueName":":b","destinationUniqueName":":a","replyToken":2,"payload":{"subscription":true}})" "\n"
    R"({"type":"return","transport":"RX","senderUniqueName":":b","destinationUniqueName":":a","replyToken":2,"payload":{"returnValue":true,"mediaId":"pane1","errorCode":0,"errorText":"No Error"}})" "\n";

struct Fake : Platform {
    bool main = false, sub = false, replaced = false, released = false, trace = false;
    bool lost = false, reject = false, cancel = false, duplicate = false, takeover = false;
    int disconnects = 0, waits = 0, acquisitions = 0, finishes = 0;
    Registration registration{"pane1",exchange};
    std::vector<std::string> steps;
    Registration reserve() override { steps.push_back("reserve"); return registration; }
    std::string acquire() override {
        ++acquisitions;
        return std::string(R"({"state":true,"connectionId":"pane1","resources":[
            {"resource":"SUB_SCALER","qty":1,"index":2},
            {"resource":"SUB_SCALER","qty":1,"index":1},
            {"resource":"SUB_SCALER","qty":1,"index":)") + (duplicate ? "1" : "0") + "}]}";
    }
    bool release(const std::string&) override {
        assert(!sub && steps.back() == "unregister");
        released = true;
        return true;
    }
    bool finish() override { ++finishes; return true; }
    bool wait(int) override {
        ++waits;
        if (takeover) main = true;
        return !cancel;
    }
    std::string call(const char* method, const std::string& body, bool cleanup) override {
        const std::string op(method);
        if (op == "getStatus") {
            std::string status = R"({"returnValue":true,"video":[{"sink":"MAIN","context":"","connected":)";
            status += main ? "true" : "false";
            status += R"(},{"sink":"SUB0","connected":)";
            status += sub ? "true" : "false";
            status += R"(,"connectedSource":"HDMI","connectedSourcePort":3,"appId":")";
            status += app;
            status += R"(","context":")";
            status += !sub ? "unknown" : replaced && waits ? "replacement" : "pane1";
            return status + "\"}]}";
        }
        if (trace) std::printf("%s %s\n", method, body.c_str());
        steps.push_back(op);
        assert(body.find("MAIN") == std::string::npos);
        if (op == "connect") {
            assert(body.find("\"sourcePort\":3") != std::string::npos);
            sub = true;
            return R"({"returnValue":true,"planeID":44})";
        }
        if (op == "disconnect") {
            assert(cleanup && !released && ++disconnects == 1);
            if (reject) return R"({"returnValue":false})";
            sub = false;
            if (lost) return {};
        }
        return R"({"returnValue":true})";
    }
};
static void blocked(const std::string& trace, const std::string& id = "pane1") {
    Fake device;
    device.registration = {id,trace};
    assert(attempt(device) == Result::SubscriptionUnconfirmed);
    assert(device.acquisitions == 0 && device.finishes == 1 && !device.released);
    assert(device.steps == std::vector<std::string>{"reserve"});
}
static std::string changed(const std::string& key, const std::string& value) {
    auto text = exchange;
    return text.replace(text.rfind(key), key.size(), value);
}
int main(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]) == "--replay") {
        Fake replay;
        replay.registration.trace.clear();
        int c;
        while ((c = std::getchar()) != EOF && replay.registration.trace.size() <= traceLimit)
            replay.registration.trace += static_cast<char>(c);
        const auto result = attempt(replay);
        assert(replay.finishes == 1 && replay.acquisitions <= 1);
        assert(result == (replay.acquisitions ? Result::ObservedInterval : Result::SubscriptionUnconfirmed));
        std::printf("%d %d\n", replay.acquisitions, replay.finishes);
        return 0;
    }
    blocked("");
    blocked(exchange,"newer");
    blocked(exchange.substr(0,exchange.rfind("{\"type\"")));
    blocked(exchange.substr(exchange.find('\n')+1));
    blocked(exchange + exchange);
    blocked(exchange + "{");
    blocked(std::string(traceLimit+1,' ') + exchange);
    blocked(changed("\"subscription\":true","\"subscription\":false"));
    blocked(changed("\"subscription\":true","\"subscription\":false,\"subscription\":true"));
    blocked(changed("\"replyToken\":2","\"replyToken\":9,\"replyToken\":2"));
    blocked(changed("\"returnValue\":true","\"returnValue\":\"true\""));
    blocked(changed("\"errorCode\":0","\"errorCode\":3"));
    blocked(changed("\"return\"","\"error\""));
    blocked(changed("\"replyToken\":2","\"replyToken\":1"));
    blocked(changed("\"mediaId\":\"pane1\"","\"mediaId\":\"stale\""));
    blocked(changed("\"connectionId\":\"pane1\"","\"connectionId\":\"old\""));
    blocked(changed("\"subscription\":true","\"subscribed\":true"));
    blocked(changed(":a",":different"));
    blocked(changed("_test","_other"));
    Fake copies;
    const auto last = exchange.rfind("{\"type\"");
    copies.registration.trace += changed("\"RX\"","\"TX\"").substr(last);
    assert(attempt(copies) == Result::ObservedInterval && copies.acquisitions == 1);
    // A successful local unregister is insufficient. The saved C1 server
    // replies with mediaId even though the request uses connectionId.
    const std::string removal =
        R"({"type":"call","transport":"TX","sender":"com.webos.rm.client._test","destination":"com.webos.media","senderUniqueName":":a","destinationUniqueName":":b","token":3,"method":"unregisterPipeline","payload":{"connectionId":"pane1"}})" "\n"
        R"({"type":"return","transport":"RX","senderUniqueName":":b","destinationUniqueName":":a","replyToken":3,"payload":{"returnValue":true,"mediaId":"pane1","errorCode":0,"errorText":"No Error"}})" "\n";
    auto closed = [&](const std::string& tail) { return confirmed({"pane1",exchange+tail},true); };
    assert(closed(removal) && !closed("") && !closed(removal.substr(0,removal.find('\n')+1)));
    assert(!closed(removal+removal) && !closed(removal.substr(removal.find('\n')+1)));
    auto invalidRemoval = [&](const std::string& key, const std::string& value) {
        auto wrong = removal;
        wrong.replace(wrong.rfind(key),key.size(),value);
        assert(!closed(wrong));
    };
    invalidRemoval("pane1","stale");
    invalidRemoval(":a",":other");
    invalidRemoval("true","false");
    invalidRemoval("\"token\":3","\"token\":2");
    invalidRemoval("\"replyToken\":3","\"replyToken\":2");
    blocked(exchange+removal); // Never reuse an already-removed client in the picture lab.
    // A negative reply must remain distinct from an unusable status snapshot.
    assert(inspect(R"({"returnValue":false,"errorCode":1})") == State::Rejected);
    assert(inspect(R"({"returnValue":"false"})") == State::Unknown);
    assert(inspect(R"({"returnValue":true,"video":[{"sink":"MAIN","connected":false,"context":""},
        {"sink":"SUB0","connected":false,"context":"unknown"}]})") == State::Idle);
    assert(inspect(R"({"returnValue":true,"video":[{"sink":"MAIN","connected":false,"context":""},
        {"sink":"SUB0","connected":false,"context":""},{"sink":"SUB0","connected":true}]})") == State::Unknown);
    assert(inspect(R"({"returnValue":true,"video":[{"sink":"MAIN","connected":false}]})") == State::Unknown);
    assert(inspect(R"({"returnValue":true,"video":[{"sink":"MAIN","context":"","connected":false},
        {"sink":"SUB0","context":"pending","connected":false}]})") == State::Busy);
    Fake good;
    good.trace = argc == 2;
    assert(attempt(good) == Result::ObservedInterval && good.released && good.waits == 8 &&
           good.acquisitions == 1 && good.finishes == 1);
    assert((good.steps == std::vector<std::string>{"reserve","register","connect","setVideoData",
                                                  "display/setDisplayWindow","disconnect","unregister"}));
    assert(videoUri(good.steps[4].c_str()) ==
           "luna://com.webos.service.videooutput/display/setDisplayWindow");
    Fake busy;
    busy.main = true;
    assert(attempt(busy) == Result::Blocked && busy.steps.empty());
    Fake occupied;
    occupied.sub = true;
    assert(attempt(occupied) == Result::Blocked && occupied.steps.empty());
    Fake partial;
    partial.duplicate = true;
    assert(attempt(partial) == Result::Unconfirmed && partial.steps.size() == 1);
    Fake replaced;
    replaced.replaced = true;
    assert(attempt(replaced) == Result::Unconfirmed && !replaced.disconnects && !replaced.released);
    for (bool reject : {false,true}) {
        Fake pending;
        pending.reject = reject;
        pending.lost = !reject;
        assert(attempt(pending) == Result::Unconfirmed && pending.disconnects == 1 && !pending.released);
    }
    Fake cancel;
    cancel.cancel = true;
    assert(attempt(cancel) == Result::Stopped && cancel.released && cancel.waits == 1);
    Fake takeover;
    takeover.takeover = true;
    assert(attempt(takeover) == Result::Unconfirmed && takeover.waits == 1 && takeover.disconnects == 1);
}
