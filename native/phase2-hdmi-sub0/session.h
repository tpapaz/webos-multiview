#pragma once
#include <string>

namespace inset {
constexpr char app[] = "io.github.tpapaz.multiview.hdmisub";
constexpr char query[] = R"({"subscribe":false})";
enum class State { Unknown, Busy, Idle, Owned, MainChanged };
State inspect(const std::string& reply, const std::string& id = {});

#ifdef SUB0_PICTURE
struct Platform {
    virtual std::string reserve() = 0;
    virtual std::string acquire() = 0;
    virtual bool release(const std::string& units) = 0;
    virtual bool finish() = 0;
    virtual std::string call(const char* method, const std::string& body, bool cleanup) = 0;
    virtual bool wait(int ms) = 0;
};
enum class Result { Blocked, Stopped, ObservedInterval, Unconfirmed };
Result attempt(Platform& device);
#endif
}
