#pragma once
#include "progress.h"
#include "session.h"
#include <cstring>
#include <glib.h>
#include <luna-service2/lunaservice.h>

extern "C" bool LSRegisterPubPriv(const char*, LSHandle**, bool, LSError*);

namespace inset {
struct Error {
    LSError value;
    Error() { LSErrorInit(&value); }
    ~Error() { LSErrorFree(&value); }
};

#if defined(SUB0_REGISTRATION) || defined(SUB0_PICTURE)
// Only the SDL thread iterates this private context. Keep all callback
// storage alive until the resource handle has been unregistered.
class DirectClient {
    // Trace only a failure class or the number of validated replies.
    enum Fault { None=0, Send=-1, Token=-2, Timeout=-3, Envelope=-4,
                 Sender=-5, Payload=-6, Interrupted=-7, Extra=-8, HubError=-9 };
    struct Call {
        DirectClient* owner;
        unsigned expected;
        unsigned received = 0;
        LSMessageToken token = LSMESSAGE_TOKEN_INVALID;
        gint64 expires = 0;
        Fault fault = None;
        bool pending = false;
#ifdef SUB0_PICTURE
        bool duringPresentation = false;
#endif
        bool complete() const { return !fault && received == expected; }
        bool reject(Fault reason) {
            if (!fault) fault = reason;
            return true; // LS2 callback handled. Never treat this as confirmation.
        }
        int status() const { return fault ? int(fault) : int(received); }
    };
    Call registration{this,1}, subscription{this,2}, removal{this,1};
#ifdef SUB0_RESOURCE
    Call initial{this,1}, vacant{this,1}, request{this,1}, held{this,1};
    Call release{this,1}, empty{this,1}, absent{this,1};
    MainOwners main;
#ifdef SUB0_PICTURE
    Platform& display;
    Presentation picture = Presentation::Blocked;
    // Keep distinct callback storage through close even on timeout.
    Call checks[16]{};
    unsigned used = 0;
#endif
    bool listening = false, notified = false, invalid = false;
    static bool inbound(LSHandle* h, LSMessage* message, void* data) {
        auto& client = *static_cast<DirectClient*>(data);
        const auto* path = message ? LSMessageGetCategory(message) : nullptr;
        const auto* method = message ? LSMessageGetMethod(message) : nullptr;
        const auto* payload = message ? LSMessageGetPayload(message) : nullptr;
        if (!client.listening || client.notified || client.disconnected || h != client.handle ||
            g_get_monotonic_time() >= client.request.expires || !path || std::strcmp(path,"/") ||
            !method || std::strcmp(method,"acquireComplete") || LSMessageIsHubErrorMessage(message) ||
            !client.fromMedia(message, false) || !payload || strnlen(payload,4097) > 4096 ||
            !grant(payload, client.id)) client.invalid = true;
        else client.notified = true;
        return true;
    }
    bool validate(Call& call, const char* payload) {
#ifdef SUB0_PICTURE
        if (call.duringPresentation) return inventory(payload, id, Snapshot::Held, main);
#endif
        if (&call == &request || &call == &release) return acknowledged(payload);
        if (&call == &initial) return inventory(payload, id, Snapshot::Initial, main);
        if (&call == &held) return inventory(payload, id, Snapshot::Held, main);
        if (&call == &absent) return inventory(payload, id, Snapshot::Removed, main);
        return inventory(payload, id, Snapshot::Vacant, main);
    }
#endif
    GMainContext* context = nullptr;
    LSHandle* handle = nullptr;
    std::string id, peer;
    bool disconnected = false, stopped = false, logged = true;
    Progress& progress;

