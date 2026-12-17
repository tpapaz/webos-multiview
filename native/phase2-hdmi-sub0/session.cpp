#include "session.h"
#include <json-c/json.h>
#include <memory>

namespace inset {
namespace {
using Value = json_object*;
using Json = std::unique_ptr<json_object, decltype(&json_object_put)>;
Json parse(const std::string& text) {
    Json result(nullptr, json_object_put);
    if (text.empty() || text.size() > 16384 || text.find('\0') != std::string::npos) return result;
    std::unique_ptr<json_tokener, decltype(&json_tokener_free)> tok(json_tokener_new(), json_tokener_free);
    if (!tok) return result;
    json_tokener_set_flags(tok.get(), JSON_TOKENER_STRICT);
    result.reset(json_tokener_parse_ex(tok.get(), text.c_str(), static_cast<int>(text.size() + 1)));
    if (json_tokener_get_error(tok.get()) != json_tokener_success ||
        !json_object_is_type(result.get(), json_type_object)) result.reset();
    return result;
}
Value field(Value obj, const char* key, json_type type) {
    Value v = nullptr;
    return obj && json_object_object_get_ex(obj, key, &v) && json_object_is_type(v, type) ? v : nullptr;
}
bool flag(Value obj, const char* key) {
    return json_object_get_boolean(field(obj, key, json_type_boolean));
}
bool matches(Value obj, const char* key, const std::string& expected) {
    Value v = field(obj, key, json_type_string);
    return v && size_t(json_object_get_string_len(v)) == expected.size() &&
           expected == json_object_get_string(v);
}
}

State inspect(const std::string& reply, const std::string& id) {
    auto root = parse(reply);
    Value video = field(root.get(), "video", json_type_array);
    if (!flag(root.get(), "returnValue") || !video) return State::Unknown;
    Value main = nullptr, sub = nullptr;
    for (size_t i = 0; i < size_t(json_object_array_length(video)); ++i) {
        Value row = json_object_array_get_idx(video, i);
        if (!matches(row, "sink", "MAIN") && !matches(row, "sink", "SUB0")) continue;
        auto& slot = matches(row, "sink", "MAIN") ? main : sub;
        if (slot || !field(row, "connected", json_type_boolean)) return State::Unknown;
        slot = row;
    }
    if (!main || !sub) return State::Unknown;
    auto vacant = [](Value row) {
        return !flag(row, "connected") && (matches(row,"context","") || matches(row,"context","unknown"));
    };
    const bool busy = !vacant(main);
    if (!flag(sub, "connected")) return !busy && vacant(sub) ? State::Idle : State::Busy;
    Value port = field(sub, "connectedSourcePort", json_type_int);
    if (id.empty() || !matches(sub, "context", id) || !matches(sub, "appId", app) ||
        !matches(sub, "connectedSource", "HDMI") || !port || json_object_get_int(port) != 3)
        return State::Busy;
    return busy ? State::MainChanged : State::Owned;
}

#ifdef SUB0_PICTURE
namespace {
std::string checkedUnits(const std::string& response, const std::string& id) {
    auto root = parse(response);
    auto units = field(root.get(), "resources", json_type_array);
    if (!units || !flag(root.get(), "state") || !matches(root.get(), "connectionId", id) ||
        json_object_array_length(units) != 3) return {};
    unsigned mask = 0;
    for (int i = 0; i < 3; ++i) {
        auto unit = json_object_array_get_idx(units, i);
        auto index = field(unit, "index", json_type_int);
        if (!index || !matches(unit, "resource", "SUB_SCALER") ||
            json_object_get_int(field(unit, "qty", json_type_int)) != 1) return {};
        const int n = json_object_get_int(index);
        if (n < 0 || n > 2) return {};
        mask |= 1u << n;
    }
    return mask == 7 ? json_object_to_json_string(units) : "";
}
}

Result attempt(Platform& device) {
    auto status = [&](const std::string& id, bool cleanup = false) {
        return inspect(device.call("getStatus", query, cleanup), id);
    };
    if (status("") != State::Idle) return Result::Blocked;
    const auto id = device.reserve();
    if (id.empty() || id.size() > 128 ||
        id.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._:-") != std::string::npos)
        return device.finish() ? Result::Blocked : Result::Unconfirmed;
    const auto units = checkedUnits(device.acquire(), id);
    if (units.empty()) {
        device.finish();
        return Result::Unconfirmed;
    }
    const auto context = "\"context\":\"" + id + "\"";
    const auto sink = context + R"(,"sink":"SUB0")";
    const auto source = "{" + sink + R"(,"source":"HDMI","sourcePort":3})";
    auto ok = [&](const char* method, const std::string& body, bool cleanup = false) {
        return flag(parse(device.call(method, body, cleanup)).get(), "returnValue");
    };
    auto finish = [&](Result result) {
        if (!device.release(units) || !device.finish()) return Result::Unconfirmed;
        return result;
    };
    if (status("") != State::Idle) return finish(Result::Blocked);
    if (!ok("register", "{" + context + ",\"appId\":\"" + app + "\"}"))
        return finish(Result::Unconfirmed);
    auto remove = [&](Result result) {
        if (!ok("unregister", "{" + context + "}", true)) return Result::Unconfirmed;
        return finish(result);
    };
    if (status("") != State::Idle) return remove(Result::Blocked);
    auto reply = parse(device.call("connect", source, false));
    auto owned = [&] { return status(id) == State::Owned; };
    bool running = flag(reply.get(), "returnValue") && field(reply.get(), "planeID", json_type_int) &&
        owned() && ok("setVideoData", "{" + sink +
            R"(,"contentType":"HDMI","width":1920,"height":1080,"frameRate":60,"scanType":"progressive"})") &&
        owned() && ok("setDisplayWindow", "{" + sink +
            R"(,"fullScreen":false,"displayOutput":{"x":480,"y":270,"width":960,"height":540}})");
    for (int i = 0; running && i < 8; ++i) running = owned() && device.wait(750);

    // Reconcile even a lost connect reply. Never act on a replacement.
    const auto state = status(id, true);
    if (state != State::Owned && state != State::MainChanged) return Result::Unconfirmed;
    if (!ok("disconnect", source, true) || status(id, true) != State::Idle)
        return Result::Unconfirmed;
    return remove(running && state == State::Owned ? Result::ObservedInterval : Result::Stopped);
}
#endif
}
