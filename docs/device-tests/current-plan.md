# C1 Phase 2 device plan

[Status and installed versions](../../STATUS.md) · [Device journal](c1-journal.md) · [Research history](../research/c1-hdmi-evidence-ledger.md#research-history)

**No TV run is scheduled.** Only the [source check](#physical-source-at-load)
is current. [TV readiness](#tv-readiness) and [restoration rules](#restoration-and-stop-rules)
apply throughout. No prior trial authorizes another launch, installation,
acquisition, permission change or power action.

## HDMI 1 alone on SUB0

**Physical milestone. No active trial.** A moving laptop clock must
respond to the owner on HDMI 1 in the secondary pane while MAIN stays
free. The [local-only control](archive/lg-c1-phase-1.md#mainsub-010-b-only-control--tv-tested-2026-11-11)
already proved the pane can show decoded video without starting A.

| Route | What would reopen it |
|---|---|
| Managed HDMI player | Identify an app-permitted caller that reaches its own initialized physical HDMI video child before the first scaler request. Match the first three-unit SUB grant to that child, show MAIN stays unused and establish bounded teardown. [Early role replay](../research/c1-hdmi-interface-map.md#hdmi-4-startup-replay) · [Delivery limits](../research/c1-hdmi-interface-map.md#can-the-app-select-sub0-directly-on-the-video-child) |
| Direct [picture lab](../build.md#direct-picture-lab) | **Unsafe to test.** Independently distinguish removal from blanking and keep SUB protected until removal through failure and client loss. The [loss handler](../research/c1-hdmi-interface-map.md#does-reassignment-wait-for-display-cleanup) allowed reassignment before display cleanup. Keep the lab unpackaged. |

### Physical source at load

**One offline check.** Does the managed media player have an app-facing
load path that selects physical HDMI 1 and creates its own secondary
presentation? Check the saved source selectors and SDK call sites for an
actual input argument before tracing more playback code.

1. Require a caller that passes a selectable physical port into the
   managed load itself. Look for its first consumer. The browser
   [external selector](../research/c1-hdmi-interface-map.md#can-javascript-select-the-hdmi-sink)
   opens a separate player. The [local player](../research/c1-hdmi-interface-map.md#where-the-player-chooses-its-source)
   supplies VDEC. Neither qualifies. Exclude the
   [fixed port 5](../research/c1-hdmi-interface-map.md#what-does-the-native-callers-fixed-port-5-select)
   and the [later setter](../research/c1-hdmi-interface-map.md#does-the-managed-pipeline-forward-setsink-to-the-hdmi-video-child).
2. Stop if no distinct caller exists in the saved material. A missing
   media process, a string, a fabricated source descriptor or a supplied
   owner ID cannot establish the path. Record the missing link once.
   No TV collection, prototype or trial follows from that result.
3. Only for a real caller, follow the same owner from the physical port
   to its video child and first scaler request. Require three SUB units,
   no MAIN and independent cleanup before considering any trial.

### Evidence to keep and work to skip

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
  queued disconnect on a MAIN control even after failed start. Repeating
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
on MAIN only after HDMI 1 passes. For the reversed placement, first
prove HDMI 4 alone on SUB0. In one continuous observation match distinct
receiver grants to both physical ports and their display contexts.
Keep the first receiver active through the second start. Check for
[app-wide foreground changes](../research/c1-hdmi-interface-map.md#does-hdmi-4-startup-restart-or-unload-hdmi-1)
and renewed MAIN requests. A [fresh format message](../research/c1-hdmi-interface-map.md#does-hdmi-1-produce-fresh-timing-for-sub0)
can arrive while muted.

**Pass condition.** The owner sees different content advancing on both inputs during the same interval. Closing either pane leaves the other advancing. After exit the owner confirms normal viewing, sound and remote control.

Use one teardown owner per pane. Keep the parent alive until child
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
found no app-permitted sender. Skip repeated level, property, window-ID
and handle experiments. Keep the following order if new evidence arrives.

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
- **Live read-only work** needs a reachable TV. For ordinary reads, use the TV
  while it is awake in normal use. Defer when the owner says it is off or in
  standby. When power state is unknown, use the connection attempt already in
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
