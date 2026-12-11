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

**Verified offline.** The [playback frontend](docs/research/c1-hdmi-interface-map.md#hdmi-4-startup-replay)
resolved HDMI 4. In a separate [C1 client and manager replay](docs/research/c1-hdmi-interface-map.md#can-the-c1-media-client-prime-the-hdmi-4-parent),
the idle client's `setSink` returned success but queued the command locally.
The child of the registered parent requested `MAIN_SCALER`. A load or
preload reply directed the queued command to the managed pipeline's ID.
Only the control that supplied the command to the server for the right
parent and delivered it early got `SUB_SCALER` × 3 first and formatted `SUB0`.

**Keep the TV trial parked.** A useful new lead must connect an
app-permitted selector to the same fresh HDMI 4 video child before it
prepares its first request. For preload, establish that the managed
pipeline can own that physical input. Keep HDMI 1 outside the HDMI 4
parent's group. [Trial gate](docs/device-tests/current-plan.md#hdmi-4-and-hdmi-1)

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