    static std::string instanceName() {
        // Fresh per attempt. Never use a saved name or retry a collision.
        unsigned char bytes[14];
        const int fd = open("/dev/urandom", O_RDONLY | O_CLOEXEC | O_NONBLOCK);
        if (fd < 0) return {};
        const auto n = read(fd, bytes, sizeof(bytes));
        close(fd);
        if (n != sizeof(bytes)) return {};
        constexpr char alphabet[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
        std::string name = "com.webos.rm.client._";
        for (auto byte : bytes) name += alphabet[byte % (sizeof(alphabet)-1)];
        return name;
    }
    static void lost(LSHandle*, void* data) {
        static_cast<DirectClient*>(data)->disconnected = true;
    }
    bool openClient() {
        const auto name = instanceName();
        if (name.empty()) return false;
        context = g_main_context_new();
        Error err;
        LSHandle* opened = nullptr;
        if (!context || !LSRegisterPubPriv(name.c_str(), &opened, false, &err.value) || !opened) return false;
        handle = opened;
#ifdef SUB0_RESOURCE
        static LSMethod methods[] = {{"acquireComplete", inbound, LUNA_METHOD_FLAGS_NONE}, {}};
        if (!LSRegisterCategory(handle, "/", methods, nullptr, nullptr, &err.value) ||
            !LSCategorySetData(handle, "/", this, &err.value)) return false;
#endif
        const char* actual = LSHandleGetName(handle);
        return actual && name == actual && LSSetDisconnectHandler(handle, lost, this, &err.value) &&
               LSGmainContextAttach(handle, context, &err.value);
    }
    bool fromMedia(LSMessage* message, bool first) const {
        const auto* service = LSMessageGetSenderServiceName(message);
        const auto* sender = LSMessageGetSender(message);
        return service && !std::strcmp(service, "com.webos.media") && sender && *sender &&
               strnlen(sender,129) <= 128 && (first || peer == sender);
    }
    static bool receive(LSHandle* h, LSMessage* message, void* data) {
        auto& call = *static_cast<Call*>(data);
        auto& client = *call.owner;
        if (call.expected == 1) call.pending = false; // LS2 consumed this single reply.
        if (call.fault || call.received >= call.expected) return call.reject(Extra);
        if (client.disconnected || h != client.handle || !message) return call.reject(Envelope);
        if (g_get_monotonic_time() >= call.expires) return call.reject(Timeout);
        if (!call.token || LSMessageGetResponseToken(message) != call.token) return call.reject(Token);
        if (LSMessageIsHubErrorMessage(message)) return call.reject(HubError);
        const auto* payload = LSMessageGetPayload(message);
        const bool first = &call == &client.registration;
        if (!client.fromMedia(message, first)) return call.reject(Sender);
#ifdef SUB0_RESOURCE
        if (!first && &call != &client.subscription && &call != &client.removal) {
            if (!payload || strnlen(payload,16385) > 16384 || !client.validate(call, payload))
                return call.reject(Payload);
            ++call.received;
            return true;
        }
#endif
        const auto expected = first ? Reply::Registration :
            (&call == &client.subscription && !call.received ? Reply::Acknowledgment : Reply::Success);
        if (!payload || strnlen(payload,4097) > 4096 || !acceptReply(expected, payload, client.id))
            return call.reject(Payload);
        if (first) client.peer = LSMessageGetSender(message);
        ++call.received;
        return true;
    }
    template<class Cancel>
    void exchange(Call& call, const char* uri, const std::string& body, Cancel cancelled) {
        const bool multi = &call == &subscription;
        bool cleanup = &call == &removal;
#ifdef SUB0_PICTURE
        cleanup |= call.duringPresentation;
#endif
#ifdef SUB0_RESOURCE
        cleanup |= &call == &held || &call == &release || &call == &empty || &call == &absent;
#endif
        stopped |= cancelled();
        if (disconnected || (!cleanup && (stopped || !logged))) return;
        Error err;
        call.expires = g_get_monotonic_time() + 500000;
        call.pending = true;
        const bool sent = (multi ? LSCall : LSCallOneReply)(
            handle, uri, body.c_str(), receive, &call, &call.token, &err.value);
        bool collision = false;
        for (auto* other : {&registration, &subscription, &removal
#ifdef SUB0_RESOURCE
                           , &initial, &vacant, &request, &held, &release, &empty, &absent
#endif
                           })
            if (other != &call && call.token == other->token) collision = true;
#ifdef SUB0_PICTURE
        for (unsigned i = 0; i < used; ++i)
            if (&checks[i] != &call && checks[i].token == call.token) collision = true;
#endif
        if (!sent || !call.token || collision) {
            call.reject(sent ? Token : Send);
            call.pending = false;
            return;
        }
        // Even after Back, drain an outstanding registration for its ID.
        // Cleanup is independent of subscription success or cancellation.
        while (!disconnected && !call.fault && g_get_monotonic_time() < call.expires) {
#ifdef SUB0_RESOURCE
            if (&call == &request && (invalid || !subscription.complete())) break;
            if (call.complete() && (&call != &request || notified)) break;
#else
            if (call.complete()) break;
#endif
            stopped |= cancelled();
            if (multi && stopped) break;
            if (!g_main_context_iteration(context, false)) g_usleep(2000);
        }
        if (disconnected || (multi && stopped)) call.reject(Interrupted);
        if (!call.complete() || g_get_monotonic_time() >= call.expires) call.reject(Timeout);
    }
    bool cancel(Call& call) {
        if (!call.pending) return true;
        call.pending = false;
        Error err;
        return !disconnected && LSCallCancel(handle, call.token, &err.value);
    }
#ifdef SUB0_RESOURCE
    template<class Cancel>
    bool readInventory(Call& call, const char* stage, Cancel cancelled) {
        exchange(call, "luna://com.webos.media/getActivePipelines", "{}", cancelled);
        logged &= progress.mark(stage, call.status());
        return call.complete();
    }
    template<class Cancel>
    void measure(Cancel cancelled) {
        if (!subscription.complete() || !readInventory(initial, "baseline", cancelled) ||
            !readInventory(vacant, "vacant", cancelled) || !subscription.complete() || invalid) return;
#ifdef SUB0_PICTURE
        if (!main.empty()) return;
#endif
        logged &= progress.mark("try-sub");
        listening = true;
        exchange(request, "luna://com.webos.media/tryAcquire", scalerCommand(id,false), cancelled);
        listening = false;
        // Waiting for the separate notification can time out after an ACK.
        logged &= progress.mark("request-acks", request.received);
        logged &= progress.mark("request", request.status());
        logged &= progress.mark("completion", invalid ? -1 : int(notified));
        if (!request.complete() || !notified || invalid || !subscription.complete()) return;
        // After a grant, Back must not skip the checks or abandon cleanup.
        if (!readInventory(held, "held", cancelled) || invalid || !subscription.complete()) return;
#ifdef SUB0_PICTURE
        if (!stopped && logged && !cancelled()) {
            bool intact = true;
            picture = present(display, id, [&] {
                if (!intact || disconnected || invalid || !subscription.complete() ||
                    used == sizeof(checks)/sizeof(checks[0])) {
                    intact = false;
                    return false;
                }
                auto& sample = checks[used++];
                sample.owner = this;
                sample.expected = 1;
                sample.duringPresentation = true;
                intact = readInventory(sample, "still-held", cancelled) && !invalid &&
                         subscription.complete() && !disconnected;
                return intact;
            });
            if (!intact) picture = Presentation::Unresolved;
            if (picture == Presentation::Unresolved) return;
        }
#endif
        logged &= progress.mark("release-sub");
        exchange(release, "luna://com.webos.media/release", scalerCommand(id,true), cancelled);
        logged &= progress.mark("release", release.status());
        readInventory(empty, "empty", cancelled);
    }
#endif
public:
#ifdef SUB0_PICTURE
    DirectClient(Progress& log, Platform& screen) : display(screen), progress(log) {}
#else
    explicit DirectClient(Progress& log) : progress(log) {}
#endif
    template<class Cancel>
    int run(Cancel cancelled) {
#ifdef SUB0_PICTURE
        if (cancelled() || inspect(display.call("getStatus", query, false)) != State::Idle) return 80;
#endif
        if (!progress.mark("rm-open")) return 73;
        const auto limit = g_get_monotonic_time() + 1000000;
        const bool ready = openClient() && !disconnected && g_get_monotonic_time() < limit;
        logged &= progress.mark("rm-ready", ready);
        if (ready) {
            logged &= progress.mark("rm-register");
            exchange(registration, "luna://com.webos.media/registerPipeline",
                     R"({"type":"media","appId":"","reserved":false})", cancelled);
            logged &= progress.mark("rm-registered", registration.status());
            if (registration.complete()) {
                logged &= progress.mark("rm-subscribe");
                exchange(subscription, "luna://com.webos.media/subscribe",
                         "{\"mediaId\":\"" + id + "\"}", cancelled);
            }
            logged &= progress.mark("rm-replies", subscription.received);
#ifdef SUB0_RESOURCE
            measure(cancelled);
#ifdef SUB0_PICTURE
            // Preserve the subscription and all ownership on ambiguity.
            // The caller must not unwind callback storage or report success.
            if (picture == Presentation::Unresolved) {
                progress.mark("display-unresolved", 85);
                return 85;
            }
#endif
#endif
            if (!id.empty()) {
                logged &= progress.mark("rm-unregister");
                exchange(removal, "luna://com.webos.media/unregisterPipeline",
                         "{\"connectionId\":\"" + id + "\"}", cancelled);
            }
            logged &= progress.mark("removal", removal.status());
#ifdef SUB0_RESOURCE
            if (initial.complete()) readInventory(absent, "absent", cancelled);
#endif
        }
        bool cleared = cancel(registration);
#ifdef SUB0_RESOURCE
        for (auto* call : {&initial,&vacant,&request,&held,&release,&empty,&absent})
            cleared &= cancel(*call);
        logged &= progress.mark("notice-valid", notified && !invalid);
#endif
        cleared &= cancel(removal);
        cleared &= cancel(subscription);
        logged &= progress.mark("subscription", subscription.status());
        logged &= progress.mark("rm-cancelled", cleared);
        Error err;
        if (handle && !LSUnregister(handle, &err.value)) {
            progress.mark("rm-closed", 0);
            _exit(75); // Do not unwind live callback storage.
        }
        if (context) g_main_context_unref(context);
        logged &= progress.mark("rm-closed", !disconnected);
        if (!logged) return 73;
        if (!ready) return 77;
        if (!cleared || disconnected || (!id.empty() && !removal.complete())) return 79;
#ifdef SUB0_RESOURCE
        if (initial.complete() && !absent.complete()) return 84;
        if (request.expires && (!request.complete() || !notified || invalid)) return 81;
        if (request.expires && !held.complete()) return 82;
        if (request.expires && (!release.complete() || !empty.complete())) return 83;
#endif
        if (stopped || cancelled()) return 26;
        if (!registration.complete()) return 78;
        if (!subscription.complete()) return 76;
#ifdef SUB0_RESOURCE
        if (!initial.complete() || !vacant.complete() || !request.complete()) return 80;
#ifdef SUB0_PICTURE
        if (picture != Presentation::ObservedInterval) return 86;
#endif
#endif
        return 0;
    }
};
#endif
}
