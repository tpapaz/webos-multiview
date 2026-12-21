#include "session.h"
#include <json-c/json.h>
#include <memory>
#ifdef SUB0_RESOURCE
#include <set>
#endif

namespace inset {
namespace {
using Value = json_object*;
using Json = std::unique_ptr<json_object, decltype(&json_object_put)>;
#ifdef SUB0_PICTURE
bool fieldCount(const std::string& line, int fields);
int fieldsIn(Value value) {
    int count = 0;
    if (json_object_is_type(value, json_type_object)) {
        json_object_iter entry;
        json_object_object_foreachC(value, entry) count += 1 + fieldsIn(entry.val);
    } else if (json_object_is_type(value, json_type_array)) {
        for (size_t i = 0; i < size_t(json_object_array_length(value)); ++i)
            count += fieldsIn(json_object_array_get_idx(value,i));
    }
    return count;
}
#endif
Json parse(const std::string& text, json_type type = json_type_object) {
    Json result(nullptr, json_object_put);
    if (text.empty() || text.size() > 16384 || text.find('\0') != std::string::npos) return result;
    std::unique_ptr<json_tokener, decltype(&json_tokener_free)> tok(json_tokener_new(), json_tokener_free);
    if (!tok) return result;
    json_tokener_set_flags(tok.get(), JSON_TOKENER_STRICT);
    result.reset(json_tokener_parse_ex(tok.get(), text.c_str(), static_cast<int>(text.size() + 1)));
    if (json_tokener_get_error(tok.get()) != json_tokener_success ||
        !json_object_is_type(result.get(), type)) result.reset();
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
#ifdef SUB0_PICTURE
    if (!root || reply.find("\\u0000") != std::string::npos ||
        !fieldCount(reply, fieldsIn(root.get()))) return State::Unknown;
#endif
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
// json-c keeps only the last copy of a key. Count every field separator
// against the objects actually validated, including nested resource units.
bool fieldCount(const std::string& line, int fields) {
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

#ifdef SUB0_RESOURCE
bool acknowledged(const std::string& text) {
    auto root = parse(text);
    return flag(root.get(), "returnValue") && fieldCount(text, 1);
}

static bool subUnit(Value unit, unsigned& mask) {
    auto index = field(unit, "index", json_type_int);
    if (!index || !matches(unit, "resource", "SUB_SCALER")) return false;
    const auto n = json_object_get_int64(index);
    if (n < 0 || n > 2 || (mask & (1u << n))) return false;
    mask |= 1u << n;
    return true;
}

bool grant(const std::string& text, const std::string& id) {
    auto root = parse(text);
    auto units = field(root.get(), "resources", json_type_array);
    if (!units || json_object_array_length(units) != 3 || !flag(root.get(), "state") ||
        !matches(root.get(), "connectionId", id) || !fieldCount(text, 3 + 3*3) ||
        text.find('\\') != std::string::npos) return false;
    unsigned mask = 0;
    for (int i = 0; i < 3; ++i) {
        auto unit = json_object_array_get_idx(units, i);
        auto qty = field(unit, "qty", json_type_int);
        if (!qty || json_object_get_int64(qty) != 1 || !subUnit(unit, mask)) return false;
    }
    return mask == 7;
}

bool inventory(const std::string& text, const std::string& id, Snapshot stage, MainOwners& main) {
    if (!validId(id) || text.find("\\u0000") != std::string::npos) return false;
    auto rows = parse(text, json_type_array);
#ifdef SUB0_PICTURE
    // The saved C1 server returns an object after the last row disappears.
    // It can never confirm an empty *registered* row or a grant.
    if (!rows && stage == Snapshot::Removed && main.empty()) {
        auto last = parse(text);
        auto code = field(last.get(), "errorCode", json_type_int);
        return code && json_object_get_int64(code)==0 && flag(last.get(), "returnValue") &&
               matches(last.get(), "errorText", "No Error") && matches(last.get(), "mediaId", "<anonymous>") &&
               matches(last.get(), "data", "pipeline empty") && fieldCount(text, 5);
    }
#endif
    if (!rows) return false;
    std::set<std::string> ids;
    MainOwners owners;
    unsigned mask = 0;
    int fields = 0;
    for (size_t i = 0; i < size_t(json_object_array_length(rows.get())); ++i) {
        auto row = json_object_array_get_idx(rows.get(), i);
        auto key = field(row, "id", json_type_string);
        auto units = field(row, "resource", json_type_array);
        if (!key || !units) return false;
        std::string owner(json_object_get_string(key), json_object_get_string_len(key));
        if (!validId(owner) || !ids.insert(owner).second) return false;
        fields += json_object_object_length(row);
        for (size_t j = 0; j < size_t(json_object_array_length(units)); ++j) {
            auto unit = json_object_array_get_idx(units, j);
            auto name = field(unit, "resource", json_type_string);
            auto index = field(unit, "index", json_type_int);
            if (!name || !json_object_get_string_len(name) || !index ||
                json_object_object_length(unit) != 2) return false;
            fields += 2;
            const auto n = json_object_get_int64(index);
            if (n < 0 || n > INT32_MAX) return false;
            if (owner == id) {
                if (!subUnit(unit, mask)) return false;
            } else if (matches(unit, "resource", "SUB_SCALER")) return false;
            else if (matches(unit, "resource", "MAIN_SCALER") && !owners.emplace(n, owner).second)
                return false;
        }
    }
    if (!fieldCount(text, fields) || ids.count(id) != (stage != Snapshot::Removed) ||
        mask != (stage == Snapshot::Held ? 7u : 0u)) return false;
    if (stage == Snapshot::Initial) main.swap(owners);
    else if (main != owners) return false;
    return true;
}

std::string scalerCommand(const std::string& id, bool release) {
    // The server expects a JSON string containing the array. Never forward
    // notification data or accept a caller-selected resource or quantity.
    std::string body = "{\"connectionId\":\"" + id + R"(","resources":"[)";
    if (release) {
        for (char index : {'0','1','2'}) {
            if (index != '0') body += ',';
            body += R"({\"resource\":\"SUB_SCALER\",\"qty\":1,\"index\":)";
            body += index;
            body += '}';
        }
    } else body += R"({\"resource\":\"SUB_SCALER\",\"qty\":3})";
    return body + R"(]"})";
}
#endif
bool acceptReply(Reply expected, const std::string& text, std::string& id) {
    auto root = parse(text);
    auto payload = root.get();
    if (!payload || !fieldCount(text, json_object_object_length(payload)) || text.find('\\') != std::string::npos) return false;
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
#endif

#ifdef SUB0_PICTURE
Presentation present(Platform& device, const std::string& id, const std::function<bool()>& held) {
    auto state = [&](bool cleanup = false) {
        return inspect(device.call("getStatus", query, cleanup), id);
    };
    if (!validId(id) || state() != State::Idle || !held()) return Presentation::Blocked;
    const auto context = "\"context\":\"" + id + "\"";
    const auto sink = context + R"(,"sink":"SUB0")";
    const auto source = "{" + sink + R"(,"source":"HDMI","sourcePort":3})";
    auto ok = [&](const char* method, const std::string& body, bool cleanup = false) {
        const auto text = device.call(method, body, cleanup);
        auto reply = parse(text);
        return flag(reply.get(), "returnValue") && fieldCount(text, json_object_object_length(reply.get()));
    };
    if (!ok("register", "{" + context + ",\"appId\":\"" + app + "\"}"))
        return Presentation::Unresolved;

    // Unregister is never a substitute for disconnect. Check vacancy
    // both before removing this context and before returning the lease.
    auto remove = [&](Presentation result) {
        if (!held() || state(true) != State::Idle ||
            !ok("unregister", "{" + context + "}", true) ||
            state(true) != State::Idle || !held()) return Presentation::Unresolved;
        return result;
    };
    if (!held() || state() != State::Idle) return remove(Presentation::Blocked);
    const auto text = device.call("connect", source, false);
    auto reply = parse(text);
    auto plane = field(reply.get(), "planeID", json_type_int);
    bool displaced = false;
    auto owned = [&] {
        if (!held()) return false;
        const auto snapshot = state();
        displaced = snapshot == State::Busy || snapshot == State::Idle;
        return snapshot == State::Owned;
    };
    bool running = flag(reply.get(), "returnValue") && plane && json_object_get_int64(plane) >= 0 &&
        fieldCount(text, json_object_object_length(reply.get())) &&
        owned() && ok("setVideoData", "{" + sink +
            R"(,"contentType":"HDMI","width":1920,"height":1080,"frameRate":60,"scanType":"progressive"})") &&
        owned() && ok("display/setDisplayWindow", "{" + sink +
            R"(,"fullScreen":false,"displayOutput":{"x":480,"y":270,"width":960,"height":540}})");
    for (int i = 0; running && i < 8; ++i) running = owned() && device.wait(750);

    // Reconcile even a missing connect reply. Never act on a replacement.
    if (displaced || !held()) return Presentation::Unresolved;
    const auto before = state(true);
    if (before != State::Owned && before != State::MainChanged) return Presentation::Unresolved;
    const bool acknowledged = ok("disconnect", source, true);
    const auto after = state(true);
    if (!acknowledged || after != State::Idle) return Presentation::Unresolved;
    return remove(running && before == State::Owned ? Presentation::ObservedInterval : Presentation::Stopped);
}
#endif
}
