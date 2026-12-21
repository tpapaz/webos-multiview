#pragma once
#include <string>
#ifdef SUB0_PICTURE
#include <functional>
#endif
#ifdef SUB0_RESOURCE
#include <map>
#if !defined(SUB0_REGISTRATION) && !defined(SUB0_PICTURE)
#error Resource checks require the direct registration client
#endif
#endif

namespace inset {
constexpr char app[] = "io.github.tpapaz.multiview.hdmisub";
constexpr char query[] = R"({"subscribe":false})";
inline std::string videoUri(const char* path) {
    return std::string("luna://com.webos.service.videooutput/") + path;
}
enum class State { Unknown, Rejected, Busy, Idle, Owned, MainChanged };
State inspect(const std::string& reply, const std::string& id = {});

#if defined(SUB0_REGISTRATION) && defined(SUB0_PICTURE)
#error Registration checks must exclude the picture controller
#endif
#if defined(SUB0_REGISTRATION) || defined(SUB0_PICTURE)
enum class Reply { Registration, Acknowledgment, Success };
bool acceptReply(Reply expected, const std::string& text, std::string& id);
#ifdef SUB0_RESOURCE
enum class Snapshot { Initial, Vacant, Held, Removed };
using MainOwners = std::map<int, std::string>;
bool inventory(const std::string& text, const std::string& id, Snapshot stage, MainOwners& main);
bool grant(const std::string& text, const std::string& id);
bool acknowledged(const std::string& text);
std::string scalerCommand(const std::string& id, bool release);
#endif
#endif
#ifdef SUB0_PICTURE
struct Platform {
    virtual std::string call(const char* method, const std::string& body, bool cleanup) = 0;
    virtual bool wait(int ms) = 0;
};
enum class Presentation { Blocked, Stopped, ObservedInterval, Unresolved };
Presentation present(Platform& device, const std::string& id, const std::function<bool()>& held);
#endif
}
