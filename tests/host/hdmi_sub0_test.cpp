#include "../../native/phase2-hdmi-sub0/session.h"
#include <cassert>
#include <cstdio>
#include <vector>

using namespace inset;
struct Fake : Platform {
    bool main = false, sub = false, replaced = false, released = false, trace = false;
    bool lost = false, reject = false, cancel = false, duplicate = false, takeover = false;
    int disconnects = 0, waits = 0;
    std::vector<std::string> steps;
    std::string reserve() override { steps.push_back("reserve"); return "pane1"; }
    std::string acquire() override {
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
    bool finish() override { return true; }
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
int main(int argc, char**) {
    assert(inspect(R"({"returnValue":true,"video":[{"sink":"MAIN","connected":false}]})") == State::Unknown);
    assert(inspect(R"({"returnValue":true,"video":[{"sink":"MAIN","context":"","connected":false},
        {"sink":"SUB0","context":"pending","connected":false}]})") == State::Busy);
    Fake good;
    good.trace = argc == 2;
    assert(attempt(good) == Result::ObservedInterval && good.released && good.waits == 8);
    assert((good.steps == std::vector<std::string>{"reserve","register","connect","setVideoData",
                                                  "setDisplayWindow","disconnect","unregister"}));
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
