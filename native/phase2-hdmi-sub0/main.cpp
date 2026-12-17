#include "session.h"
#include <SDL.h>
#include <SDL_webOS.h>
#include <glib.h>
#include <luna-service2/lunaservice.h>
#include <atomic>
#include <csignal>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <unistd.h>
#ifdef SUB0_PICTURE
#include <ResourceManagerClient_c.h>
#endif

extern "C" bool LSRegisterPubPriv(const char*, LSHandle**, bool, LSError*);
namespace {
using namespace inset;
volatile sig_atomic_t stopping = 0;
void stop(int) { stopping = 1; }
std::atomic<bool> revoked{false};
struct Error {
    LSError value;
    Error() { LSErrorInit(&value); }
    ~Error() { LSErrorFree(&value); }
};
struct Reply {
    bool done = false;
    std::string payload;
    static bool receive(LSHandle*, LSMessage* message, void* data) {
        auto& self = *static_cast<Reply*>(data);
        const char* text = LSMessageGetPayload(message);
        if (text && strnlen(text, 16385) <= 16384) self.payload = text;
        self.done = true;
        return true;
    }
};
class Device
#ifdef SUB0_PICTURE
    final : public Platform
#endif
{
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    GMainContext* context = nullptr;
    LSHandle* handle = nullptr;
    Reply replies[32];
    unsigned count = 0;
    bool pressed = false;
    gint64 deadline = 0;
#ifdef SUB0_PICTURE
    const char* exported = nullptr;
    ResourceManagerClientHandle* resource = nullptr;
    bool registered = false;
#endif
    bool cancelled() {
        SDL_Event e{};
        for (int i = 0; i < 32 && SDL_PollEvent(&e); ++i) {
            if (e.type == SDL_QUIT || (e.type == SDL_WINDOWEVENT &&
                (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST || e.window.event == SDL_WINDOWEVENT_HIDDEN ||
                 e.window.event == SDL_WINDOWEVENT_MINIMIZED || e.window.event == SDL_WINDOWEVENT_CLOSE))) stopping = 1;
            if (e.type == SDL_KEYDOWN && !e.key.repeat) {
                const auto k = e.key.keysym.scancode;
                if (k == SDL_SCANCODE_ESCAPE || k == SDL_SCANCODE_AC_BACK ||
                    k == SDL_WEBOS_SCANCODE_BACK || k == SDL_WEBOS_SCANCODE_EXIT) stopping = 1;
                if (k == SDL_SCANCODE_RETURN) pressed = true;
            }
        }
        return stopping || revoked.load() || g_get_monotonic_time() >= deadline;
    }
public:
    bool start() {
        deadline = g_get_monotonic_time() + 20000000;
        setenv("EGL_PLATFORM","wayland",0);
        setenv("XDG_RUNTIME_DIR","/tmp/xdg",0);
        SDL_SetHint(SDL_HINT_WEBOS_ACCESS_POLICY_KEYS_BACK,"true");
        SDL_SetHint(SDL_HINT_WEBOS_ACCESS_POLICY_KEYS_EXIT,"true");
        if (SDL_Init(SDL_INIT_VIDEO)) return false;
        window = SDL_CreateWindow("MultiView SUB0", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                                   1920, 1080, SDL_WINDOW_FULLSCREEN);
        if (!window) return false;
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
        int w = 0, h = 0;
        SDL_GetWindowSize(window, &w, &h);
        if (!renderer || w != 1920 || h != 1080 || !draw(50,130,220)) return false;
        Error err;
        context = g_main_context_new();
        if (!context || !LSRegisterPubPriv(app, &handle, true, &err.value) ||
            !LSHandleGetName(handle) || std::strcmp(LSHandleGetName(handle),app) ||
            !LSGmainContextAttach(handle, context, &err.value)) return false;
        for (int i = 0; i < 100 && !(SDL_GetWindowFlags(window) & SDL_WINDOW_INPUT_FOCUS); ++i)
            if (!wait(10)) return false;
        return (SDL_GetWindowFlags(window) & SDL_WINDOW_INPUT_FOCUS) && !cancelled();
    }
    bool draw(int r, int g, int b, bool hole = false) {
        SDL_Rect border{468,258,984,564}, pane{480,270,960,540};
        if (SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE) ||
            SDL_SetRenderDrawColor(renderer, 10,18,30,255) || SDL_RenderClear(renderer) ||
            SDL_SetRenderDrawColor(renderer,r,g,b,255) || SDL_RenderFillRect(renderer,&border) ||
            SDL_SetRenderDrawColor(renderer,10,18,30,hole ? 0 : 255) || SDL_RenderFillRect(renderer,&pane))
            return false;
        SDL_RenderPresent(renderer);
        return true;
    }
    bool wait(int ms) {
        const auto end = g_get_monotonic_time() + ms * 1000;
        while (g_get_monotonic_time() < end) {
            if (cancelled()) return false;
            g_main_context_iteration(context, false);
            SDL_Delay(5);
        }
        return !cancelled();
    }
    std::string call(const char* method, const std::string& body, bool cleanup) {
        if (count >= 32 || (!cleanup && cancelled())) return {};
        auto& reply = replies[count++];
        Error err;
        LSMessageToken token = LSMESSAGE_TOKEN_INVALID;
        const auto uri = std::string("luna://com.webos.service.videooutput/") + method;
        const auto end = g_get_monotonic_time() + 1000000;
        if (!LSCallOneReply(handle, uri.c_str(), body.c_str(), Reply::receive, &reply, &token, &err.value)) return {};
        while (!reply.done && g_get_monotonic_time() < end) {
            cancelled();
            g_main_context_iteration(context, false);
            if (!reply.done) SDL_Delay(4);
        }
        if (!reply.done) LSCallCancel(handle, token, &err.value);
        return reply.payload;
    }
#ifdef SUB0_PICTURE
    // Lab binary only. No acquisition until a fresh OK after focus.
    bool arm() {
        pressed = false;
        for (int i = 0; i < 100 && !pressed; ++i) if (!wait(50)) return false;
        if (!pressed || !draw(235,168,50,true)) return false;
        exported = SDL_webOSCreateExportedWindow(SDL_WEBOS_EXPORED_WINDOW_TYPE_TRANSPARENT);
        SDL_Rect from{0,0,1920,1080}, to{480,270,960,540};
        return exported && *exported && SDL_webOSSetExportedWindow(exported,&from,&to) && !cancelled();
    }
    std::string reserve() override {
        if (cancelled()) return {};
        resource = ResourceManagerClientCreate(nullptr,
            [](const char*,const char*,const char*,const char*,const char*) { revoked.store(true); return false; });
        if (!resource || cancelled()) return {};
        registered = ResourceManagerClientRegisterPipeline(resource, "media");
        const char* id = registered ? ResourceManagerClientGetConnectionID(resource) : nullptr;
        return id && strnlen(id,129) <= 128 ? id : "";
    }
    std::string acquire() override {
        char* response = nullptr;
        if (cancelled()) return {};
        const bool ok = ResourceManagerClientTryAcquire(resource, R"([{"resource":"SUB_SCALER","qty":3}])", &response);
        std::string result = ok && response && strnlen(response,4097) <= 4096 ? response : "";
        std::free(response);
        return result;
    }
    bool release(const std::string& units) override {
        return ResourceManagerClientRelease(resource, units.c_str());
    }
    bool finish() override {
        if (!resource) return false;
        const bool ok = registered && ResourceManagerClientUnregisterPipeline(resource);
        return ResourceManagerClientDestroy(resource) && ok;
    }
#endif
    ~Device() {
        Error err;
        if (handle && !LSUnregister(handle, &err.value)) _exit(75);
        if (context) g_main_context_unref(context);
#ifdef SUB0_PICTURE
        if (exported && *exported) SDL_webOSDestroyExportedWindow(exported);
#endif
        if (renderer) SDL_DestroyRenderer(renderer);
        if (window) SDL_DestroyWindow(window);
        SDL_Quit();
    }
};
}

int main() {
    std::signal(SIGTERM, stop);
    std::signal(SIGINT, stop);
    alarm(28);
    Device device;
    if (!device.start()) return 1;
#ifdef SUB0_PICTURE
    if (!device.arm()) return 2;
    const auto result = attempt(device);
    std::fprintf(stderr, "SUB0 interval result %d\n", static_cast<int>(result));
    if (result == Result::Unconfirmed) {
        device.draw(232,55,60);
        device.wait(2000);
        _exit(75);
    }
    return result == Result::ObservedInterval ? 0 : 3;
#else
    const auto state = inspect(device.call("getStatus", query, false));
    if (state == State::Idle) device.draw(40,215,145);
    else if (state == State::Busy) device.draw(235,168,50);
    else device.draw(232,55,60);
    device.wait(5000);
    return state == State::Idle ? 0 : 3;
#endif
}
