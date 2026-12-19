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

#ifndef SUB0_REGISTRATION
State inspect(const std::string& reply, const std::string& id) {
    auto root = parse(reply);
    if (!field(root.get(), "returnValue", json_type_boolean)) return State::Unknown;
    if (!flag(root.get(), "returnValue")) return State::Rejected;
    Value video = field(root.get(), "video", json_type_array);
    if (!video) return State::Unknown;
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

#endif
#if defined(SUB0_PICTURE) || defined(SUB0_REGISTRATION)
namespace {
#ifdef SUB0_PICTURE
std::string identifier(Value row, const char* key) {
    auto v = field(row, key, json_type_string);
    if (!v || json_object_get_string_len(v) > 192) return {};
    const std::string text = json_object_get_string(v);
    return matches(row, key, text) &&
           text.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._:+=/-") ==
               std::string::npos ? text : "";
}
#endif

// json-c keeps only the last copy of a key. Account for all separators,
// including the envelope when reading a picture-lab trace.
bool flatMessage(const std::string& line, Value row, Value payload) {
    if (!payload) return false;
    int fields = (row ? json_object_object_length(row) : 0) + json_object_object_length(payload);
    bool quoted = false;
    for (size_t i = 0; i < line.size(); ++i) {
        if (quoted && line[i] == '\\') ++i;
        else if (line[i] == '"') quoted = !quoted;
        else if (!quoted && line[i] == ':') --fields;
    }
    return fields == 0;
}
bool success(Value payload, const std::string& id) {
    auto error = field(payload,"errorCode",json_type_int);
    return error && json_object_get_int64(error) == 0 && flag(payload,"returnValue") &&
           matches(payload,"mediaId",id) && matches(payload,"errorText","No Error") &&
           json_object_object_length(payload) == 4;
}
bool validId(const std::string& id) {
    return !id.empty() && id.size() <= 128 &&
        id.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._:-") == std::string::npos;
}
}

#ifdef SUB0_REGISTRATION
bool acceptReply(Reply expected, const std::string& text, std::string& id) {
    auto root = parse(text);
    auto payload = root.get();
    if (!flatMessage(text, nullptr, payload) || text.find('\\') != std::string::npos) return false;
    if (expected == Reply::Registration) {
        auto value = field(payload, "connectionId", json_type_string);
        if (!id.empty() || !value || json_object_object_length(payload) != 1) return false;
        std::string current(json_object_get_string(value), json_object_get_string_len(value));
        if (!validId(current)) return false;
        id.swap(current);
        return true;
    }
    if (id.empty()) return false;
    if (expected == Reply::Acknowledgment)
        return json_object_object_length(payload) == 1 && flag(payload,"subscription");
    return success(payload, id);
}
#else
// The C wrapper consumes both subscription replies internally. Only accept
// the exchange for the ID read from this attempt's ResourceManagerClient.
bool confirmed(const Registration& registration, bool requireRemoval) {
    const auto& id = registration.id;
    const auto& trace = registration.trace;
    if (!validId(id) || trace.empty() || trace.size() > traceLimit || trace.back() != '\n') return false;
    std::string client, peer, name;
    int64_t opened = 0, subscribed = 0, removed = 0;
    // Both TX and RX can describe one message. Accept each copy once.
    unsigned seen[7]{}, next = 0, lines = 0;
    auto record = [&](unsigned stage, unsigned direction) {
        if (stage > next || (seen[stage] & direction)) return false;
        if (stage == next) ++next;
        seen[stage] |= direction;
        return true;
    };
    for (size_t pos = 0; pos < trace.size();) {
        const auto end = trace.find('\n', pos);
        const auto line = trace.substr(pos, end - pos);
        auto envelope = parse(line);
        pos = end + 1;
        auto row = envelope.get();
        const unsigned direction = matches(row,"transport","TX") ? 1 : matches(row,"transport","RX") ? 2 : 0;
        if (++lines > 64 || !row || !direction) return false;
        auto payload = field(row,"payload",json_type_object);
        const auto from = identifier(row,"senderUniqueName"), to = identifier(row,"destinationUniqueName");
        if (matches(row,"type","call")) {
            if (!matches(row,"destination","com.webos.media")) continue;
            const auto sender = identifier(row,"sender");
            const bool opening = matches(row,"method","registerPipeline");
            constexpr char prefix[] = "com.webos.rm.client._";
            if (opening && sender.find(prefix) == 0 && sender.size() >= sizeof(prefix)) {
                if (client.empty()) { client = from; peer = to; name = sender; }
            } else if (client.empty() || from != client) continue;
            auto token = field(row,"token",json_type_int);
            if (client.empty() || peer.empty() || client == peer || from != client || to != peer ||
                sender != name || !flatMessage(line,row,payload) || !token || json_object_get_int64(token) <= 0 ||
                json_object_get_int64(token) > UINT32_MAX) return false;
            const auto number = json_object_get_int64(token);
            if (opening) {
                if (json_object_object_length(payload) != 3 || !matches(payload,"type","media") || !matches(payload,"appId","") ||
                    !field(payload,"reserved",json_type_boolean) || flag(payload,"reserved") ||
                    (opened && number != opened) || !record(0,direction)) return false;
                opened = number;
            } else if (requireRemoval && matches(row,"method","unregisterPipeline")) {
                if (json_object_object_length(payload) != 1 || !matches(payload,"connectionId",id) ||
                    number == opened || number == subscribed || (removed && number != removed) ||
                    !record(5,direction)) return false;
                removed = number;
            } else {
                if (!matches(row,"method","subscribe") || json_object_object_length(payload) != 1 || !matches(payload,"mediaId",id) ||
                    number == opened || (subscribed && number != subscribed) || !record(2,direction)) return false;
                subscribed = number;
            }
        } else if (!client.empty() && from == peer && to == client) {
            auto token = field(row,"replyToken",json_type_int);
            if (!matches(row,"type","return") || !token || !flatMessage(line,row,payload)) return false;
            const auto number = json_object_get_int64(token);
            if (number == opened) {
                if (!matches(payload,"connectionId",id) || json_object_object_length(payload) != 1 ||
                    !record(1,direction)) return false;
            } else if ((subscribed && number == subscribed) || (removed && number == removed)) {
                if (number == subscribed && flag(payload,"subscription")) {
                    if (json_object_object_length(payload) != 1 || !record(3,direction)) return false;
                } else {
                    if (!success(payload, id) || !record(number == removed ? 6 : 4,direction)) return false;
                }
            } else return false;
        }
    }
    return next == (requireRemoval ? 7u : 5u);
}
#endif
#endif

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
    std::string id;
    {
        auto registration = device.reserve();
        if (!confirmed(registration)) {
            // No scaler request was made. Attempt unregister once, then let
            // the app close normally even if delivery cannot be verified.
            device.finish();
            return Result::SubscriptionUnconfirmed;
        }
        id.swap(registration.id);
    }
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
        owned() && ok("display/setDisplayWindow", "{" + sink +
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
