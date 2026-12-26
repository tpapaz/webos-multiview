# Current status

LG OLED55C14LB · firmware 03.53.45 · Phase 2 · 2026-12-25
[Reopening conditions](docs/device-tests/current-plan.md#hdmi-1-alone-on-sub0) · [Milestones](ROADMAP.md#phase-2-route-to-two-pictures) · [Research history](docs/research/c1-hdmi-evidence-ledger.md#research-history) · [Documentation](docs/README.md)

**Phase 2, milestone 2 of 4.** The controls passed. The next physical
milestone is one live HDMI 1 picture on SUB0 with MAIN free and safe
cleanup. The [roadmap](ROADMAP.md#phase-2-route-to-two-pictures) then
pairs the laptop on HDMI 1 with the PS5 on HDMI 4, targeting 1080p60
on each. HDMI 1 + HDMI 2 requires separate proof.

**Research through stage 312. No picture trial is ready.** Each HDMI input has
played individually. Both produced [fresh packets](docs/device-tests/c1-journal.md#paired-hdmi-packet-activity)
during the paired check. We have yet to see two independently moving
HDMI pictures or a physical HDMI picture on SUB0.

## One next step

**Find a supported way for the app to change its own HDMI 1 video child's
role.** Alternatively, look for existing C1 evidence of that same child
keeping HDMI 1 live on SUB0 with MAIN independently confirmed free,
before a companion stream starts or after it ends.

In the [TV Enhancer display replay](docs/research/c1-hdmi-interface-map.md#can-the-tv-enhancer-inset-leave-main-free),
disconnecting MAIN left SUB0 listed but the HDMI client inactive.
With fresh timing, the [AV replay](docs/research/c1-hdmi-interface-map.md#which-target-gets-the-mute-when-hdmi-1-leaves-main)
requested SUB0 mute on that disconnect.
The decoder control stopped before connection. This offline result
leaves the reported HDMI and Twitch pairing unresolved.

**Reopening gate.** For [startup on SUB0](docs/device-tests/current-plan.md#hdmi-1-alone-on-sub0),
show how the app delivers the secondary role to its initialized HDMI video
child before the first scaler request. Match all three SUB units to that
child with MAIN free. A [move after startup](docs/device-tests/current-plan.md#hdmi-1-move-after-startup)
requires independent evidence of MAIN release. Both need bounded cleanup
through client loss before a trial.
A separate frame path must preserve HDMI 4 on MAIN, protect a completed
HDMI 1 frame from reuse until release and bound both writer and reader shutdown.

## Review handoff

**December 25 checkpoint.** Keep project work in helpers and save a concise
checkpoint here if a helper or parent is interrupted. The earlier helper stopped
with a security warning; its [player and sender checks](docs/research/c1-hdmi-interface-map.md#does-each-browser-hdmi-player-send-its-own-close)
are independently complete, with no retry outstanding. The parent GPT-6.3 Astra
Persistent later saw a model/Daybreak compatibility warning during cleanup review.
Do not retry the stopped task.

**Verified:** stage 307 and 308 receipts reproduced in
`build/phase-2/c1-browser-unload-20261225-001/` (`timers.json`, `deadline.json`).
The app review found no hardware-release claim: acknowledgments never clear
acquisition uncertainty, and [reports retain `hardwareRelease: unknown`](native/phase2-hdmi-picture/session.cpp#L266).

**Unresolved semantics:** a partial exploratory offline model supplied a negative
result at the player's response boundary, then UTP returned true for stop. Close
showed the same only with a modeled exception path. These observations have no
immutable receipt or independent verification and establish neither normal
delivery nor a physical result. The existing `duplicate.json` backend outcomes
and physical-run app flags in
`build/reports/picture-0.1.12-20261115-001/report-host.jsonl` (lines 12–15 and 19)
remain separate evidence. A true wrapper reply cannot establish release.

## HDMI 1 + HDMI 4 findings

| Route | Current decision |
|---|---|
| CVI2 → IPP1, without SUB0 | **Candidate in simulation.** With HDMI 4 on MAIN, HDMI 1 cycled three buffer addresses without programming GSC1. [Both clock orders](docs/research/c1-hdmi-interface-map.md#can-the-clean-writer-stay-independent-as-the-clocks-drift) matched all 2,040 MAIN samples each. We supplied detection and interrupts. Physical lock, a completed frame the app can use and safe shutdown remain unknown. |
| Writer cleanup | **Unsafe to test.** The [acknowledgment](docs/research/c1-hdmi-interface-map.md#does-the-mcu-acknowledge-a-stop-after-processing-it) precedes command validation. In the [wait simulation](docs/research/c1-hdmi-interface-map.md#can-a-complete-window-reply-precede-the-last-ipp1-writes), IPP1 could update addresses after the pool cleared and a later window reply was posted. No physical transfer was measured. |
| Managed SUB0 | Both [stock clients](docs/research/c1-hdmi-interface-map.md#do-both-display-requests-follow-their-linked-hdmi-sources) requested MAIN. A [secondary role supplied before render](docs/research/c1-hdmi-interface-map.md#does-a-separate-scaler-prevent-a-late-hdmi-start) worked in simulation. An app-permitted way to set that role and verified cleanup remain missing. |
| Direct SUB0 | Keep the lab unpackaged. A [system owner](docs/research/c1-hdmi-interface-map.md#can-a-system-service-protect-sub0) must protect all three units through client loss until [new reads are blocked and outstanding reads finish](docs/device-tests/current-plan.md#sub0-reader-shutdown). |

**Skip completed work.** Do not repeat the InputCommon lookups or vary that
app's launch parameters. Skip paired packet checks, layout variations,
format changes alone, address polling, timed retries and [closed capture routes](docs/device-tests/current-plan.md#separate-capture-candidate).
See the [decision history](docs/research/c1-hdmi-evidence-ledger.md#research-history)
for route changes and the [offline checks](docs/build.md#c1-dual-processing-replays)
for scripts and receipt hashes.

## What moved on the C1

| TV observation | What it establishes |
|---|---|
| [Local clip B alone](docs/device-tests/archive/lg-c1-phase-1.md#mainsub-010-b-only-control--tv-tested-2026-11-11) | With A never started, the owner saw B’s clock advance. The presentation used SUB0 and all three SUB scaler units. |
| [Two local clips](docs/device-tests/archive/lg-c1-phase-1.md#current-conclusion-and-handoff) | Explicit `main_video` and `sub_video` worked. The final smoke measured 8.056 s together and 3.049 s of A continuing. Phase 1 remains partial. |
| [Native HDMI 4](docs/device-tests/c1-journal.md#0112-physical-hdmi-4--moving-picture-and-sound) and [browser HDMI 4](docs/device-tests/c1-journal.md#browser-hdmi-4--moving-picture-and-sound) | Moving PS5 picture with sound. A separate [stock observation](docs/device-tests/c1-journal.md#current-scaler-holder-status) placed HDMI 4 on MAIN. |
| [Browser HDMI 1 alone](docs/device-tests/c1-journal.md#browser-hdmi-1-connector-ownership) | Moving laptop picture. The matching video connection used MAIN. |
| [Browser HDMI 4 + HDMI 1](docs/device-tests/c1-journal.md#browser-hdmi-pair--40-second-retry) | HDMI 4 froze when HDMI 1 played and resumed after HDMI 1 closed. The run did not identify both scaler assignments. |

The [local player](docs/research/c1-hdmi-interface-map.md#can-a-native-presentation-client-reuse-hdmi-1-on-sub0)
selects a decoder output. The [browser HDMI player](docs/research/c1-hdmi-interface-map.md#can-javascript-select-the-hdmi-sink)
builds a different request. Copying the local sink label onto HDMI did
not establish a route to the HDMI video child.

## C1 trial readiness

**No active trial is scheduled.** The [two December 25 read-only lookups](docs/device-tests/c1-journal.md#inputcommon-launch-handler)
verified the InputCommon bindings and launch handler files. Home Assistant
confirmed standby after each, most recently at 11:46:03 UTC. No picture trial ran.

| Route | Disposition and evidence needed to reopen |
|---|---|
| HDMI 4 + silent local clip | **Candidate.** [Native 0.1.13](docs/device-tests/c1-journal.md#hdmi-4-and-silent-clip-0113-lifecycle) already combines the paths. Idle lifecycle passed. [Preflight](docs/device-tests/c1-journal.md#hdmi-4-and-silent-clip-playback-preflight) found 0/4 UTP methods covered and submitted zero launches. Keep native playback parked. [Browser trial parked](docs/device-tests/current-plan.md#hdmi-4-and-a-silent-local-clip). |
| [HDMI 1 on SUB0](docs/device-tests/current-plan.md#hdmi-1-alone-on-sub0) | **Unsafe to test.** The direct lab needs independent evidence of removal and protection against early reassignment on failure or client loss. A managed HDMI path needs verified cleanup and a supported secondary role at startup or a [verified move](docs/device-tests/current-plan.md#hdmi-1-move-after-startup). |
| [HDMI 4 + HDMI 1](docs/device-tests/current-plan.md#hdmi-4-and-hdmi-1) | **Unknown.** Prove one physical input on SUB first. Require distinct live receivers and display paths, overlapping motion and continuity when either closes. |
| [HDMI 1 + HDMI 2](docs/device-tests/archive/c1-dual-hdmi-design.md) | **Parked.** Establish the second port’s own receiver and secondary presentation. Results from other ports cannot qualify this pair. |
| [HDMI 4 + tuner](docs/device-tests/current-plan.md#hdmi-4-and-a-live-tv-channel) / [two channels](docs/device-tests/current-plan.md#two-built-in-tv-channels) | The tuner replaced HDMI 4. A separate output or a second tuner service with its own decoder remains unproven. |

## Verified controls and artifacts

- **Native HDMI window.** Retain 0.1.12 as the working control. The same
  app ID was upgraded to 0.1.13. The [earlier UTP grant](native/phase2-hdmi-window/policy/README.md)
  was observed loaded in November before the later 0/4 result. Current
  admission is unknown. No activation, policy change or retry is planned.
- **Native SUB0.** [Resource 0.1.5](docs/device-tests/c1-journal.md#sub0-resource-015-launch)
  is installed and stopped. It briefly held and released all three units
  without a display connection. Earlier status and registration tests
  are spent. The [ARM picture lab](docs/build.md#direct-picture-lab)
  is built and ABI-checked, unpackaged and never TV-tested.
- **Browser.** Preview 0.1.0 showed HDMI 4. Pair probe 0.1.5 was installed
  for the [tuner test](docs/device-tests/c1-journal.md#hdmi-4-and-live-tuner-playback).
  All prior playback scopes are spent.
- **Receiver.** [Home timing](docs/device-tests/c1-journal.md#hdmi-1-timing-on-home)
  followed 1080p60 → 720p60 → 1080p60 with an existing receiver and both
  sinks idle. Continued delivery after Home and actual SUB0 motion are unknown.

See the [device plan](docs/device-tests/current-plan.md) for safety limits
and the [evidence ledger](docs/research/c1-hdmi-evidence-ledger.md#source-combinations)
for other combinations. A blocked route does not establish a hardware limit.
