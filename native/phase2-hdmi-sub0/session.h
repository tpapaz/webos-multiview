#pragma once
#include <string>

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
#ifdef SUB0_REGISTRATION
enum class Reply { Registration, Acknowledgment, Success };
bool acceptReply(Reply expected, const std::string& text, std::string& id);
#endif
#ifdef SUB0_PICTURE
constexpr size_t traceLimit = 65536;
struct Registration {
    std::string id, trace;
};
bool confirmed(const Registration& registration, bool requireRemoval = false);
#endif
#ifdef SUB0_PICTURE
struct Platform {
    virtual Registration reserve() = 0;
    virtual std::string acquire() = 0;
    virtual bool release(const std::string& units) = 0;
    virtual bool finish() = 0;
    virtual std::string call(const char* method, const std::string& body, bool cleanup) = 0;
    virtual bool wait(int ms) = 0;
};
enum class Result { Blocked, Stopped, ObservedInterval, Unconfirmed, SubscriptionUnconfirmed };
Result attempt(Platform& device);
#endif
}
