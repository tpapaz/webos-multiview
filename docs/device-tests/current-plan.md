# C1 Phase 2 device plan

[Current status](../../STATUS.md) · [Trial receipts](c1-journal.md) · [Route history](../research/c1-hdmi-evidence-ledger.md#research-history)

All pair trials use a single foreground MultiView app with a separate pane for
each source. Success requires independently advancing pictures in those panes
during the same interval and continued playback in the remaining pane when
one source closes.

The [C1 readiness table](../../STATUS.md#c1-trial-readiness) lists the
evidence needed to reopen each parked trial.

## HDMI 1 alone on SUB0

**[Readiness 0.1.2 passed on the C1](c1-journal.md#sub0-readiness-012-launch).**
Before the upgrade, the reader received its own successful
status reply, showed green and exited normally. Both sinks appeared
vacant in that snapshot. All reader attempts are spent. Preserve the
private traces. Do not retry startup, repeat the unchanged
[permission comparison](c1-journal.md#hdmi-1-sub0-readiness-installation)
or change policy or caller identity.

**[Resource permission check complete](c1-journal.md#sub0-resource-client-permissions).**
The 0.1.2 reader's private role and the library's generated name
have metadata coverage for all five media methods and both callbacks.
The 0.1.4 launch confirmed admission. A real grant is unknown. No repeat metadata
query, alternate identity or policy change is indicated.

**[Recovery verified conditionally offline](../research/c1-hdmi-interface-map.md#client-loss-before-grant-delivery).**
A matching disconnect with a subscription in place reclaimed three units
and preserved MAIN. A failed subscription followed by connected status
and transport loss left all three units held. Registration success and
a process timeout cannot establish recovery.

**[Subscription check implemented offline](../research/c1-hdmi-interface-map.md#subscription-confirmation-before-acquisition).**
The unpackaged lab requires both the subscription acknowledgment and
the matched success for this registration before requesting SUB. Missing
or invalid evidence stops the attempt and requests cleanup. A trace from
the development connection cannot substitute for the app's own observation.

**[Registration 0.1.3 attempt spent](c1-journal.md#sub0-registration-013-launch).**
The previous build reached the observer after OK and exited
77 before creating a resource client. Home and normal operation returned.
Preserve the trace. Do not retry this IPK, extend the observer wait,
elevate the monitor, change policy, substitute an external trace or
attempt manual unregister. No media registration was made.

**[C++ confirmation route closed](../research/c1-hdmi-interface-map.md#can-the-native-client-confirm-its-own-subscription).**
The public resource client hides the subscription result. Neither status
callback distinguished both replies from a failed send. Do not repeat
the getter, observer or callback comparison.

**[Direct callbacks passed offline](../research/c1-hdmi-interface-map.md#direct-ls2-subscription-and-removal).**
Use one resource handle, single replies for registration and removal,
and `LSCall` for both subscription replies. Keep the subscription until
removal is confirmed. Treat a missing reply, failed cancellation or
unknown registration ID as unresolved. Do not retry or use an old ID.
The guest used synthetic transport with no real admission check.

**[Registration 0.1.4 passed on C1](c1-journal.md#sub0-registration-014-launch).**
The [installed app](c1-journal.md#sub0-registration-014-installation)
is stopped and its exclusive trace is occupied. Registration, both
subscription replies, the matching removal reply and local cleanup
were confirmed. The two new SAM rows appeared in reverse order. Their
timestamps and status confirmed a normal exit. Preserve the original
receipt and the separate exit review. No retry or manual unregister.

**Next offline.** Use the saved media server and the direct client's
validated subscription to test one simulated three-unit SUB grant and
release with no display connection. Require a matching inbound
`acquireComplete` from the same media peer and a complete set of SUB
indices for the current ID. Verify release independently of unregister
and check that MAIN is unchanged. Include missing or late completion
and rejected release. Keep ambiguous ownership unresolved. No live
acquisition, new package or TV trial is authorized by this result.

**Picture test is blocked.** Bound registration and acquisition, confirm
release and unregister independently, and qualify recovery from a rejected
or missing display disconnect and process exit. Never abandon the resource
owner while SUB0 may still be connected. Require an independent MAIN
holder check. Do not install or run the lab binary.

When qualified and separately authorized, use one laptop on HDMI 1
at fixed 1920 × 1080 progressive 60 Hz with a moving clock. Start from
Home with MAIN and SUB0 idle. Do not switch to HDMI 1 first. Match the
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

## HDMI 4 and HDMI 1

**Pass condition.** The owner sees different content advancing on both inputs during the same interval. Closing either pane leaves the other advancing. After exit the owner confirms normal viewing, sound and remote control.

**Separate display client, offline only.** The [MAIN loss replay](../research/c1-hdmi-interface-map.md#can-hdmi-1-keep-feeding-sub0-when-hdmi-4-takes-main)
kept the HDMI 1 receiver record and SUB0 selector. A failed processor
message left the same selector values. Skip another status watch,
same-ID reconnect or default pair trace. The [inset replay](../research/c1-hdmi-interface-map.md#can-multiview-hold-a-secondary-scaler-for-an-hdmi-1-inset)
kept a separate three-unit SUB grant and both receivers through MAIN
takeover. The [registration comparison](../research/c1-hdmi-interface-map.md#can-the-wrapper-register-like-the-working-secondary-player)
also granted three units after MAIN takeover. The missing-parent control
received the same grant. Require a matched, successful owner reply for
the new child, even if initialization succeeds and the grant is complete.
The [disconnect checks](../research/c1-hdmi-interface-map.md#can-the-app-confirm-sub0-disconnected-before-removing-the-client)
rule out using the wrapper callback, SUB release, an inactive status or
“Video not connected” to authorize unregister. Before a trial, establish
app access, source continuity, a fresh reply to the inset's own request
and independent evidence of teardown before releasing SUB and removing
the client. The [direct request replay](../research/c1-hdmi-interface-map.md#who-owns-the-first-inset-disconnect)
showed that wrapper shutdown can disconnect a new inset under a reused
context. Require one teardown owner and bounded recovery for rejected
or missing replies with MAIN intact. Do not reuse a pending context,
reconnect to force a reset or infer success from finalize.
Keep the parent alive through child cleanup. Skip blind retries, Starfish
sink variations, isolated reservations and single-unit helper calls.
A future trial must distinguish a child update from an app-wide one,
check for policy unload and show continued receiver ownership and motion
on SUB0 while HDMI 4 holds MAIN. The [receiver controls](../research/c1-hdmi-interface-map.md#does-hdmi-1-produce-fresh-timing-for-sub0)
show that even a fresh format message can arrive during mute. A fixed
format can also go unchanged while sampling continues. Require distinct
visible motion on each input across takeover.

The [Starfish display replay](../research/c1-hdmi-interface-map.md#does-releasing-main-suppress-sub0)
preserved the inset's prior state, including existing suppression.
The [single-inset replay](../research/c1-hdmi-interface-map.md#hdmi-1-on-sub0-with-main-free)
reached that request through the service with MAIN disconnected.
Distinguish a request from applied mute state. A successful connect,
cached flags or an unmute request alone cannot establish visibility.
No device trial is ready.

**Zoom In and AVF are parked.** The [Zoom In results](../research/c1-hdmi-interface-map.md#can-zoom-in-show-hdmi-1-while-hdmi-4-keeps-main)
separate mirroring from independent PiP. The [AVF check](../research/c1-hdmi-interface-map.md#can-avf-select-hdmi-1-for-pip)
found no provider in scope. Skip a repeat lookup or HDMI switch.
Resume offline if a C1 provider, alias mapping or working caller emerges.
Verify that it can select a physical PiP source while preserving MAIN
and that MultiView can use it before considering a trial.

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

The [offline two-receiver comparison](../research/c1-hdmi-interface-map.md#two-hdmi-receivers-in-the-c1-allocator)
showed that a successful second request can replace the first. In any
future authorized pair trial, retain the two type-15 receiver indices,
conflict codes and overlapping ownership. Prefer fixed 60 Hz with VRR and
FreeSync off on both sources for the first comparison. The
[input plug-in](../research/c1-hdmi-interface-map.md#when-does-hdmi-signal-mode-block-video-notifications)
can withhold video information when a mode needs the secondary scaler
and it is unavailable.
Changing signal format alone does not reopen the default pair trial.

**Capacity check complete.** The [live provider](c1-journal.md#hdmi-receiver-capacity)
reported four inputs and two video receivers. The [offline replay](../research/c1-hdmi-interface-map.md#replay-with-measured-hdmi-capacity)
retained both assignments in either order. No repeat with active sources
is needed for these counts.

**Display provider check complete.** The [hub and configuration reads](c1-journal.md#display-providers-on-the-c1)
and [offline method table](../research/c1-hdmi-interface-map.md#can-the-registered-display-services-select-sub0-before-acquisition)
give no reason to repeat the lookup or call a display setter. The
[driver callback](../research/c1-hdmi-interface-map.md#does-the-hdmi-plug-ins-sub-scaler-request-select-the-video-childs-role)
reports availability. Reopen only for a different implementation or
an evidenced caller that sets the HDMI child's role in time.

### Completed attempts

- **Default browser pair, closed.** The first attempt produced no visible first picture. The second missed the HDMI 1 start deadline. The third reached both inputs with HDMI 4 still attached. Its picture stopped when HDMI 1 played and resumed when HDMI 1 closed. Changing the timeout, CSS or button sequence leaves the routing unchanged. [Pair trials](c1-journal.md#browser-hdmi-pair--40-second-retry)
- **Ordinary HDMI 1 ownership, closed.** In independent browser and remote-selected runs, the same child that requested the main scaler received a rejected owner reply (63 → 67 and 111 → 114 respectively). The ordinary open clears a supplied parent ID. A repeat of either open has no new ownership mechanism. [Browser trace](../research/c1-hdmi-interface-map.md#where-does-the-hdmi-video-connector-get-its-owner) · [Stock trace](c1-journal.md#hdmi-1-selected-with-the-lg-remote)
- **Receiver monitoring, closed for this decision.** The original reconnect decoder checked the wrong resource type. Its receipt lacks the list needed to recover an index. The later bounded window retained no reportable completion. Even an indexed grant alone would not give the app control of the video child. [Receipts](c1-journal.md#stock-hdmi-1-receiver-grant-window) · [Decoder and completed procedure](../research/c1-receiver-decoder.md)
- **Other selectors, parked.** The stock Starfish caller selects fixed port 5. The reviewed window and pin handlers supply no ownership attachment. Output capture samples the selected picture. HDMI 2 has its own parked design. Reopen any of these only with evidence of a different physical-input or ownership mechanism. [Caller findings](../research/c1-hdmi-interface-map.md#what-does-the-native-callers-fixed-port-5-select) · [Capture review](../research/prior-art.md) · [HDMI 2 design](archive/c1-dual-hdmi-design.md)

### HDMI 1 move after startup

This alternate placement starts HDMI 1 first, then moves it to make room for HDMI 4.

**Paused.** The [offline caller review](../research/c1-hdmi-interface-map.md#move-hdmi-1-to-sub0-before-opening-hdmi-4)
found no permitted sender. Skip repeated level, property, window-ID and
local handle experiments. Resume only if new evidence identifies a
distinct app call that reaches the owned, running HDMI video child.
First follow it offline through MAIN release, SUB request and reconnection,
including rejection. A change to a local role or output record cannot
confirm release. The following steps remain conditional on that evidence.

1. **Parent lifetime prepared and tested offline. Device adapter unresolved.** The [native probe core](../../native/phase2-media-registration/ownership.cpp) holds its Starfish player through playback, stop, close and local teardown. The host fixture supplies the fresh, rejected and uncertain open outcomes. For the C1 the adapter still needs an evidenced app-owned physical port-1 open and a way to distinguish fresh creation from boot-session reuse before touching the logical session. The open reply's ID alone cannot establish this. The applicable frontend and effective port-1 sound path are unresolved. The ARM artifact is a linked core without a launch entry point. Keep the trial parked until the device adapter can meet this contract. [Build and test record](../build.md#hdmi-1-ownership-probe-core) · [Physical branch](../research/c1-hdmi-interface-map.md#can-the-playback-frontend-route-physical-hdmi-1-and-preserve-the-owner)
2. **Test ownership once if preparation succeeds.** This would be a separately scoped single-input trial. Pass only with a moving laptop picture and one ordered receipt joining the app's fresh parent registration, backend open, port-1 selection, video child's registration and accepted owner reply for that child. Close the owned session while the parent is alive, then release the parent and confirm restoration. A denial, missing join, failed picture or inconclusive cleanup ends this version of the experiment. A repeat needs a named change that addresses the recorded failure.
3. **Test the move before starting HDMI 4.** Only after ownership passes and an app-permitted selector uniquely targets that video path, observe the same HDMI 1 context move from MAIN to SUB0, MAIN clear and the laptop resume motion. A setter acknowledgment alone is insufficient. If the move fails, stop there. [Move and observation contract](../research/c1-hdmi-interface-map.md#move-hdmi-1-to-sub0-before-opening-hdmi-4)
4. **Test overlap once after the move passes.** Start HDMI 4 on MAIN, verify the pass condition above, close each owned session and record restoration. A freeze or handoff closes this configuration. Record which gate failed in the journal before considering a different mechanism.

## Two built-in TV channels

**Parked on C1.** The offline allocator rejected a second ordinary DVB
watch at tuner allocation. The dual-stream purpose and legacy PiP caller
did not attach a second DVB service. Reopen with evidence of an app-owned
watch session that shares the tuner and acquires a distinct demux, decoder
and secondary output. Use two distinct free-to-air services from the same
multiplex. Verify both panes advance, closing the second leaves the first
live, and normal viewing returns after exit.
Correlate tuning status with each owned `broadcastId` and confirm a separate
decoder grant for each full backend pipeline ID. The global current-video
status covers the active broadcast.
[DVB attachment checks](../research/c1-hdmi-interface-map.md#dvb-attachment-candidates)

## HDMI 4 and a live TV channel

**Default browser trial complete.** HDMI 4 moved first, the live channel
replaced it, and HDMI 4 resumed when the tuner closed. The scheduled app
close and normal viewing were confirmed. **Active trials are paused.** Reopen
when a route under the app's own identity can acquire the secondary scaler
for either source. A move after startup would need to show the same owned
session advancing on `SUB0` and release of `MAIN_SCALER` before the second
source opens. The read-only snapshot showed the stock tuner on `MAIN` and
`SUB0` idle. The examined tuner and HDMI selectors have no group coverage
for the probes. [Playback result](c1-journal.md#hdmi-4-and-live-tuner-playback) · [Tuner evidence](../research/c1-hdmi-interface-map.md#tuner-secondary-allocation) · [HDMI 4 evidence](../research/c1-hdmi-interface-map.md#hdmi-4-secondary-allocation)

The eventual trial would pair the PS5 through the physical HDMI 4 jack with an
already-tuned antenna or cable channel from the C1's built-in tuner. Pass when
both pictures advance together and HDMI 4 keeps moving
after the tuner closes. Stop if the preview replaces HDMI 4, either picture
freezes, the channel changes unexpectedly or teardown is ambiguous.

## HDMI 4 and a silent local clip

**Deferred fallback.** The installed 0.1.13 probe passed idle setup and
cleanup. Its playback preflight found zero coverage for the four HDMI methods
and submitted zero launches. [Playback preflight](c1-journal.md#hdmi-4-and-silent-clip-playback-preflight) · [Probe and worker design](../research/c1-smp-ndl-resource-path.md#isolating-clip-playback-from-hdmi-cleanup)

## Feasibility of a fresh HDMI 2 capture

The native HDMI 1 + HDMI 2 design remains parked. Its capture contract
requires a fresh session, the receiver grant tied to its physical port,
and the video child's first scaler request. An ordinary input switch can
release or reuse the first session. [Parked design and evidence requirements](archive/c1-dual-hdmi-design.md#fresh-hdmi-2-capture-requirements)

## Single-input HDMI 4 scaler replay

The completed stock switch captured a main-scaler request whose child
could not be attributed to port 4. The visible-PS5 watch established
the current HDMI 4 holder. Neither answers whether our app can select
the secondary scaler at startup. The switch and holder investigations
are closed for this decision. Use the offline replay suite for collector
changes. [Switch evidence](../research/c1-hdmi-interface-map.md#can-the-saved-trace-identify-the-requester-at-line-3252) · [Holder observations](c1-journal.md#current-scaler-holder-status) · [Replay checks](../build.md#offline-host-checks)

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
retain the [0.1.12 contract](../../native/phase2-hdmi-candidate-0.1.12/README.md):
both strict three-second guards, issue+17-second progression, one-second focus,
32-event bound, native22-second immediate-exit alarm,100 ms dispatch and witness-arm sub-bounds,
issue+25-second witness, two30-second connection caps and dispatch+27-second
collection; app report cap2 KiB, witness256 bytes. These are preserved constraints,
not a queued launch or authorization to replay an old runner.

Keep normal PowerShell attached through any separately authorized launch and
collection; deliver the submission cue promptly. Use fresh exclusive slots,
current artifact/boot/admission checks, only owned returned IDs for cleanup and
explicit post-run restoration. Missing/conflicting/partial evidence or impaired
picture/sound/remote stops progression. No automatic retry, extra/late retrieval,
deadline widening, service restart or power action. Collection must never postpone
normal remote/Home restoration. Acknowledged stop/close, cache clearing and
process absence do not prove hardware release.
