# Current status

LG OLED55C14LB · firmware 03.53.45 · Phase 2 · 2026-12-20
[Next step](docs/device-tests/current-plan.md#physical-source-at-load) · [Milestones](ROADMAP.md#phase-2-route-to-two-pictures) · [Research history](docs/research/c1-hdmi-evidence-ledger.md#research-history) · [Documentation](docs/README.md)

**We have seen two local videos move together. HDMI 1 and HDMI 4 each
played separately. We have yet to see a physical HDMI picture on SUB0.** The
target is the laptop on HDMI 1 in the secondary pane with MAIN idle,
then the PS5 on HDMI 4 alongside it. HDMI 1 + HDMI 2 remains the
defining pair and needs its own test.

## One next step

**Return to HDMI 1.** Check [physical source selection at load](docs/device-tests/current-plan.md#physical-source-at-load)
in the saved material. Look for an app-facing managed player that accepts
a real HDMI port when creating its own secondary presentation. Stop if
the only paths lead to a decoder, fixed port 5 or a separate external
player. No TV connection, signal change or launch is needed.

The [browser comparison](docs/research/c1-hdmi-interface-map.md#can-a-browser-clip-leave-hdmi-4-active)
is closed. In one offline policy replay, starting a file left the HDMI
player outside the slot count. The file client stored a secondary setting.
Its first scaler request, simultaneous motion and independent shutdown
remain unknown. Skip the mixed prototype.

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

**No active TV trial is ready.** These are the last recorded installations
and observations. No fresh device inspection was made for this offline check.

| Route | Disposition and evidence needed to reopen |
|---|---|
| HDMI 4 + silent local clip | **Candidate.** [Native 0.1.13](docs/device-tests/c1-journal.md#hdmi-4-and-silent-clip-0113-lifecycle) already combines the paths. Idle lifecycle passed. [Preflight](docs/device-tests/c1-journal.md#hdmi-4-and-silent-clip-playback-preflight) found 0/4 UTP methods covered and submitted zero launches. Keep native playback parked. [Browser trial parked](docs/device-tests/current-plan.md#hdmi-4-and-a-silent-local-clip). |
| [HDMI 1 on SUB0](docs/device-tests/current-plan.md#hdmi-1-alone-on-sub0) | **Unsafe to test.** The direct lab needs independent evidence of removal and protection against early reassignment on failure or client loss. A managed HDMI path needs an app-permitted way to select SUB before the first scaler request and verified cleanup. |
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
