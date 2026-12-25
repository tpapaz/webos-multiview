# webOS MultiView roadmap

[Current status and next task](STATUS.md) · [Documentation index](docs/README.md)

## Objective and position

Build a standalone, root-assisted homebrew app that can show **two or more
independently live sources at once** on the TV's hardware. The viewer opens
MultiView and selects sources there. MultiView opens the selected inputs and
manages their playback, panes and layout within the same app. Physical HDMI
and the built-in tuner are the first hardware targets. The current dual-HDMI
target is **HDMI 1 + HDMI 4**, after HDMI 1 alone on SUB0. HDMI 1 + HDMI 2
requires later, separate qualification. Movable, resizable split-screen, grid
and inset layouts follow once concurrent playback is proven. Other app
surfaces and network streams remain longer-term source types.

Reference device: LG OLED C1 (2021), firmware 03.53.45 / SDK 6.5.3.
The [research history](docs/research/c1-hdmi-evidence-ledger.md#research-history) records how the native and JS approaches developed and why each changed.

Compatibility target: broad coverage across LG webOS TV families. C1 firmware
addresses and register maps are research evidence, not application constants.
Use available webOS interfaces and runtime capability checks, with narrowly
qualified model/firmware adapters when needed. Hardware and interface differences
may prevent dual HDMI on some TVs; report verified support and unsupported or
unknown combinations explicitly rather than promising the C1 result everywhere.

**Active phase: Phase 2 HDMI acquisition and application-owned window research.**
Phase 0 is complete. Phase 1 has useful device evidence but remains partially
validated and its remaining gates are deferred. See [Status](STATUS.md)
for trial readiness and the evidence needed to resume each route.

## Phases and acceptance gates

| Phase | Scope | Acceptance gate / position |
|---|---|---|
| 0A–C | Pinned research, host checks, passive metadata and redacted report | Complete: C1 passive report and clean lifecycle. [Device record](docs/device-tests/c1-journal.md#phase-0) |
| 1 | Two independent local clips on movable video surfaces | Partially validated: explicit main/sub live playback and B geometry observed. Audio, wider geometry, final-build repeatability and full recovery remain open/deferred. [Journal](docs/device-tests/c1-journal.md#phase-1) |
| 2 — current | One live HDMI in MultiView, then two independently live sources in fixed panes inside the same app | First-picture gate achieved once on C1/HDMI 4. [Result](docs/device-tests/c1-journal.md#0112-physical-hdmi-4--moving-picture-and-sound). Pass a pair when both sources keep advancing together and closing either pane leaves the other live. Dual-port proof needs an independent receiver and presentation path. Move/resize, layouts, remote workflows and audio selection follow concurrency proof. |
| 3 | Source management for proven inputs; local/network sources where resources permit | Stable playback and predictable buffering, reconnection and resource contention. |
| 4 | Remote-first picker, PiP/split/grid layouts, focus, audio selection and presets | Complete workflows for each verified combination, including reset and uninstall. |
| 5 | Compatibility matrix and community beta | ABI and device tests for every claimed model/firmware/backend. |
| 6 | More sources, app surfaces and advanced layouts | Research until device evidence supports each combination. |

## Phase 2 route to two pictures

[Status](STATUS.md#one-next-step) owns the current task. The [device plan](docs/device-tests/current-plan.md)
owns experimental limits and stop conditions. No milestone authorizes TV work.

| Milestone | Evidence needed to advance |
|---|---|
| 1. Establish the controls | **Verified on C1.** [Two decoded clips](docs/device-tests/c1-journal.md#phase-1) advanced together. [Physical HDMI](docs/device-tests/c1-journal.md#browser-hdmi-pair--40-second-retry) worked one input at a time. Retain the successful builds and receipts. |
| 2. Show one physical input on SUB0 | **Current physical target.** Match a fresh app-owned SUB grant and display context to HDMI 1. Observe the laptop clock and a response to a live cue in the pane while MAIN stays free. Verify cleanup and restoration. [Safety gates](docs/device-tests/current-plan.md#hdmi-1-alone-on-sub0) |
| 3. Show two physical inputs together | [Packet activity verified on both inputs](docs/device-tests/c1-journal.md#paired-hdmi-packet-activity). Add HDMI 4 on MAIN after milestone 2. Target 1080p60 on both inputs in two resized panes. Verify overlapping receiver grants, distinct video paths, independent motion and continued playback when either pane closes. Reversing the placement requires its own single-input SUB0 proof. [Pair criteria](docs/device-tests/current-plan.md#hdmi-4-and-hdmi-1) |
| 4. Qualify HDMI 1 + HDMI 2 | Repeat the pair criteria with those exact ports. Record model, firmware, signal formats and limitations. [Parked design](docs/device-tests/archive/c1-dual-hdmi-design.md) |

**Optional control, parked.** [HDMI 4 + a local clip](docs/device-tests/current-plan.md#hdmi-4-and-a-silent-local-clip)
could establish whether the two player types can share the screen.
Milestone 2 requires a physical input on SUB0 and can proceed independently.

An alternative to the SUB0 route would need an independently verified
live feed from a second port while MAIN keeps the first picture.
[Capture and 2ndTV](docs/research/c1-hdmi-interface-map.md#can-hdmi-1-supply-live-frames-while-hdmi-4-keeps-main),
[Zoom In](docs/research/c1-hdmi-interface-map.md#can-zoom-in-show-hdmi-1-while-hdmi-4-keeps-main)
and [AVF](docs/research/c1-hdmi-interface-map.md#can-avf-select-hdmi-1-for-pip)
have supplied no such feed on this firmware.

## Phase 2 evidence rules

Distinguish input selection, receiver activation, frame access, presentation
placement/scaling, audio ownership and restoration. Exported symbols, successful
compilation, two local clips or a display/scaler capture tap do not prove two
live HDMI inputs. Keep verified, candidate, unknown, unsupported and unsafe-to-test
findings distinct. [Current trial stop/restoration rules](docs/device-tests/current-plan.md#restoration-and-stop-rules)

Record concurrency by source pair and setup. A failed pair limits that test
configuration. Report the tested limits before reconsidering source scope.
[Prior art and open questions](docs/research/prior-art.md#physical-input-research-gaps)

## Deferred and closed work

Screensaver work is closed for this scope; effective inhibition remains unknown.
Do not reopen idle/endurance or separate Glasshouse/Home work without owner
instruction. Phase 1 gaps remain release limitations, not prerequisites for
repeating old local-clip campaigns before read-only HDMI research.
[Scope decision](docs/decisions/0003-close-idle-work-resume-hdmi.md)

## Release validation

Tie claims to exact hardware, firmware, backend, logs and owner observations.
Target 30 minutes of stable playback and 20 clean start/exit cycles per supported
combination before release claims. Preserve original reports and control IPKs.
Capability summaries use the [schema](schemas/capability-v1.schema.json); native
experiment reports have their own versioned contracts.

Active probes require explicit owner scope, bounded work and reviewed recovery.
[Safety](docs/safety.md)

Keep this roadmap about phases and gates. Put dated outcomes in device records
and update Status when the next task changes.
