# Current status

LG OLED55C14LB · firmware 03.53.45 · updated 2026-12-17.
[Research history](docs/research/c1-hdmi-evidence-ledger.md#research-history) · [Roadmap](ROADMAP.md) · [Device procedure](docs/device-tests/current-plan.md)

**The app can show HDMI 4 and HDMI 1 individually.** The in-app pair trial
showed a handoff. HDMI 4 froze while HDMI 1 played and resumed when HDMI 1
closed. The only pair verified moving together in our app is two local clips.
[HDMI pair](docs/device-tests/c1-journal.md#browser-hdmi-pair--40-second-retry) · [Local control](docs/device-tests/c1-journal.md#phase-1)

**Current target is HDMI 1 alone on SUB0 with MAIN free.** A separate
[native prototype](native/phase2-hdmi-sub0/session.cpp) now builds for ARM.
In the [saved display service](docs/research/c1-hdmi-interface-map.md#hdmi-1-on-sub0-with-main-free),
its two updates established a 960 × 540 rectangle and requested unmute
without connecting MAIN. The app supplies a selector and fixed 1080p60
metadata. It does not open a receiver. Whether a powered laptop can feed
that path without an HDMI switch is the main unknown.

**Next is a [read-only TV compatibility check](docs/device-tests/current-plan.md#hdmi-1-alone-on-sub0).**
Only the status reader (`.hdmisub` 0.1.0) is ABI-checked and packaged.
The picture binary needs the C resource client, normal app access and
confirmed recovery. Neither binary has run on the TV. Keep active trials
paused and preserve the installed prototypes.

**A separate HDMI 1 inset remains a candidate for the pair.**
In the [linked C1 replay](docs/research/c1-hdmi-interface-map.md#can-hdmi-4-get-a-central-receiver-while-hdmi-1-keeps-its-own),
the central manager granted HDMI 4 VHDMIRX[1] while HDMI 1 held
VHDMIRX[0] and MAIN. Both receiver grants survived the MAIN handoff.
Only HDMI 1's video child had to release its scaler. A separate
[app-wide foreground event](docs/research/c1-hdmi-interface-map.md#does-hdmi-4-startup-restart-or-unload-hdmi-1)
could still make that child retry MAIN.

The [registration comparison](docs/research/c1-hdmi-interface-map.md#can-the-wrapper-register-like-the-working-secondary-player)
found that the saved C1 server accepted a separate AV proxy child under
a Starfish parent created before Load. With HDMI 4 already holding MAIN,
the child obtained all three SUB units and formatted a supplied HDMI 1
source for SUB0. Resource cleanup left both receivers and MAIN intact.
An unregistered parent name also yielded a grant despite a rejected owner.
The installed app's runtime access and live HDMI 1 frames remain unverified.

The [linked display replay](docs/research/c1-hdmi-interface-map.md#can-the-wrapper-add-and-remove-hdmi-1-while-hdmi-4-keeps-main)
accepted HDMI 1 on SUB0 and removed the inset without changing HDMI 4's
MAIN records. When disconnect was lost or the driver rejected it, the
lower video layer stayed connected even though unregister and finalize
reported success. The replay supplied the source and modeled hardware.

**Fresh HDMI 1 timing reached SUB0 through HDMI 4 takeover offline.**
With two simulated locked inputs, the [saved receiver loop](docs/research/c1-hdmi-interface-map.md#does-hdmi-1-produce-fresh-timing-for-sub0)
published HDMI 1 format changes for SUB0 alone. HDMI 4 kept its MAIN
size once stable. Neither receiver muted during the handoff. Removing
HDMI 1 lock and clock stopped sampling and returned 0 × 0 for SUB0.
Deliberately muting HDMI 1 still produced the same format commands.
Physical lock, visible presentation and simultaneous motion remain unknown.

**MAIN release left SUB0's mute, blank and freeze state unchanged offline.**
The [Starfish display replay](docs/research/c1-hdmi-interface-map.md#does-releasing-main-suppress-sub0)
requested mute for the old MAIN context alone. The separate inset started
muted. Its scaler requested unmute only after we supplied both video
dimensions and a display-window update. The AV mute manager and actual
pixel output remain unverified.

**Cleanup remains unsafe to test.** A [direct first disconnect](docs/research/c1-hdmi-interface-map.md#who-owns-the-first-inset-disconnect)
returned the handler's result with SUB held offline. Wrapper shutdown
sent its own disconnect and could remove a replacement using the same
context. A persistent reset failure left the lower layer connected.
Missing replies hid both success and failure. MAIN records stayed intact.

The [other C1 project](docs/research/prior-art.md#c1-hdmi-and-twitch-follow-up-2026-12-15)
reports HDMI plus a Twitch stream and disallows two HDMI selections.

**Changing the HDMI child's role remains blocked.** The
[running HDMI 1 review](docs/research/c1-hdmi-interface-map.md#move-hdmi-1-to-sub0-before-opening-hdmi-4)
found no app-permitted way to move its video child to `SUB0` and free
`MAIN` for HDMI 4. Starting HDMI 4 directly on SUB also lacks a caller.
The [independent capture review](docs/research/c1-hdmi-interface-map.md#can-hdmi-1-supply-live-frames-while-hdmi-4-keeps-main)
found no way to obtain HDMI 1 frames using capture or 2ndTV while HDMI 4
keeps MAIN. The [Zoom In replay](docs/research/c1-hdmi-interface-map.md#can-zoom-in-show-hdmi-1-while-hdmi-4-keeps-main)
kept two receiver rows, but Live Zoom uses the mirror branch in the
reviewed selector. These findings do not establish a hardware limit.

**AVF is parked.** The [C1 lookup](docs/device-tests/c1-journal.md#avf-provider-lookup)
found no AVF registration or declaration in 212 service files. The
[offline check](docs/research/c1-hdmi-interface-map.md#can-avf-select-hdmi-1-for-pip)
found `setInputSrcPIP` in the private compatibility list and no handler
to replay. No new playback trial is ready.

| Question | Strongest evidence on this C1 |
|---|---|
| Can the TV receive both? | **Unknown in hardware.** The [provider reported](docs/device-tests/c1-journal.md#hdmi-receiver-capacity) four ports and two shared video receivers. [TVRM and the central queue](docs/research/c1-hdmi-interface-map.md#can-hdmi-4-get-a-central-receiver-while-hdmi-1-keeps-its-own) kept both assignments offline. Simultaneous live signals and motion remain unverified. |
| Can an HDMI child request SUB first? | **Verified offline.** The [initialized video child](docs/research/c1-hdmi-interface-map.md#hdmi-4-startup-replay) requested `SUB_SCALER` × 3 with an early secondary command. Physical port 4 was resolved separately. |
| Can our app deliver that command? | **No working route found.** [Managed preload](docs/research/c1-hdmi-interface-map.md#does-the-managed-pipeline-forward-setsink-to-the-hdmi-video-child), [child ID, window options and metadata](docs/research/c1-hdmi-interface-map.md#can-the-app-select-sub0-directly-on-the-video-child) failed. The [display services](docs/research/c1-hdmi-interface-map.md#can-the-registered-display-services-select-sub0-before-acquisition) supplied no early selector. |
| Would changing the source format solve it? | **Insufficient.** [4K120 and VRR](docs/research/c1-hdmi-interface-map.md#when-does-hdmi-signal-mode-block-video-notifications) can need the secondary scaler. Fixed 4K60 with VRR and FreeSync off passed that check without selecting a role. |

**What would change the decision?** Show how the app can send the
secondary command to its own HDMI video child
or obtain live frames from a specific second port independently of MAIN.
For a running move, also verify independently that MAIN was released.
The [tested commands](docs/research/c1-hdmi-interface-map.md#move-hdmi-1-to-sub0-before-opening-hdmi-4)
never reached the child. Another default switch, holder watch or
display-provider lookup would leave that question unchanged.

## C1 trial readiness

**All pair trials are parked or deferred.** Each row names the missing
evidence that would justify reopening that route.

| Route | Result and reopening condition |
|---|---|
| HDMI 1 + HDMI 2 | Native pair design paused before a two-input launch. Verify HDMI 2 can acquire its own receiver and select the secondary scaler before its first scaler request. [Parked design](docs/device-tests/archive/c1-dual-hdmi-design.md) |
| HDMI 4 + HDMI 1 | TV trials paused. A [separate inset](docs/device-tests/current-plan.md#hdmi-4-and-hdmi-1) needs source continuity through arbitration and app-owned cleanup. For [HDMI 4 on SUB first](docs/device-tests/current-plan.md#hdmi-4-on-the-secondary-scaler), apply the secondary role before preparation. For [moving HDMI 1](docs/device-tests/current-plan.md#hdmi-1-move-after-startup), establish fresh ownership, targeted child delivery and MAIN release. |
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
