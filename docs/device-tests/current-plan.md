# C1 Phase 2 device plan

[Status and installed versions](../../STATUS.md) · [Device journal](c1-journal.md) · [Research history](../research/c1-hdmi-evidence-ledger.md#research-history)

**No TV run is scheduled.** The [direct cleanup checks](../research/c1-hdmi-interface-map.md#can-two-holders-protect-sub0)
still leave early reassignment possible. [TV readiness](#tv-readiness) and [restoration rules](#restoration-and-stop-rules)
apply throughout. No prior trial authorizes another launch, installation,
acquisition, permission change or power action.

## Separate capture candidate

**Capture route closed at stage 299.** The
[initialized running control](../research/c1-hdmi-interface-map.md#does-the-next-input-start-wake-the-waiting-writer)
resolved the wake discrepancy. Both stop commands can leave a pending
address update after timeout. The integrated window reply also precedes those
stores in the corrected model. Frame-delay readbacks and the tested status
callbacks establish no frame ownership or retirement. Skip repeating these
controls. Reopen with a different evidenced interface that preserves MAIN,
hands off a completed frame with protected ownership, and provides bounded
writer/reader cleanup through client loss. No physical trial is proposed.

**Offline only.** Skip [normal VTG feedback](../research/c1-hdmi-interface-map.md#which-writer-completes-buffers-in-the-vt-source-queue),
[QUAD device 1](../research/c1-hdmi-interface-map.md#does-the-o20-interrupt-wake-quad-device-1)
and [direct IPP2](../research/c1-hdmi-interface-map.md#can-cvi2-feed-a-writer-without-sub0).
Do not try a MAIN transfer to retain CVI3. Location 2 was supplied
only in simulation and [CVI3 lost the original clock](../research/c1-hdmi-interface-map.md#does-the-cvi3-clock-stay-with-the-first-jack).
Skip [stock encoder mode](../research/c1-hdmi-interface-map.md#what-do-the-installed-encoder-libraries-request),
[memory output](../research/c1-hdmi-interface-map.md#can-memory-output-avoid-the-sub-display),
Stage 28 purpose combinations, output taps, [receiver queues](../research/c1-hdmi-interface-map.md#can-the-hdmi-receiver-deliver-its-own-frame-queue)
and [picture-by-picture](../research/c1-hdmi-interface-map.md#does-picture-by-picture-bypass-gsc1).
Skip the [two VTM helpers](../research/c1-hdmi-interface-map.md#can-either-installed-vtm-helper-consume-the-secondary-writer).
Skip [GPS and decoder picture submission](../research/c1-hdmi-interface-map.md#can-write_picture-acquire-an-hdmi-frame),
[LNE](../research/c1-hdmi-interface-map.md#who-fills-the-lne-input-buffer)
and [CVI and sub-scaler freeze](../research/c1-hdmi-interface-map.md#can-the-cvi-or-sub-scaler-freeze-hold-ipp1).
Neither [slot history](../research/c1-hdmi-interface-map.md#does-the-ipp1-slot-history-prove-a-frame-finished)
nor [decoder notifications](../research/c1-hdmi-interface-map.md#does-either-hdmi-row-send-the-decoder-read-event)
establishes HDMI completion. Keep [picture enhancement sampling](../research/c1-hdmi-interface-map.md#can-the-picture-enhancement-reader-isolate-cvi2)
and address readbacks offline.
Exclude [direct layout changes from picture-by-picture](../research/c1-hdmi-interface-map.md#can-a-previous-layout-keep-feeding-gsc1).
The [clean start](../research/c1-hdmi-interface-map.md#does-a-clean-writer-join-disturb-main)
is an offline control only. Skip the HAL debug menu and the
[multi-window source selector](../research/c1-hdmi-interface-map.md#does-the-multi-window-source-selector-route-a-second-hdmi-jack).
Do not treat [display engine close](../research/c1-hdmi-interface-map.md#does-closing-the-display-engine-file-clear-the-writer)
or [IPP1 END](../research/c1-hdmi-interface-map.md#can-a-late-ipp1-end-event-identify-a-retired-frame)
as a release guarantee.
Skip [layout readbacks](../research/c1-hdmi-interface-map.md#can-the-layout-getters-confirm-shutdown)
and timed retries. Both getters returned zero after a missed stop.
A [later PiP setup](../research/c1-hdmi-interface-map.md#can-a-later-pip-request-display-the-previous-writer)
could start the reader again. Source reset has no verified drain acknowledgment.
The [completion trace](../research/c1-hdmi-interface-map.md#does-ipp1-completion-give-a-client-one-frame)
and [freeze controls](../research/c1-hdmi-interface-map.md#can-freeze-protect-the-rotating-buffers)
found no protected frame handoff. The [side-by-side replay](../research/c1-hdmi-interface-map.md#can-the-controller-place-the-two-hdmi-windows-side-by-side)
requires SUB0. Skip further layout combinations and firmware identity reads.
The [O20 power replay](../research/c1-hdmi-interface-map.md#does-attaching-the-second-port-power-down-the-first)
used separate receiver banks and synthetic lock inputs. Skip further
mapping, idle timer and simulated cable checks.
Require MAIN preservation, a completed frame interface and cleanup
through client loss. Do not call the [4K frame reader](../research/c1-hdmi-interface-map.md#does-the-installed-capture-command-reach-a-frame-producer)
or the [CVI pixel getter](../research/c1-hdmi-interface-map.md#can-the-cvi-pixel-getter-observe-hdmi-1-passively)
as a passive probe. Both paths can write hardware registers.

[Glasshouse DISPLAY screenshots](https://github.com/rorygallagher2024/glasshouse/blob/main/docs/IMPLEMENTATION.md#one-shot-screenshots)
are a candidate visual check once a safe picture trial exists. Verify
installed capture support and visibility of each video plane with known
moving sources before relying on them. A screenshot cannot verify
hardware shutdown. Leave screenshot settings unchanged.

## Paired receiver activity

**Complete.** [The laptop and PS5 both produced fresh AVI packets](c1-journal.md#paired-hdmi-packet-activity)
in both sampled intervals. Do not repeat this check or change either
source for it. [Alternating traffic](../research/c1-hdmi-interface-map.md#can-paired-samples-distinguish-simultaneous-and-alternating-traffic)
can give the same result. No picture test is authorized by packet activity.

## HDMI 1 alone on SUB0

**Physical milestone. No active trial.** A moving laptop clock must
respond to the owner on HDMI 1 in the secondary pane while MAIN stays
free. The [local-only control](archive/lg-c1-phase-1.md#mainsub-010-b-only-control--tv-tested-2026-11-11)
already proved the pane can show decoded video without starting A.

| Route | What would reopen it |
|---|---|
| Managed HDMI player | Identify an app-permitted caller that reaches its own initialized physical HDMI video child before the first scaler request. Match the first three-unit SUB grant to that child, show MAIN stays unused and establish bounded teardown. [Early role replay](../research/c1-hdmi-interface-map.md#hdmi-4-startup-replay) · [Delivery limits](../research/c1-hdmi-interface-map.md#can-the-app-select-sub0-directly-on-the-video-child) |
| [Move after startup](#hdmi-1-move-after-startup) | Show the same child changes role and keeps HDMI 1 live on SUB0 after independently verified MAIN release. |
| Direct [picture lab](../build.md#direct-picture-lab) | **Unsafe to test.** Independently distinguish removal from blanking and keep SUB protected until removal through failure and client loss. The [loss handler](../research/c1-hdmi-interface-map.md#does-reassignment-wait-for-display-cleanup) allowed reassignment before display cleanup. Keep the lab unpackaged. |

**InputCommon reads complete.** Both lookups are spent. The [stock launch
handler](../research/c1-hdmi-interface-map.md#can-inputcommon-assign-a-secondary-hdmi-role-at-launch)
supplied no early secondary HDMI role. No picture trial is ready.

### SUB0 reader shutdown

**No device probe.** The [reader checks](../research/c1-hdmi-interface-map.md#can-gsc1-confirm-the-last-sub0-read)
close the read-enable settings, clock gate, GSC1 END interrupt and
formatted bandwidth as standalone removal tests. Skip the [CVD flush,
frame-buffer flag and reset return](../research/c1-hdmi-interface-map.md#does-a-frame-buffer-flush-retire-sub0)
as well. The [saved trace audit](../research/c1-hdmi-interface-map.md#do-we-have-a-gsc1-transaction-trace)
also closes the existing captures, generic kernel events and GSC1
memory protection logs. Exclude the [G4 close acknowledgment and sink stop](../research/c1-hdmi-interface-map.md#can-the-c1-reuse-g4-hdmi-cleanup)
as release signals. [VSC handle close and a fresh SUB0 session](../research/c1-hdmi-interface-map.md#can-the-kernel-own-sub0-until-reuse-is-safe)
also fail to establish safe reuse. The [boot memory reservation](../research/c1-hdmi-interface-map.md#can-sub0-have-a-permanent-exclusive-pool)
does not establish exclusive SUB0 use inside the reserved region.
The [extra HDMI pools](../research/c1-hdmi-interface-map.md#do-the-extra-hdmi-allocations-protect-the-secondary-frames)
follow MAIN. The [display suspend callback](../research/c1-hdmi-interface-map.md#does-display-suspend-acknowledge-gsc1-shutdown)
does not confirm reader shutdown.
The [occupied SUB0 handoff](../research/c1-hdmi-interface-map.md#does-firmware-block-a-new-sub0-owner-after-client-loss)
also rules out relying on the next connect to enforce cleanup.
Do not start a bus monitor, poll hardware registers or infer safety
from a quiet interval.

Reopen with a documented hardware completion signal or an existing
trace that can establish both facts for the same SUB0 buffer set.

1. The reader accepted a stop that prevents further submissions,
   including queued work or reuse of the last selected addresses.
2. After that stop, the reader confirmed all earlier luma and chroma
   requests finished. Require coverage of all three pairs and a way to
   reject a stale completion from a previous connection.

For an existing AXI trace, first verify the capture point covers every
GSC1 read channel and that the stop acknowledgment covers queued and
stalled requests through release. Start from known empty queues or a
complete list of outstanding reads. Match accepted addresses
(`ARVALID && ARREADY`) to accepted final replies
(`RVALID && RREADY && RLAST`) in order per ID, including traffic sharing
those IDs. Require zero unmatched reads touching the old ranges at
release and reject any new one after the stop takes effect. Gaps,
errors or unknown initial state leave completion unknown.
[Arm IHI 0022H, A3.2–3 and A5](https://developer.arm.com/-/media/Arm%20Developer%20Community/PDF/IHI0022H_amba_axi_protocol_spec.pdf?hash=6325311012DDADF238C35A6C0FD734E520754F82&la=en&revision=71bd7c57-2ed7-487b-bc3e-68c4ab56fa5f#page=43)
defines the protocol. Availability of such a C1 trace is unknown.
Independently require protection of all three units through owner loss.

### SUB0 window event

**Closed.** The [offline replay](../research/c1-hdmi-interface-map.md#does-the-window-callback-report-removal)
identified a MAIN geometry writer. A supplied SUB0 ID tested routing
only. Skip a TV subscription, more geometry cases and another
[provider lookup](c1-journal.md#video-sink-provider-lookup).

### Physical source at load

**Closed.** The [saved caller check](../research/c1-hdmi-interface-map.md#physical-hdmi-at-managed-load)
found no physical port selection in a managed secondary load. Skip another
scan of these inputs. No TV collection, prototype or trial follows.

Reopen only with a distinct app-permitted caller and the code that consumes
its physical port argument at load. Exclude fixed port 5, a separate
external player, a supplied owner ID and a later sink change. Follow the
same owner to its video child and first scaler request. Require three SUB
units, no MAIN and independent cleanup before considering a trial.

### Evidence to keep and work to skip

- Keep the [12-second cleanup reserve](../research/c1-hdmi-interface-map.md#native-cleanup-time-budget)
  inside the existing alarm. Never extend the alarm to finish playback.
  Skip split holders and `reserved:true`. A new mechanism must prevent
  even a one-unit grant while the old display remains attached, including
  after loss of the process that held the grant.
- [Readiness 0.1.2](c1-journal.md#sub0-readiness-012-launch),
  [registration 0.1.4](c1-journal.md#sub0-registration-014-launch)
  and [resource 0.1.5](c1-journal.md#sub0-resource-015-launch) are
  complete. The [0.1.3 attempt](c1-journal.md#sub0-registration-013-launch)
  is spent. No relaunch, observer retry, repeated permission check,
  manual release or trace reuse. Preserve [direct subscription checks](../research/c1-hdmi-interface-map.md#direct-ls2-subscription-and-removal).
- The [normal offline sequence](../research/c1-hdmi-interface-map.md#direct-ownership-through-inset-teardown)
  holds SUB across display removal. Require confirmed subscription,
  fresh ownership and vacancy, matched disconnect, independent removal,
  vacancy before and after unregister and held inventory before release.
  Verify the empty resource row and subsequent removal. Stop on ambiguity.
  Never reconnect over an [occupied sink](../research/c1-hdmi-interface-map.md#does-sub0-reject-an-occupied-connection)
  or reuse a pending context.
- [Selection](../research/c1-hdmi-interface-map.md#sub0-source-and-reset-at-the-processor-mailbox),
  [unmute](../research/c1-hdmi-interface-map.md#what-clears-sub0-mute-with-main-idle)
  and [buffer rotation](../research/c1-hdmi-interface-map.md#sub0-buffer-use-and-close)
  were modeled offline. Darkness, cached state and a successful reply
  cannot establish the last physical read. Skip the [window status reader](../research/c1-hdmi-interface-map.md#can-window-1-status-confirm-sub0-removal)
  that writes a resume flag and the [cached selector](../research/c1-hdmi-interface-map.md#can-cached-vsc-status-confirm-attachment).
- [Child loss](../research/c1-hdmi-interface-map.md#video-child-ownership-on-parent-loss)
  still allowed early reassignment. [GIBB stop](../research/c1-hdmi-interface-map.md#does-gibb-stop-the-sink-it-loaded)
  queued disconnect on a MAIN control even after failed start. A
  [pending retry](../research/c1-hdmi-interface-map.md#can-a-retry-seize-main-during-sink-destruction)
  could take a newly free MAIN even during destruction. The last
  disconnect released it with modeled delivery. Skip timer tests.
  Require evidence that old requests have ended before reopening a managed pane. Repeating
  callback orderings or forcing the queue cannot prove completion.
  Resume only with a new ownership mechanism or independent observation.

### Receiver continuity outside Home

**Deferred.** Revisit only when a viable route depends on the existing
receiver surviving a foreground change. Never open, release or reuse
another client’s handle. Do not read [`hdmi_status/hdmi.p3`](../research/c1-hdmi-interface-map.md#passive-hdmi-1-timing-on-home).

The [Home receipt](c1-journal.md#hdmi-1-timing-on-home) and the
[resource launch](c1-journal.md#sub0-resource-015-launch) leave this
open. Prepare a fresh bounded reader offline using the [qualified timing
filter](../build.md#passive-hdmi-1-timing). Preserve the spent runs.
When the owner is ready with a steady HDMI 1 laptop signal, compare
Home with an owner-selected, already installed nonplaying foreground
app during normal use. Observe one settled state at a time. No automated
launch, input selection, display mode change or receiver operation.

The historical `observe.cjs` requires Home and a fixed sequence of
resolutions (lines 8–15, 69 and 101). Do not rerun it or drop those
checks. Bind each new stage to one known foreground and the same
confirmed active dimensions. Keep one pinned connection, at most
12 reads and 16 seconds of work per stage with confirmed closure.
Retain the original metadata, byte and timeout limits.

Require the expected foreground, both sinks vacant and both scalers free
before, between and after two samples per state. Record only the receiver
indices paired with HDMI input 0, lock, dimensions and counter deltas.
Stop on preview, playback, state mismatch, ambiguous allocation, missing
data, timeout or uncertain closure. A matching signal with lock and
advancing AVI receive counts in both states would support testing with
an existing receiver. It cannot prove uninterrupted ownership, motion,
or safe release. This check does not reopen the picture trial.

### Conditions for a future picture trial

**Optional local control, separate authorization required.** If distinguishing
blanking from removal needs hardware, first qualify a passive observer
independent of the client.
Use the proven local pair to compare MAIN alone, both clips advancing,
SUB blank while still attached, motion restored and SUB removed with MAIN
continuing. Match each state to the correct sink and require independent
removal evidence. Skip this control if attachment cannot be distinguished
or blanking requires an unqualified operation. No raw memory or register
access, processor commands, installation or playback in this investigation.

**Future picture trial.** When qualified and separately authorized, use one laptop on HDMI 1
at fixed 1920 × 1080 progressive 60 Hz with a moving clock. Start from
Home with MAIN and SUB0 idle. Do not switch to HDMI 1 first. Confirm the
actual signal, receiver allocation and lock before launch and track receiver
continuity as the foreground changes. Stop on loss or ambiguity. Match the
fresh three-unit SUB grant and the app's SUB0 context to HDMI selector 3.
Check the MAIN holder independently before, during and after the inset.
Move the laptop pointer on cue during the observation interval. Require
both fresh motion and that response inside the centered rectangle.
Stop on focus loss, Back, MAIN activity, ownership change or timeout.
Require a matched disconnect reply, independent disconnection evidence,
grant release and normal viewing, audio and controls after exit.
No blind retry. If the grant and geometry are correct but the picture
is missing, establish whether HDMI 1 has a live receiver without a MAIN
switch before any HDMI 4 work.

## HDMI 4 and a silent local clip

**Parked.** The [browser comparison](../research/c1-hdmi-interface-map.md#can-a-browser-clip-leave-hdmi-4-active)
found no forced suspension in one activation policy. It could not prove
a distinct clip window or first SUB grant. Skip another plain MP4 run,
CSS changes, launch-order changes and timer experiments.

Reopen only with evidence that the file reaches its own window, requests
three SUB units first without requesting MAIN, and can unload independently
while the [HDMI 4 preview](../../apps/phase2-hdmi-preview/preview.js#L55-L69)
remains active. A future authorized trial would require overlapping PS5
motion and clip clock progress, then uninterrupted PS5 motion and sound
after closing the clip. This cannot qualify a physical HDMI input on SUB0.

**Native 0.1.13 stays parked.** The [mixed worker](../../native/phase2-hdmi-clip/main.cpp#L15-L49)
uses the [Phase 1 player](../../native/phase1/smp-session.h#L74-L94).
[Idle lifecycle passed](c1-journal.md#hdmi-4-and-silent-clip-0113-lifecycle).
[Playback preflight](c1-journal.md#hdmi-4-and-silent-clip-playback-preflight)
stopped at 0/4 with no launch. Preserve the [runner checks](../../scripts/run-hdmi-clip.cjs#L106-L123),
[same-boot requirement](../build.md#hdmi-4-and-silent-clip-probe), IPKs and receipts.
The SUB0 resource app has separate permissions. No identity substitution,
policy change, reactivation or repeat preflight.

## HDMI 4 and HDMI 1

**Parked until a physical source moves on SUB0 alone.** Add HDMI 4
on MAIN only after HDMI 1 passes. Use fixed 1920×1080p60 on both
sources with VRR and FreeSync off. Check the actual output modes
before interpreting the [two 960×540 panes](../research/c1-hdmi-interface-map.md#can-the-controller-place-the-two-hdmi-windows-side-by-side).
For the reversed placement, first
prove HDMI 4 alone on SUB0. In one continuous observation match distinct
receiver grants to both physical ports and their display contexts.
Keep the first receiver active through the second start. Check for
[app-wide foreground changes](../research/c1-hdmi-interface-map.md#does-hdmi-4-startup-restart-or-unload-hdmi-1)
and renewed MAIN requests. A [fresh format message](../research/c1-hdmi-interface-map.md#does-hdmi-1-produce-fresh-timing-for-sub0)
can arrive while muted.

For this first pairing prefer [audio from HDMI 4 alone](../research/c1-hdmi-interface-map.md#does-ps5-audio-displace-either-hdmi-picture-grant).
Do not require an audio switch to establish two moving pictures.

**Pass condition.** The owner sees different content advancing on both inputs during the same interval. Closing either pane leaves the other advancing. After exit the owner confirms normal viewing, sound and remote control.

Use one teardown owner per pane. Close by [pipeline ID](../research/c1-hdmi-interface-map.md#can-hdmi-1-keep-sub-when-hdmi-4-gets-main-without-a-takeover).
In the model a shared client disconnect released both receivers.
Keep the parent alive until child
cleanup finishes and require a matched successful owner reply, even
with a grant. The [wrapper](../research/c1-hdmi-interface-map.md#can-the-app-confirm-sub0-disconnected-before-removing-the-client)
can release SUB before a reliable display result. Its [shutdown](../research/c1-hdmi-interface-map.md#who-owns-the-first-inset-disconnect)
can remove a replacement under a reused context. No forced reset or
blind retry. The single-pane safeguards still apply.

### HDMI 4 on the secondary scaler

**Parked.** Reopen with an app-permitted caller that reaches the physical
video child after initialization and before it prepares its first request.
Skip [managed preload](../research/c1-hdmi-interface-map.md#does-the-managed-pipeline-forward-setsink-to-the-hdmi-video-child),
registration-only attach and default input switches. The
[direct child checks](../research/c1-hdmi-interface-map.md#can-the-app-select-sub0-directly-on-the-video-child)
also rule out another ID trace for the same setter, changing window
class or type, and adding a sink label to video metadata.
If another caller uses the [resource owner's cache](../research/c1-hdmi-interface-map.md#registered-parent-and-cached-secondary-command),
keep HDMI 1 outside that group. The cache outlived child detachment.

The first useful trial would run HDMI 4 alone. Match the physical session
to its video child and retain its first request, quantity and grant indices.
Require `SUB_SCALER` quantity 3 first with no `MAIN_SCALER`.
Verify a moving PS5 picture on `SUB0`, `MAIN` free and normal restoration
on exit. Only then would adding HDMI 1 test overlap.

### Limits for either placement

Keep both type-15 receiver indices, conflict codes and overlapping ownership
in one trace. [Capacity](c1-journal.md#hdmi-receiver-capacity) is four
inputs and two receivers. The [allocator replay](../research/c1-hdmi-interface-map.md#two-hdmi-receivers-in-the-c1-allocator)
can replace an existing grant. Prefer fixed 60 Hz with VRR and FreeSync
off for both sources. [Signal modes](../research/c1-hdmi-interface-map.md#when-does-hdmi-signal-mode-block-video-notifications)
can consume the secondary scaler. Changing format alone does not reopen a trial.

For the next eligible run, record each input’s active resolution, refresh rate,
Game Optimizer and VRR/FreeSync state where known. A [1080p desktop still
sent 4K60](c1-journal.md#hdmi-1-timing-on-home). Note SIMPLINK status and
whether any HDMI-CEC devices are connected. Mark missing details `unknown`
without extra queries or settings changes. [LG’s Dual PC Monitor limits](https://www.lg.com/it/supporto/supporto-prodotto/risoluzione-anomalie/help-library/cs-CT20154005-20152532939115/)
for Game Optimizer and SIMPLINK apply to supported newer models. Their
effect on C1 routing is unknown.

### Completed attempts

| Leave closed | Reason |
|---|---|
| [Default browser pair](c1-journal.md#browser-hdmi-pair--40-second-retry) | Handoff with both elements attached. Changing CSS, timers or button order supplies no new placement mechanism. |
| [Ordinary HDMI 1 open](../research/c1-hdmi-interface-map.md#where-does-the-hdmi-video-connector-get-its-owner) | Browser and stock runs rejected the proposed parent. The ordinary open clears a supplied parent ID. |
| [Receiver watch](../research/c1-receiver-decoder.md) and [stock switch](#single-input-hdmi-4-scaler-replay) | An index or current holder cannot establish control of the first scaler request. Do not repeat a switch or reconnect. |
| [Display services](../research/c1-hdmi-interface-map.md#can-the-registered-display-services-select-sub0-before-acquisition) and [driver callback](../research/c1-hdmi-interface-map.md#does-the-hdmi-plug-ins-sub-scaler-request-select-the-video-childs-role) | No early selector found. Availability alone cannot set the child's role. |
| [Fixed port 5](../research/c1-hdmi-interface-map.md#what-does-the-native-callers-fixed-port-5-select), [capture](../research/c1-hdmi-interface-map.md#can-hdmi-1-supply-live-frames-while-hdmi-4-keeps-main), [Zoom In](../research/c1-hdmi-interface-map.md#can-zoom-in-show-hdmi-1-while-hdmi-4-keeps-main) and [AVF](../research/c1-hdmi-interface-map.md#can-avf-select-hdmi-1-for-pip) | Reopen only for a different evidenced caller or provider that can select an independent physical source while preserving MAIN. |

### HDMI 1 move after startup

**Parked.** The [caller review](../research/c1-hdmi-interface-map.md#move-hdmi-1-to-sub0-before-opening-hdmi-4)
found no app-permitted sender. The [shared-context replay](../research/c1-hdmi-interface-map.md#can-the-tv-enhancer-inset-leave-main-free)
still updated the cached window after the client became inactive. Skip repeated
level, property, window-ID, handle, layout, timer and format experiments.

Look for a supported role change on the same video child or existing C1
evidence from the [HDMI inset report](../research/prior-art.md#c1-hdmi-and-twitch-follow-up-2026-12-15).
Separate initial motion before the stream starts from sustained motion
after it ends. In either interval, match the same HDMI 1 context to SUB0
and all three SUB units while independently confirming MAIN stays free.
Before a trial, verify bounded cleanup on exit, error and client loss.
Keep the following order if new evidence arrives.

1. Establish an app-owned [physical port-1 open](../research/c1-hdmi-interface-map.md#can-the-playback-frontend-route-physical-hdmi-1-and-preserve-the-owner)
   and sound path. Distinguish fresh creation from boot-session adoption
   before touching the session. The reply ID alone is insufficient.
   The [parent-lifetime core](../build.md#hdmi-1-ownership-probe-core)
   is host-tested and linked for ARM without a launch entry point.
2. Trace the new caller offline through MAIN release, SUB request,
   reconnection and rejection. Before a move, a separately authorized
   single-input trial must join fresh parent registration, backend open,
   port selection, video child and accepted owner reply to a moving
   laptop picture. Keep the parent alive until child cleanup completes.
3. Require the same HDMI 1 context moving on SUB0 with MAIN independently
   verified free before considering HDMI 4. A denial, missing join,
   freeze, handoff or uncertain cleanup ends that configuration.

## Two built-in TV channels

**Parked.** The [DVB checks](../research/c1-hdmi-interface-map.md#dvb-attachment-candidates)
found no second watch sharing the tuner. Reopen for two distinct
free-to-air services on one multiplex with separate demux, decoder and
output grants. Match each owned `broadcastId` to its full backend ID.
Global status cannot do that. Require simultaneous motion, continuity
after closing one pane and normal restoration.

## HDMI 4 and a live TV channel

**Parked.** The [browser trial](c1-journal.md#hdmi-4-and-live-tuner-playback)
replaced HDMI 4 with the tuner. Require an app-owned secondary path for
[either the tuner](../research/c1-hdmi-interface-map.md#tuner-secondary-allocation)
or [HDMI 4](../research/c1-hdmi-interface-map.md#hdmi-4-secondary-allocation).
A move must also release MAIN. Use only an already-tuned channel.
Require both pictures advancing and HDMI 4 continuity after tuner close.
Stop on takeover, freeze, channel change or ambiguous teardown.

## Feasibility of a fresh HDMI 2 capture

**Parked.** Match a fresh session to its own port, receiver grant and
first video scaler request. An ordinary switch can release or reuse the
first session. Preserve the [HDMI 1 + HDMI 2 design and timing gates](archive/c1-dual-hdmi-design.md#fresh-hdmi-2-capture-requirements).

## Single-input HDMI 4 scaler replay

The [switch capture](../research/c1-hdmi-interface-map.md#can-the-saved-trace-identify-the-requester-at-line-3252)
could not attribute the first request to HDMI 4. The [PS5 observation](c1-journal.md#current-scaler-holder-status)
identified the current holder only. Use [offline replay](../build.md#offline-host-checks)
for collector changes.

## TV readiness

- **Offline work** can proceed with the TV off. Use saved files and receipts when
  they answer the question.
- **Unattended testing.** The owner authorizes bounded checks across threads
  when the procedure can run and finish safely without an observer. If live
  evidence is needed, use the configured Home Assistant integration or the
  owner's signed-in browser to check C1 power. If confirmed off, you may wake
  it for the check without asking again. Restore and verify standby only if
  you woke it and nobody has taken over. Leave an already-on TV on. If state
  is uncertain, avoid power actions. Record telemetry separately from visual
  observations. Explicit trial and observer requirements still apply.
- **Live read-only work** needs a reachable TV. For ordinary reads, use the TV
  while it is awake in normal use when possible. Respect any owner request to
  leave it off. When power state is unknown, use the connection attempt already in
  the bounded procedure. Home and a new owner timer are unnecessary for an
  ordinary read. A connect timeout leaves the TV's power and service state
  unknown. Stop at the attempt's bound and preserve the receipt.
- **State-dependent evidence** should come from the state being investigated.
  For HDMI runtime questions, record the known power, viewing and source state
  that matters to the result. Keep owner observations separate from machine
  receipts. Use passive reads alongside normal viewing when they can answer the
  question within their bounds.
- **Physical HDMI trials** require the awake TV, the specified live sources,
  owner observation and restoration access, and explicit trial scope. Put any
  required evidence collection inside the trial's existing time and cleanup bounds.

Powering on the TV does not reopen spent attempts or authorize app acquisition.
Keep live research within the [standing read-only scope](../safety.md#standing-read-only-permission).

## Browser HDMI 4 preview

The [browser unload replay](../research/c1-hdmi-interface-map.md#does-each-browser-hdmi-player-send-its-own-close)
and [service retry](../research/c1-hdmi-interface-map.md#does-the-service-retry-close-after-the-stop-reply)
cover a delivered stop reply. The [restored lock notification](../research/c1-hdmi-interface-map.md#does-the-lock-notification-expire-a-missing-stop)
did not unlock a missing stop in simulation, and [LS2 installed no default
per-call deadline](../research/c1-hdmi-interface-map.md#does-ls2-add-a-default-timeout-for-stop)
on the saved one-reply path. The [native app records acknowledgments while
retaining hardware release as unknown](../../native/phase2-hdmi-picture/session.cpp#L266).
No app change or repeated acknowledgment review is needed. Resume for independent
release evidence or a distinct app-permitted caller that selects the physical
child's secondary role before its first scaler request. Missing-reply recovery
and physical release remain unknown. Do not retry closing a stale ID or assume a
second player shares the first caller.

All completed browser trial scopes are spent. Preview 0.1.0 and the browser
pair trials closed, including the 0.1.5 tuner trial. Behavior during a media
hang and physical release remain unknown. A new pair trial needs an evidenced
change to placement, reviewed cleanup and fresh owner scope.
[HDMI pair result](c1-journal.md#browser-hdmi-pair--40-second-retry) · [Tuner result](c1-journal.md#hdmi-4-and-live-tuner-playback)

## Active experiments and restoration

### Restoration and stop rules

Acquisition, app install/launch, permission/policy changes, service restarts and
power actions are outside passive permission. Any future active proposal must
retain the [0.1.12 contract](../../native/phase2-hdmi-candidate-0.1.12/README.md).

| Stage | Bound |
|---|---|
| Start and focus | Both strict three-second guards, one-second focus, 32 events and 100 ms each for dispatch and witness arming |
| Playback and exit | End progression by issue +17 s. Preserve the native immediate-exit alarm at issue +22 s. |
| Witness and collection | Witness at issue +25 s, collection at dispatch +27 s, two connections capped at 30 s each |
| Evidence | App report up to 2 KiB and witness up to 256 bytes |

Keep normal PowerShell attached through any separately authorized launch and
collection. Deliver the submission cue promptly. Use fresh exclusive slots,
current artifact/boot/admission checks, only owned returned IDs for cleanup and
explicit post-run restoration. Missing/conflicting/partial evidence or impaired
picture/sound/remote stops progression. No automatic retry, extra/late retrieval,
deadline widening, service restart or power action. Collection must never postpone
normal remote/Home restoration. Acknowledged stop/close, cache clearing and
process absence do not prove hardware release.
