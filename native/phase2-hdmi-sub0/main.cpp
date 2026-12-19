#include "session.h"
#include "ls2.h"
#include "../phase2-context-dispatch/dispatcher.h"
#include <SDL.h>
#include <SDL_webOS.h>
#include <atomic>
#include <csignal>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <unistd.h>
#ifdef SUB0_PICTURE
#include <ResourceManagerClient_c.h>
#include "subscription-monitor.h"
#endif

// The pinned dispatcher delegates its time policy to the executable. This
// target links no HDMI-window session and never authorizes a picture launch.
bool hdmi::dispatchAllowed(const Launch& launch, long long now, bool cleanup) {
    return launch.mode == Mode::Inert && now >= 0 && launch.startByBoottimeMs > 0 &&
           now < launch.startByBoottimeMs + (cleanup ? 8000 : 0);
}

namespace {
using namespace inset;
// SAM records these as process exit codes. Keep them stable across builds.
enum class Exit {
    Ok = 0, Busy = 3,
    Context = 10, Registration = 11, Identity = 12, Attach = 13, Dispatch = 14,
    VideoInit = 20, Window = 21, Renderer = 22, Dimensions = 23, StartupDraw = 24,
    FocusTimeout = 25, Cancelled = 26,
    Send = 30, ReplyTimeout = 31, CancelFailed = 32, Rejected = 33,
    InvalidReply = 34, ResultDraw = 35, Trace = 73, Join = 74, Unregister = 75
};
std::atomic<bool> stopping{false};
void stop(int) { stopping = 1; }
std::atomic<bool> revoked{false};
#ifndef SUB0_REGISTRATION
// Stable storage until the worker has joined and LS2 has unregistered.
// Only the context owner touches the token, including on an inline reply.
struct Request {
    LSHandle* handle = nullptr;
    std::string uri, body;
    gint64 expires = 0, sendDeadline = 0;
    bool cleanup = false;
    LSMessageToken token = LSMESSAGE_TOKEN_INVALID;
    bool sent = false, received = false, cancelling = false;
    std::atomic<bool> done{false};
    Exit outcome = Exit::Send;
    std::string payload;
    static bool receive(LSHandle*, LSMessage* message, void* data) {
        auto& self = *static_cast<Request*>(data);
        if (self.received || self.cancelling || self.done.load()) return true;
        self.received = true;
        if (g_get_monotonic_time() >= self.expires) return true;
        const char* text = LSMessageGetPayload(message);
        if (text && strnlen(text, 16385) <= 16384) self.payload = text;
        self.outcome = Exit::Ok;
        return true;
    }
    static int tick(void* data) { return static_cast<Request*>(data)->service(); }
    int finish(Exit result) {
        outcome = result;
        done.store(true);
        return 0; // Remove this GLib source.
    }
    int service() {
        Error err;
        if (!sent) {
            if (!cleanup && (stopping.load() || revoked.load() || g_get_monotonic_time() >= sendDeadline))
                return finish(Exit::Cancelled);
            if (g_get_monotonic_time() >= expires) return finish(Exit::Send);
            sent = true;
            if (!LSCallOneReply(handle, uri.c_str(), body.c_str(), receive, this, &token, &err.value))
                return finish(Exit::Send);
        }
        if (received) return finish(outcome == Exit::Ok ? Exit::Ok : Exit::ReplyTimeout);
        if (g_get_monotonic_time() < expires) return 1;
        cancelling = true;
        return finish(LSCallCancel(handle, token, &err.value) ? Exit::ReplyTimeout : Exit::CancelFailed);
    }
};
#endif
class Device
#ifdef SUB0_PICTURE
    final : public Platform
#endif
{
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    GMainContext* context = nullptr;
    LSHandle* handle = nullptr;
    bool videoStarted = false;
    hdmi::Launch interval;
    hdmi::ContextDispatcher dispatcher{interval};
#ifdef SUB0_PICTURE
    Request requests[32];
#elif !defined(SUB0_REGISTRATION)
    Request requests[1];
#endif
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
    Progress progress;
    Exit start() {
#ifdef SUB0_REGISTRATION
        deadline = g_get_monotonic_time() + 12000000;
#else
        deadline = g_get_monotonic_time() + 20000000;
#endif
        const auto now = hdmi::boottimeMs();
        if (now < 0) return Exit::Dispatch;
        interval.startByBoottimeMs = now + 20000;
        // Claim our own name before SDL initializes its webOS integration.
        Error err;
        context = g_main_context_new();
        if (!context) return Exit::Context;
        LSHandle* registeredHandle = nullptr;
        if (!progress.mark("register")) return Exit::Trace;
        if (!LSRegisterPubPriv(app, &registeredHandle, true, &err.value) || !registeredHandle)
            return Exit::Registration;
        handle = registeredHandle;
        if (!progress.mark("identity")) return Exit::Trace;
        const char* name = LSHandleGetName(handle);
        if (!name || std::strcmp(name, app)) return Exit::Identity;
        if (!progress.mark("attach")) return Exit::Trace;
        if (!LSGmainContextAttach(handle, context, &err.value)) return Exit::Attach;
        if (!progress.mark("dispatch")) return Exit::Trace;
        if (!dispatcher.start(context)) return Exit::Dispatch;
        if (stopping) return Exit::Cancelled;

        setenv("EGL_PLATFORM","wayland",0);
        setenv("XDG_RUNTIME_DIR","/tmp/xdg",0);
        SDL_SetHint(SDL_HINT_WEBOS_ACCESS_POLICY_KEYS_BACK,"true");
        SDL_SetHint(SDL_HINT_WEBOS_ACCESS_POLICY_KEYS_EXIT,"true");
        if (!progress.mark("sdl-init")) return Exit::Trace;
        videoStarted = true;
        if (SDL_Init(SDL_INIT_VIDEO)) return Exit::VideoInit;
        if (!progress.mark("window")) return Exit::Trace;
        if (stopping || g_get_monotonic_time() >= deadline) return Exit::Cancelled;
        window = SDL_CreateWindow("MultiView SUB0", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                                   1920, 1080, SDL_WINDOW_FULLSCREEN);
        if (!window) return Exit::Window;
        if (!progress.mark("renderer")) return Exit::Trace;
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
        if (!renderer) return Exit::Renderer;
        int w = 0, h = 0;
        SDL_GetWindowSize(window, &w, &h);
        if (w != 1920 || h != 1080) return Exit::Dimensions;
        if (!progress.mark("draw")) return Exit::Trace;
        if (!draw(50,130,220)) return Exit::StartupDraw;
        if (!progress.mark("focus")) return Exit::Trace;
        for (int i = 0; i < 100 && !(SDL_GetWindowFlags(window) & SDL_WINDOW_INPUT_FOCUS); ++i)
            if (!wait(10)) return Exit::Cancelled;
        if (cancelled()) return Exit::Cancelled;
        return (SDL_GetWindowFlags(window) & SDL_WINDOW_INPUT_FOCUS) ? Exit::Ok : Exit::FocusTimeout;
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
            SDL_Delay(5);
        }
        return !cancelled();
    }
#ifndef SUB0_REGISTRATION
    Exit exchange(const char* method, const std::string& body, bool cleanup, std::string& payload) {
        if (!cleanup && cancelled()) return Exit::Cancelled;
        if (count >= sizeof(requests)/sizeof(requests[0])) return Exit::Send;
        auto& request = requests[count++];
        request.handle = handle;
        request.uri = videoUri(method);
        request.body = body;
        request.cleanup = cleanup;
        request.sendDeadline = deadline;
        request.expires = g_get_monotonic_time() + 1000000;
        GSource* source = g_timeout_source_new(1);
        if (!source) return Exit::Send;
        g_source_set_callback(source, Request::tick, &request, nullptr);
        const auto attached = g_source_attach(source, context);
        g_source_unref(source);
        if (!attached) return Exit::Send;
        while (!request.done.load()) {
            cancelled();
            // Allow at most 100 ms for the worker to settle after expiry.
            if (g_get_monotonic_time() >= request.expires + 100000) return Exit::CancelFailed;
            SDL_Delay(4);
        }
        payload.swap(request.payload);
        return request.outcome;
    }
#endif
#ifdef SUB0_PICTURE
    std::string call(const char* method, const std::string& body, bool cleanup) override {
        std::string payload;
        exchange(method, body, cleanup, payload);
        return payload;
    }
#endif
#if defined(SUB0_PICTURE) || defined(SUB0_REGISTRATION)
    bool arm() {
        pressed = false;
        for (int i = 0; i < 100 && !pressed; ++i) if (!wait(50)) return false;
#ifdef SUB0_REGISTRATION
        return pressed && !cancelled() && draw(235,168,50);
#else
        if (!pressed || !draw(235,168,50,true)) return false;
        exported = SDL_webOSCreateExportedWindow(SDL_WEBOS_EXPORED_WINDOW_TYPE_TRANSPARENT);
        SDL_Rect from{0,0,1920,1080}, to{480,270,960,540};
        return exported && *exported && SDL_webOSSetExportedWindow(exported,&from,&to) && !cancelled();
#endif
    }
#endif
#ifdef SUB0_PICTURE
    Registration observe(SubscriptionMonitor& monitor) {
        if (cancelled() || !monitor.start()) return {};
        const auto end = g_get_monotonic_time() + 2000000;
        Registration result;
        // Give the observer a chance to attach. Only matched messages count.
        if (!wait(100) || !monitor.collect(result.trace)) return {};
        if (!progress.mark("rm-create")) return {};
        resource = ResourceManagerClientCreate(nullptr,
            [](const char*,const char*,const char*,const char*,const char*) { revoked.store(true); return false; });
        if (!resource || cancelled() || g_get_monotonic_time() >= end || !monitor.collect(result.trace)) return {};
        result.trace.clear();
        if (!progress.mark("rm-register")) return {};
        registered = ResourceManagerClientRegisterPipeline(resource, "media");
        const char* id = registered ? ResourceManagerClientGetConnectionID(resource) : nullptr;
        if (!id || !*id || strnlen(id,129) > 128 || g_get_monotonic_time() >= end) return {};
        result.id = id;
        while (g_get_monotonic_time() < end) {
            if (!monitor.collect(result.trace) || g_get_monotonic_time() >= end || !wait(10)) return {};
        }
        return result;
    }
    Registration reserve() override {
        SubscriptionMonitor monitor;
        auto result = observe(monitor);
        if (!monitor.stop() || cancelled()) return {};
        return result;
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
#elif defined(SUB0_REGISTRATION)
    int registrationCheck() {
        if (!progress.mark("await-ok")) return static_cast<int>(Exit::Trace);
        if (!arm() || cancelled()) return static_cast<int>(Exit::Cancelled);
        // LS2 connect can block before the first callback. This budget
        // includes private handle creation, all replies and private close.
        alarm(4);
        DirectClient client(progress);
        const int result = client.run([this] { return cancelled(); });
        alarm(4); // Result display and public SDL/LS2 teardown.
        return result;
    }
#endif
    ~Device() {
        progress.mark("destroy");
#ifdef SUB0_PICTURE
        if (exported && *exported) SDL_webOSDestroyExportedWindow(exported);
#endif
        if (renderer) SDL_DestroyRenderer(renderer);
        if (window) SDL_DestroyWindow(window);
        if (videoStarted) {
            progress.mark("sdl-quit");
            SDL_Quit();
        }
        progress.mark("join");
        if (!dispatcher.stopAndJoin()) _exit(static_cast<int>(Exit::Join));
        Error err;
        progress.mark("unregister");
        if (handle && !LSUnregister(handle, &err.value)) _exit(static_cast<int>(Exit::Unregister));
        if (context) g_main_context_unref(context);
        progress.mark("closed");
    }
};
}

