# Current status

LG OLED55C14LB · firmware 03.53.45 · updated 2026-12-12.
[Research history](docs/research/c1-hdmi-evidence-ledger.md#research-history) · [Roadmap](ROADMAP.md) · [Device procedure](docs/device-tests/current-plan.md)

**The app can show HDMI 4 and HDMI 1 individually.** The in-app pair trial
showed a handoff. HDMI 4 froze while HDMI 1 played and resumed when HDMI 1
closed. The only pair verified moving together in our app is two local clips.
[HDMI pair](docs/device-tests/c1-journal.md#browser-hdmi-pair--40-second-retry) · [Local control](docs/device-tests/c1-journal.md#phase-1)

**Verified on C1.** The external-input provider reported four HDMI inputs
and two video receivers for both HDMI 4 and HDMI 1. Replaying those counts
offline kept both receiver assignments in either order. The counts describe
the same inventory. Actual overlapping grants and two moving HDMI pictures
remain **unknown**. [Live capacity read](docs/device-tests/c1-journal.md#hdmi-receiver-capacity) ·
[Offline comparison and decoder correction](docs/research/c1-hdmi-interface-map.md#two-hdmi-receivers-in-the-c1-allocator)

**The missing step is delivery to HDMI 4's video child.** The
[managed pipeline](docs/research/c1-hdmi-interface-map.md#does-the-managed-pipeline-forward-setsink-to-the-hdmi-video-child)
kept the command for its own player. [Targeting the child ID](docs/research/c1-hdmi-interface-map.md#can-the-app-select-sub0-directly-on-the-video-child)
cached the command for that child's dependents. Window types, app classes
and video metadata all left MAIN first. Only the offline controls that
delivered the command directly to the initialized child produced
`SUB_SCALER` × 3 first. No app-permitted delivery was established.

**Keep the TV trial parked.** The [frontend resolved HDMI 4](docs/research/c1-hdmi-interface-map.md#hdmi-4-startup-replay)
in a separate guest. Reopen with evidence of a different app-permitted
caller that applies the secondary role to the physical HDMI 4 video
child before it prepares its first request. The [signal-mode check](docs/research/c1-hdmi-interface-map.md#when-does-hdmi-signal-mode-block-video-notifications)
found a separate restriction for 4K120 and VRR when the secondary scaler
is unavailable. A hard one-HDMI hardware limit remains unproven.
[Trial gate](docs/device-tests/current-plan.md#hdmi-4-and-hdmi-1)

## C1 trial readiness

**All pair trials are parked or deferred.** Each row names the missing
evidence that would justify reopening that route.

| Route | Result and reopening condition |
|---|---|
| HDMI 1 + HDMI 2 | Native pair design paused before a two-input launch. Verify HDMI 2 can acquire its own receiver and select the secondary scaler before its first scaler request. [Parked design](docs/device-tests/archive/c1-dual-hdmi-design.md) |
| HDMI 4 + HDMI 1 | The app played both inputs in turn. For HDMI 4 on SUB and HDMI 1 on MAIN, identify an app-accessible caller that sets the physical port-4 video child's secondary role before its first request. For the reverse placement, the port-1 open still needs proof of fresh ownership. [HDMI 4 selector](docs/research/c1-hdmi-interface-map.md#hdmi-4-control-and-selector) · [HDMI 1 ownership](docs/research/c1-hdmi-interface-map.md#does-the-port-1-open-reply-establish-a-fresh-session) |
| HDMI 4 + built-in tuner | The tuner replaced HDMI 4 in browser probe 0.1.5. Verify an app-owned secondary scaler at startup, or show that moving the first source to `SUB0` frees `MAIN` before the second starts. [Device result](docs/device-tests/c1-journal.md#hdmi-4-and-live-tuner-playback) · [Secondary allocation](docs/research/c1-hdmi-interface-map.md#tuner-secondary-allocation) |
| Two built-in TV channels | The paired offline checks preserved the first allocation and yielded no second decoder grant. Identify an app-owned path that attaches the second service's demux to the tuned front end and acquires its own decoder and output. [DVB attachment checks](docs/research/c1-hdmi-interface-map.md#dvb-attachment-candidates) |
| HDMI 4 + silent local clip | Native 0.1.13 passed its idle lifecycle check. The playback preflight found zero coverage for the four HDMI methods. This local-media control is deferred. [Device result](docs/device-tests/c1-journal.md#hdmi-4-and-silent-clip-playback-preflight) |

## Verified controls and artifacts

- With the PS5 picture confirmed visible on HDMI 4, 20 consecutive samples
  showed its video connector holding `MAIN_SCALER[0]`, its audio connector
  holding `MAIN_SOUND[0]`, and HDMI 4 connected to `MAIN`. `SUB0` was idle.
  [Visible PS5 receipt](docs/device-tests/c1-journal.md#current-scaler-holder-status)

- HDMI 4's **first** scaler request remains unknown. Its stock switch trace
  did not identify the requesting child. An independent watch matched the
  screensaver to an HTTPS decoder while HDMI 4 retained its receiver.
  [Switch receipt](docs/device-tests/c1-journal.md#stock-hdmi-4-switch-and-first-scaler-request) · [Decoder and holder receipts](docs/device-tests/c1-journal.md#current-scaler-holder-status)

- Native **0.1.12** is the retained single-input control. It showed moving
  physical HDMI 4 with sound and restored normal viewing on exit. The same
  app ID now has **0.1.13** installed, tested for idle lifecycle.
  [First picture](docs/device-tests/c1-journal.md#0112-physical-hdmi-4--moving-picture-and-sound) · [Installed native probe](docs/device-tests/c1-journal.md#hdmi-4-and-silent-clip-0113-lifecycle)
- Browser preview **0.1.0** also showed HDMI 4 with sound. The separately
  installed browser pair probe **0.1.5** was tested with the tuner.
  [Browser builds and results](docs/build.md#browser-hdmi-preview)
- The stock HDMI 1 receiver capture ended with an unknown receiver index.
  [Receiver receipt](docs/device-tests/c1-journal.md#stock-hdmi-1-receiver-grant-window)
