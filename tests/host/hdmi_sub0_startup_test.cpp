// Exercise the reader with real GLib dispatch and a simulated C1 that needs
// callbacks while the main thread is blocked in SDL initialization and quit.
#define main readerMain
#include "../../native/phase2-hdmi-sub0/main.cpp"
#undef main
#include <cassert>
#include <fstream>
#include <sys/wait.h>

namespace {
enum class Case { Normal, Inline, Timeout, CancelFailed, Back, InitAlarm, QueryAlarm, QuitAlarm, StuckWorker };
Case scenario;
GMainContext* context;
LSHandle bus;
SDL_Window window;
SDL_Renderer renderer;
int draws, calls, cancels;
bool quit, unregistered;
LSFilterFunc reply;
void* cookie;

void queue(GSourceFunc callback, void* data) {
    auto* source = g_idle_source_new();
    g_source_set_callback(source, callback, data, nullptr);
    assert(g_source_attach(source, context));
    g_source_unref(source);
}
void requireDispatch() {
    std::atomic<bool> serviced{false};
    queue([](void* data) {
        assert(g_main_context_is_owner(context));
        static_cast<std::atomic<bool>*>(data)->store(true);
        return 0;
    }, &serviced);
    for (int i=0; i<500 && !serviced; ++i) g_usleep(1000);
    assert(serviced);
}
}

struct LSMessage {};
extern "C" {
void LSErrorInit(LSError*) {}
void LSErrorFree(LSError*) {}
bool LSRegisterPubPriv(const char* id, LSHandle** out, bool pub, LSError*) {
    assert(pub && !std::strcmp(id, inset::app) && !context);
    *out = &bus;
    return true;
}
const char* LSHandleGetName(LSHandle*) { return inset::app; }
bool LSGmainContextAttach(LSHandle*, GMainContext* c, LSError*) { context=c; return true; }
bool LSUnregister(LSHandle*, LSError*) {
    assert(quit && g_main_context_acquire(context));
    g_main_context_release(context);
    unregistered = true;
    return true;
}
const char* LSMessageGetPayload(LSMessage*) {
    return R"({"returnValue":true,"video":[{"sink":"MAIN","connected":false,"context":""},{"sink":"SUB0","connected":false,"context":""}]})";
}
bool LSCallOneReply(LSHandle*, const char* uri, const char* body, LSFilterFunc fn,
                    void* data, LSMessageToken* token, LSError*) {
    assert(g_main_context_is_owner(context) && ++calls == 1);
    assert(!std::strcmp(uri, "luna://com.webos.service.videooutput/getStatus"));
    assert(!std::strcmp(body, R"({"subscribe":false})"));
    if (scenario == Case::QueryAlarm) raise(SIGALRM);
    *token=7;
    reply=fn;
    cookie=data;
    if (scenario == Case::Inline) fn(&bus, nullptr, data);
    else if (scenario != Case::Timeout && scenario != Case::CancelFailed)
        queue([](void*) { reply(&bus, nullptr, cookie); return 0; }, nullptr);
    return true;
}
bool LSCallCancel(LSHandle*, LSMessageToken token, LSError*) {
    assert(g_main_context_is_owner(context) && ++cancels == 1 && token == 7);
    reply(&bus, nullptr, cookie); // A racing reply must not convert a timeout to success.
    return scenario != Case::CancelFailed;
}
bool SDL_SetHint(const char*, const char*) { return true; }
int SDL_Init(unsigned) {
    requireDispatch();
    if (scenario == Case::InitAlarm) raise(SIGALRM);
    return 0;
}
SDL_Window* SDL_CreateWindow(const char*, int, int, int, int, unsigned) { return &window; }
SDL_Renderer* SDL_CreateRenderer(SDL_Window*, int, unsigned) { return &renderer; }
void SDL_GetWindowSize(SDL_Window*, int* w, int* h) { *w=1920; *h=1080; }
unsigned SDL_GetWindowFlags(SDL_Window*) { return SDL_WINDOW_INPUT_FOCUS; }
int SDL_SetRenderDrawBlendMode(SDL_Renderer*, int) { return 0; }
int SDL_SetRenderDrawColor(SDL_Renderer*, unsigned char, unsigned char, unsigned char, unsigned char) { return 0; }
int SDL_RenderClear(SDL_Renderer*) { return 0; }
int SDL_RenderFillRect(SDL_Renderer*, const SDL_Rect*) { return 0; }
void SDL_RenderPresent(SDL_Renderer*) { ++draws; }
void SDL_Delay(unsigned ms) { g_usleep(ms*1000); }
int SDL_PollEvent(SDL_Event* event) {
    if (draws < 2 && scenario != Case::Back) return 0;
    event->type = SDL_QUIT;
    return 1;
}
void SDL_DestroyRenderer(SDL_Renderer*) {}
void SDL_DestroyWindow(SDL_Window*) {}
void SDL_Quit() {
    requireDispatch();
    if (scenario == Case::QuitAlarm) raise(SIGALRM);
    if (scenario == Case::StuckWorker) {
        static std::atomic<bool> blocked{false};
        queue([](void*) { blocked=true; g_usleep(1000000); return 0; }, nullptr);
        while (!blocked) g_usleep(1000);
    }
    quit=true;
}
}

static void check(Case test, int expected, const char* last) {
    char directory[]="/tmp/sub0-test-XXXXXX";
    assert(mkdtemp(directory));
    const pid_t child=fork();
    assert(child >= 0);
    if (!child) {
        alarm(3);
        scenario=test;
        int result;
        {
            Device device;
            assert(device.progress.begin(directory));
            result=run(device);
        }
        assert(unregistered && calls == (test == Case::Back ? 0 : 1));
        assert(cancels == (test == Case::Timeout || test == Case::CancelFailed));
        _exit(result);
    }
    int status;
    assert(waitpid(child, &status, 0) == child);
    if (expected < 0) assert(WIFSIGNALED(status) && WTERMSIG(status) == SIGALRM);
    else assert(WIFEXITED(status) && WEXITSTATUS(status) == expected);
    const std::string file = std::string(directory) + "/readiness-0.1.2.log";
    std::ifstream trace(file);
    std::string stage, line;
    while (std::getline(trace, line)) stage=line;
    assert(stage.find(std::string(" ") + last + " ") != std::string::npos);
    assert(!Progress{}.begin(directory)); // A second launch cannot overwrite the evidence.
    assert(unlink(file.c_str()) == 0 && rmdir(directory) == 0);
}
int main() {
    check(Case::Normal, 0, "closed");
    check(Case::Inline, 0, "closed");
    check(Case::Back, 26, "closed");
    check(Case::Timeout, 31, "closed");
    check(Case::CancelFailed, 32, "closed");
    check(Case::InitAlarm, -1, "sdl-init");
    check(Case::QueryAlarm, -1, "getStatus");
    check(Case::QuitAlarm, -1, "sdl-quit");
    check(Case::StuckWorker, 74, "join");
}