static int run(Device& device) {
    const auto startup = device.start();
    if (startup != Exit::Ok) return static_cast<int>(startup);
#ifdef SUB0_REGISTRATION
    const int result = device.registrationCheck();
    if (!device.progress.mark("result", result)) return static_cast<int>(Exit::Trace);
    if (result != static_cast<int>(Exit::Cancelled)) {
        if (!(result == 0 ? device.draw(40,215,145) : device.draw(232,55,60)))
            return static_cast<int>(Exit::ResultDraw);
        device.wait(1500);
    }
    return result;
#elif defined(SUB0_PICTURE)
    if (!device.arm()) return 2;
    const auto result = attempt(device);
    std::fprintf(stderr, "SUB0 interval result %d\n", static_cast<int>(result));
    if (result == Result::SubscriptionUnconfirmed) return 76;
    if (result == Result::Unconfirmed) {
        device.draw(232,55,60);
        device.wait(2000);
        _exit(75);
    }
    return result == Result::ObservedInterval ? 0 : 3;
#else
    std::string payload;
    if (!device.progress.mark("getStatus")) return static_cast<int>(Exit::Trace);
    auto outcome = device.exchange("getStatus", query, false, payload);
    if (outcome == Exit::Cancelled) return static_cast<int>(outcome);
    if (outcome == Exit::Ok) {
        switch (inspect(payload)) {
            case State::Idle: break;
            case State::Busy: outcome = Exit::Busy; break;
            case State::Rejected: outcome = Exit::Rejected; break;
            default: outcome = Exit::InvalidReply; break;
        }
    }
    if (!device.progress.mark("result", static_cast<int>(outcome))) return static_cast<int>(Exit::Trace);
    const bool drawn = outcome == Exit::Ok ? device.draw(40,215,145) :
                       outcome == Exit::Busy ? device.draw(235,168,50) : device.draw(232,55,60);
    if (!drawn) return static_cast<int>(Exit::ResultDraw);
    device.wait(5000);
    return static_cast<int>(outcome);
#endif
}

int main() {
    std::signal(SIGTERM, stop);
    std::signal(SIGINT, stop);
#ifdef SUB0_REGISTRATION
    std::signal(SIGALRM, SIG_DFL);
    alarm(22);
#else
    alarm(28);
#endif
    Device device;
#ifndef SUB0_PICTURE
    if (!device.progress.begin("/tmp/io.github.tpapaz.multiview.hdmisub") ||
        !device.progress.mark("start")) return static_cast<int>(Exit::Trace);
#endif
    const int result = run(device);
    device.progress.mark("exit-intent", result);
    return result;
}
