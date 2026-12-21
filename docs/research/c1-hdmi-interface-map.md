# C1 HDMI and tuner evidence map

LG OLED C1, firmware 03.53.45. [Current status](../../STATUS.md) · [Device journal](../device-tests/c1-journal.md)

- [Receiver allocation and passive decoding](#independent-second-path-research)
- [Zoom In and independent PiP](#can-zoom-in-show-hdmi-1-while-hdmi-4-keeps-main) · [AVF provider and method check](#can-avf-select-hdmi-1-for-pip)
- [HDMI display connections and MAIN replacement](#can-a-second-display-connection-keep-hdmi-1-on-sub0)
- [HDMI 1 feed through MAIN release](#can-hdmi-1-keep-feeding-sub0-when-hdmi-4-takes-main)
- [Queue arbitration and HDMI 1 retry](#does-the-queue-close-hdmi-1-or-give-it-main-back)
- [Backend close and early reconnect](#does-main-disconnect-stop-the-hdmi-1-feed-or-reconnect-early)
- [First disconnect and wrapper shutdown](#who-owns-the-first-inset-disconnect) · [HDMI timing through MAIN takeover](#does-sub0-still-query-hdmi-1-after-main-takeover)
- [Fresh receiver samples and video mute](#does-hdmi-1-produce-fresh-timing-for-sub0)
- [Display mute, blank and freeze through takeover](#does-releasing-main-suppress-sub0)
- [Direct ownership through inset teardown](#direct-ownership-through-inset-teardown)
- [Video child ownership on parent loss](#video-child-ownership-on-parent-loss)
- [Which HDMI pipeline does the service monitor close?](#which-hdmi-pipeline-does-the-service-monitor-close)
- [Does GIBB stop the sink it loaded?](#does-gibb-stop-the-sink-it-loaded)
- [SUB0 source and reset at the processor mailbox](#sub0-source-and-reset-at-the-processor-mailbox)
- [Passive HDMI 1 timing on Home](#passive-hdmi-1-timing-on-home)
- [O20 inset processing](#o20-inset-processing)
- [What clears SUB0 mute with MAIN idle?](#what-clears-sub0-mute-with-main-idle)
- [SUB0 buffer use and close](#sub0-buffer-use-and-close)
- [HDMI 2 first-scaler assignment](#can-hdmi-2-select-sub0-during-setup)
- [HDMI 1 ownership and placement](#hdmi-1-ownership-and-secondary-placement)
- [Moving a running HDMI 1 session](#move-hdmi-1-to-sub0-before-opening-hdmi-4)
- [HDMI 4 startup replay](#hdmi-4-startup-replay)
- [Browser HDMI 4 and a local clip](#can-a-browser-clip-leave-hdmi-4-active)
- [Registered parent and cached secondary command](#registered-parent-and-cached-secondary-command)
- [C1 media client and pipeline manager](#can-the-c1-media-client-prime-the-hdmi-4-parent)
- [Managed preload and the HDMI video child](#can-a-managed-preload-own-the-hdmi-4-video-child)
- [Actual pipeline setter and child delivery](#does-the-managed-pipeline-forward-setsink-to-the-hdmi-video-child)
- [Direct video child selection](#can-the-app-select-sub0-directly-on-the-video-child)
- [Registered display services and the first scaler request](#can-the-registered-display-services-select-sub0-before-acquisition)
- [HDMI signal mode and scaler availability](#when-does-hdmi-signal-mode-block-video-notifications)
- [HDMI 4 and built-in tuner routing](#built-in-tuner-preview)
- [Two built-in DVB channels](#two-built-in-dvb-channels) and [tested attachment candidates](#dvb-attachment-candidates)

## Verified result and limits

Version 0.1.12 showed continuously moving HDMI 4 with audible sound during
one eight-second trial. The 960 × 540 picture appeared in the center of the
app's window. Open, select, stop and close returned acknowledgments. The
app terminated independently and the owner observed normal picture, sound
and remote control again without recovery. Hardware resource release and
independent audio ownership remain **unknown**.
[Observed trial](../device-tests/c1-journal.md#0112-physical-hdmi-4--moving-picture-and-sound)

The earlier local-media trial showed that the main and secondary views can
display independent local clips. [Local-media findings](c1-smp-ndl-resource-path.md)

## Independent second-path research

The saved C1 configuration lists the `MAIN` and `SUB0` presentation routes.
The offline review distinguishes physical input selection, receiver
allocation and presentation placement. Window creation, a successful
selector response and a cached association do not establish that two
receivers independently own their inputs.

**Unknown.** The evidence has yet to show HDMI 2 getting its own secondary
route before its first scaler request. It also has yet to show two physical
sources moving together or one session releasing its resources while the
other keeps playing.
[Dual-input design under review](../device-tests/archive/c1-dual-hdmi-design.md#review-only-dual-source-experiment)

### What does LG's public O20 archive show?

**Verified offline, 2026-11-28.** LG lists `webOS 6.0 ON 1.0` release
`510316` for both OLED55C14LB and OLED65C17LB. The latter had led to the
archive through a public research report. The downloaded part 2 contains
`soc/o20n_mt7921.tgz`. The declarations below are in
`o20n_mt7921/linux-rockhopper_build_o20/kernel-source/drivers/lg_kdriver/`.
[LG model archive](https://opensource.lge.com/product/list?keyword=OLED55C14LB&schType=1) · [Public archive lead](https://github.com/RodriguezCF/LG-C1-kernel/blob/7057f2e8a0683e931c488826aeb23e3bdcb2151e/README.md#L517-L554)

| Archive file | What it shows |
|---|---|
| `chip/o20/hdmi20/hdmi21_cfg_o20.h:79–166,180–189` | Separate O20B0 receiver register blocks and per-port interrupts. Chip-level port indices require a separate mapping to retail jacks. |
| `core/hdmi20/v4l2_hdmi20/v4l2_hdmi20.h:54–93` | The timing record takes a port argument. Per-port timing can describe a signal while ownership and pixel delivery remain unknown. |

The reviewed core and O20 receiver paths supply headers but omit the HDMI
routing implementation. The archive does not show whether HDMI 1 and HDMI 2
can simultaneously feed independent display paths. The relationship between
the archive build and the installed 03.53.45 firmware was not established.
Both archives are in ignored `build/oss-c1-public-20261128/`. The outer SHA-256
is `beb8d0534c1c5967faf64388f5f5bf13bca66245beadc962e3ab392bec3d3615`.

### What can a passive trace attribute to an HDMI port?

**C1 03.53.45, offline replay.** The saved service records can identify which port connected to a display output. They do not establish which port held or lost a video receiver during the browser pair handoff. The actual [HDMI 4 → HDMI 1 → HDMI 4 trial](../device-tests/c1-journal.md#browser-hdmi-pair--40-second-retry) recorded page events. The service records below come from separate runs. Sequence numbers refer only to the named run.

| Saved run | Port and display evidence | Receiver evidence |
|---|---|---|
| Browser HDMI 1 | Backend switch 15 and accepted HDMI output connection 96 use the same backend ID on `MAIN`. Child registration 59, owner proposal 63 and scaler request 80 identify the video child even though the owner proposal was rejected. | Receiver registration 17 returned the ID used for `HDMI_INPUT` and `VHDMIRX` at 21 and completion calls 27 and 32. The receiver ID appears in no recorded pipeline, owner, output context or media-ID field. |
| Remote-selected HDMI 1 | Backend switch 59 and accepted output connection 146 match on `MAIN`. Child registration 106, owner proposal 111 and scaler request 134 give the same kind of video-child evidence. | Receiver registration 63 returned the ID used at 73 and completion calls 80 and 83. Again the receiver has no recorded identity link to the port. |
| Stock HDMI 2 | Backend switch 333 matches output connection 395 on `MAIN`. Output connection 653 belongs to a different context. | The combined Luna record contains no `VHDMIRX` request. The earlier scaler request alone cannot identify the HDMI 2 receiver. |

The saved HDMI 1 projectors retain resource names and a call's acknowledgment. They omit the completion payload's `state` and the returned resource indices. Counting two completion envelopes does not establish two allocations. The separate rotated HDMI 2 log projection retains explicit success for four acquisition responses, but none contains `VHDMIRX`. None of these records observes a port-specific receiver release during the pair handoff. A missing release cannot demonstrate continued possession. [HDMI 1 receipts](../device-tests/c1-journal.md#hdmi-1-selected-with-the-lg-remote) · [HDMI 2 capture](../device-tests/c1-journal.md#stock-hdmi-2-switch--read-only-log-capture)

The [allocator trace](#how-does-the-hdmi-session-reach-the-receiver-allocator) identifies two possible observations for a future capture: a TVRM reply keyed to the backend session, and conditional diagnostics linking an internal request slot to the central media connection. Neither was retained during the handoff.

**Reproduce offline.** Compare `events` within each `monitor-result.json` under `build/phase-2/`: `c1-hdmi1-app-owner-20261118-001` (`b457165d98af`), `c1-stock-hdmi1-monitor-20261121-001` (`383f6dde54ac`) and `c1-hdmi2-luna-join-20261118-001` (`b18967d046e7`). Match a successful backend switch's `pipeline` to the output's `context`. Separately compare the receiver registration's returned `child` to each receiver request and completion's `child`. The log cross-check uses `c1-stock-hdmi2-focused-log-20261118-001/rotation-projection.json` (`a9ad1107a8a1`), response lines 164, 782, 3690 and 3826. All digests here are SHA-256 prefixes.

### How does the HDMI session reach the receiver allocator?

**Verified in the saved C1 03.53.45 firmware for a fresh physical HDMI session.** The HDMI backend pipeline ID that accompanies the physical port switch also travels in the TV resource manager's `requestResource` call. Its matched reply therefore provides a candidate passive observation of what the allocator returned for that input. This route can identify the session even if the HDMI video child's owner proposal fails. The pair capture omitted TVRM, so its receiver handoff remains **unknown**.

| Link | Evidence in the saved binaries |
|---|---|
| Physical port → backend pipeline → TVRM request | The [fresh backend trace](#can-the-playback-frontend-route-physical-hdmi-1-and-preserve-the-owner) follows the service key into the HDMI watcher and GIBB pipeline. In `libgibb-pipeline.so.1.0.0` (`98c22261bab5`), the physical-input load reads the pipeline string at offset 96 and passes it to the resource connector (`0x2519a–0x2523e`). The connector passes its string data to `tvrmclient_request_resource` at `0x295be–0x295c2`. In `libtvrm_client.so.1.0.0` (`db04ad77bd0b`), the client serializes that value as `pipelineId` and dispatches the request (`0x5dfa–0x5e42`, `0x5eb4–0x5eb6`). |
| TVRM request → allocated resource list | In `tvrm.elf` (`82b6ef471b79`), `TVRMClass::request_resource` decodes the pipeline ID, input and purpose at `0x64f64–0x64f86` and passes the ID into `API_RM_RequestResource` at `0x64f96–0x64faa`. It serializes the returned list and reports `resources`, `tvcoResult`, `conflictResult` and `returnValue` (`0x64fc4–0x6509c`). The list serializer writes its own `pipelineId` at `0x5f0e8–0x5f140`. The client parses the resource records, including type and resource port, at `0x9c86–0x9e60`. The resource port belongs to the allocator. Use the original backend switch to identify the physical jack. |
| Pipeline → internal request slot → central connection ID | The allocator looks up the pipeline text at record offset `0x803` (`0x467fc–0x46814`). It first checks occupied slots using a comparison of at most 31 bytes, otherwise it searches for a free slot among eight (`0x495a6–0x495ac`, `0x4af98–0x4afce`, `0x4b85c–0x4b86c`, `0x4a690–0x4a6aa`). One conditional diagnostic logs the slot, pipeline text and enabled flag (`0x45f08–0x45f68`, stride and loop bound at `0x45f8c–0x45f94`). The registration diagnostic at `0x39940–0x39974` can then tie a slot to a media connection ID during the same lifetime. Successful emission of these two diagnostics together remains unobserved. |
| Copy, move and release | An existing client allows connect to return early (`0x3985c–0x39876`). Copy can leave two slots referencing one handle (`0x3ab68–0x3ab86`), move transfers it and clears the source (`0x3ac3e–0x3ac74`), and disconnect checks for other references before unregistering (`0x39b34–0x39b4c`, `0x39bb4`, `0x39d40–0x39d9a`). The ordinary TVRM `releaseResource` handler separately parses the session ID, input and purpose before calling the release API (`0x64b96–0x64bc0`). Its reply gives an operation result. It leaves physical release and the other input's continued motion unverified. |

**What to retain in a passive trace.** Match each backend port switch to the TVRM request by full pipeline ID within one capture. Pair its reply by endpoints and call token. Check success, `conflictResult`, `resources.pipelineId` and `resources.data[]` for reply type **15** (`VHDMIRX`) and its returned `port`. The client initializes the wire keys `data`, `type` and `port` at `0x31fa–0x320c`, `0x323a–0x324c` and `0x325a–0x326c`. Keep request slots, central connection IDs, allocator resource ports and HDMI jack numbers distinct. Two initial allocations alone cannot establish that HDMI 4 still held its receiver when HDMI 1 played.

### Two HDMI receivers in the C1 allocator

**Verified offline, 2026-12-12.** The local TVRM allocation step can keep
two physical HDMI video requests in distinct slots under the conditions
below. We ran the saved C1 03.53.45 allocator in the [isolated ARM guest](#isolated-host-run).
Each case started with an empty table. Paired cases committed the first
request in the guest, copied its state into simulation, submitted a second
pipeline and window under the same synthetic app ID, then compared both
tables. Leaving simulation preserved the original guest state in every case.

| Request order | Provider replies for HDMI inputs / video receivers | Result in the guest |
|---|---|---|
| 1, 2 or 4 individually | 4 / 2 configured for the fixture | Each got its own jack index and receiver 0. These runs did not query capacity. |
| 4 → 1, 1 → 4, 1 → 2, 2 → 1 | 4 / 2 | Each first row stayed unchanged. The second row got receiver 1 with conflict code 0. |
| 4 → 1 | 2 / 2 | Both rows remained, again with receiver masks 1 and 2. |
| 4 → 1 | 4 / 1 | The second request returned success with conflict code `-1005`. Only HDMI 1 remained, using receiver 0. |
| 4 → 1 | 1 / 2 | The second request failed with conflict code `-999` at the input check. Only HDMI 4 remained. |

**Inputs and limits.** The physical-input watcher builds separate video
and audio entries in `libextinput-service.so.1.0.0` (`7e497c76c377`,
`0x85bb2–0x85bfe`). We used only video, purpose 32. The ordinary port
mapping selects sources 8, 9 and 11 for jacks 1, 2 and 4
(`0x83746–0x837aa`, `0x82a14–0x82a1c`). GIBB converts these to
`0x006`, `0x106` and `0x306` (`0x28730–0x28894`, `0x2892c–0x28936`).
The provider handles `HDMI_INPUT` through the input map
(`0x92ff8–0x93000`, `0x930b4–0x930d2`, `0x49738–0x49784`) and
`VHDMIRX` through `vhdmirx` (`0x9312e–0x93156`). The guest supplied
the [saved count of two receivers](../device-tests/archive/c1-hdmi-collection-2026-11-15-to-17.md#vhdmirx-configuration--passive-qualified-key-reads)
and a zero fixed mask (provider index 255 at `0x92bfe`, GIBB conversion
at `0x28d48–0x28d56`). The original comparison varied input capacity
between 4, 2 and 1. TVRM compares usage and request
against capacity at `0x4dc62–0x4dc86`. Central media arbitration, the HDMI
driver, audio, scaler ownership and visible motion were outside this guest.

**Decoder correction.** TVRM uses internal kinds 37 and 19 for
`HDMI_INPUT` and `VHDMIRX`. Its conversion at `0x49a0c` yields 31 and
15. We observed the serializer pass `type`, `name` and `port` for both
rows at `0x5f206–0x5f24e` in `tvrm.elf` (`82b6ef471b79`). The request
handler calls that serializer at `0x64fc8` and writes `conflictResult`
separately at `0x64fd0–0x64ffc`. The [decoder](../../scripts/hdmi-receiver-decoder.cjs)
previously tested for 19 on the wire. The [reconnect receipt](../device-tests/c1-journal.md#hdmi-1-reconnect-under-observation)
kept the old verdict without the list. It cannot establish whether the
reply contained a receiver.

Private runner and receipt in `build/phase-2/c1-hdmi-pair-simulation-20261212-001/`
are `pair.py` (`c184b528a7d7`) and `comparison.json` (`05645691948b`).
The run used `python -B build/phase-2/c1-hdmi-pair-simulation-20261212-001/pair.py`.
To reproduce, copy the runner alone to a fresh sibling directory and run
that copy. It creates the receipt exclusively. The [host tests](../../tests/host/hdmi-receiver-decoder.test.cjs)
cover the serialized fields without requiring firmware. A separate replay
wrapped the ten cases in synthetic Luna exchanges. The decoder matched
all 16 assignments against the corresponding guest table masks, preserved
the takeover conflict and reported no grant for the rejected request.

#### Replay with measured HDMI capacity

**C1 03.53.45, 2026-12-12.** GIBB builds its process-specific TVRM client
name at `0x28d88–0x28e82` and registers the physical count callback at
`0x28e96`. The client library (`db04ad77bd0b`) handles
`getData` with `queryType:getPhysicalResourceNum` at `0x7394–0x73d8`.
It forwards `queryData.inputType` and `hwResourceType` at
`0x4048–0x40bc`. The query uses hardware kinds 19 and 37. GIBB converts
these to 15 and 31 through `0x2b9b0` and the table at `0x302bc`.
The [provider read](../device-tests/c1-journal.md#hdmi-receiver-capacity)
used input codes `0x306` and `0x006`. HDMI 2 was outside this read.

The measured counts of four inputs and two receivers replace the assumed
values for the HDMI 4 + 1 fixture. In both orders, the first simulated
pipeline retained receiver 0 and the second acquired receiver 1 with
conflict code 0. The guest used synthetic video sessions and a zero
fixed mask. No central arbitration, scalers or physical sources ran.
Under `build/phase-2/c1-hdmi-capacity-20261212-001/`, `replay.py` checks
the receipt and invokes the original guest. The output `replay.json`
has SHA-256 `c89479e52e961e7c3dfb4f6bb3b361ba8db9e77b56daeafdf1b6e334ed99e22e`.

### Can HDMI 1 supply live frames while HDMI 4 keeps MAIN?

**Paused after offline checks, 2026-12-15.** On OLED55C14LB firmware
03.53.45 we looked for an independent feed from HDMI 1 that MultiView
could draw over the PS5 picture. This would avoid assigning a second
HDMI child to a display scaler. A [copy of the displayed picture](prior-art.md#hdmi-routing-and-capture-boundaries)
would only show the PS5 again.

**Why test this.** The saved TV resource manager names
`SHARE_FOR_VHDMIRX_CAPTURE`, `SHARE_FOR_1EXT_CAPTURE` and
`SHARE_FOR_1EXT_TRANSMIT_2NDTV`. We tested whether those purposes can
start a physical input independently of ordinary viewing. The saved
`tvrm.elf` (`82b6ef471b79`) labels video capture and VTG as values 1
and 2 in bits 24–31, and 2ndTV as value 2 in the next byte
(`0x4876c–0x487be`, `0x487ea–0x48858`, purpose strings and enum text).

**Verified in the isolated allocator.** Each of 12 cases started with
HDMI 4 video on receiver 0. We simulated a second pipeline using the
[measured counts](#replay-with-measured-hdmi-capacity), video only and
a zero fixed mask. We compared the new results to the saved ordinary
4 → 1 receipt. No new ordinary pair trial was needed.

| Second request | Cases | Result during simulation |
|---|---:|---|
| Video capture, VTG or 2ndTV alone on HDMI 1 or 4 | 6 | Each returned `-1` before a provider query, with no resources. Only the original row remained. |
| Each purpose plus ordinary video on HDMI 1 | 3 | Same response, serialized list, conflict code and allocation rows as ordinary video. The second row had `HDMI_INPUT` port 0 and `VHDMIRX` index 1. No extra resource appeared. |
| Same combinations targeting HDMI 4 again | 3 | Conflict `-999`. Only the second row remained in simulation. No independent pair. |

All cases restored the original allocation on leaving simulation.
The guest observed both input purpose words at `DIL_TVRM_ReadResourceConfig`
(`0x561d8`). The HDMI branch checks the low 16 bits (`0x56214`,
`0x566ba–0x5670a`). Zero here returned no configuration at `0x56516`.
Adding video selected the existing 32 branch at `0x566de–0x566e2` and
`0x56a9a`. The caller checked the result at `0x4b5c4`. Other stages could
still interpret the purpose. This guest tests neither an app's permission
to submit the combination nor actual delivery of frames.

**Checked separately for a frame source.**

- In [LG's public archive](#what-does-lgs-public-o20-archive-show),
  `core/de/vsc/hal_vsc_hwrap.h:144–153,190–198,318–322,538` names a
  capture mode and a frame call with scaler or display output as the
  location. In the [saved C1 kernel](../device-tests/archive/c1-hdmi-collection-2026-11-15-to-17.md#hdmi20-owner-and-inert-kernel--bounded-read-only-evidence),
  `hal_vsc_hwrap_capturevideoframe` at file offsets `0x6621e0–0x6621e4`
  only returns zero. It writes no picture.
- The kernel's separate VT path has real buffer operations. The reviewed
  plane setter (`0x670228`) calls VTV and VTG setup at `0x6702bc` and
  `0x670400`. We found no physical HDMI jack selection in those calls.
  The saved `videooutput.elf` (`e3f86a398e68`) calls
  `acquireVtcaptureResource` from `setVideoData` after a 4K HFR PC mode
  check (`0x4dd82–0x4dd8e`). This reserves a resource for an existing
  client and supplies no independent port selector there.

**Decision.** Skip these purpose combinations and output-only taps.
Reopen with evidence of a port-specific live frame producer usable by
the app without taking MAIN. Physical concurrency remains unknown.
No live input, frame capture, hardware arbitration or TV connection ran.

**Reproduction.** Run `python -B build/phase-2/c1-hdmi-capture-purpose-20261215-001/capture.py`
from the repo root. Private script SHA-256 prefix `952e948a6861`,
matching rerun receipt `capture.json` prefix `68079ca86c89`. Uses the
[original allocator fixture](#two-hdmi-receivers-in-the-c1-allocator).
Kernel offsets use `hdmi-hdmi20-owner-trace-20261117-001/raw/kernel.Image`
(`10adace3603b`) and `kernel-symbols-offsets.json` (`5c457fdffebe`).

### Can Zoom In show HDMI 1 while HDMI 4 keeps MAIN?

**No working Zoom In route found. OLED55C14LB, 03.53.45, offline
2026-12-15.** The allocator can retain two receiver rows. The display
mode selector puts Live Zoom on the mirror branch and ordinary PiP on
the non-mirror branch. These are separate checks. Neither guest played
video or observed a MAIN or SUB grant.

**Receiver check.** In `tvrm.elf` (`82b6ef471b79`) the watch formatter
tests bit 8 at `0x48520–0x48526` and emits `ZoomIn` at
`0x48614–0x48620`. HDMI purpose 256 has its own configuration at
`0x566f6–0x566fa` → `0x56b5a`. We supplied it to the
[isolated allocator](#two-hdmi-receivers-in-the-c1-allocator) with the
[measured counts](#replay-with-measured-hdmi-capacity) and a zero fixed
mask. The ordinary pair receipt was the comparison. The
[capture experiments](#can-hdmi-1-supply-live-frames-while-hdmi-4-keeps-main)
were not rerun.

| First request | Second request | Guest result |
|---|---|---|
| HDMI 4 video (32) | HDMI 1 Zoom In (256) | HDMI 4 retained receiver 0. HDMI 1 got receiver 1 with conflict 0 and the same two resources as ordinary video. |
| HDMI 4 normal (1), including audio | HDMI 1 Zoom In | Same split. All first-row entries remained unchanged. This first request is a synthetic control. |
| Empty table | HDMI 1 Zoom In | Receiver 0 without a prior watch. |
| HDMI 4 video | HDMI 4 Zoom In, separate pipeline | Conflict `-1005`. Only the second row remained. |
| HDMI 4 video, capacity reduced to one receiver | HDMI 1 Zoom In | Conflict `-1005`. Only the second row remained. |
| HDMI 4 video | HDMI 1 combined video and Zoom In (288) | No matching configuration. Returned `-1` and kept only the original row. |

Leaving simulation restored the starting rows in all six cases. The
ordinary C1 HDMI watcher constructs video 32 and audio 64 in
`libextinput-service.so.1.0.0` (`7e497c76c377`, `0x85bbc–0x85bfe`).
Supplying 256 in the guest does not establish an app call for it.

**Display check.** In the [saved C1 kernel](../device-tests/archive/c1-hdmi-collection-2026-11-15-to-17.md#hdmi20-owner-and-inert-kernel--bounded-read-only-evidence)
(`kernel.Image` SHA-256 prefix `10adace3603b`),
`hal_vsc_hwrap_setsubwinmodeex` saves the mode, connection and memory
arguments at file offsets `0x662f78–0x662f88`. Mode 1 branches at
`0x662fd0–0x662fd4`. We ran only its arithmetic in an isolated ARM64
guest from `0x663088` to just before `0x6630c4`. Static inspection
shows the result passed to `vp_kwrap_setsubwinmode` at `0x662fec–0x662ff0`.
No device operations ran.

| Connection | Memory | Selected mode number and inferred name |
|---|---|---|
| Mirror (1) | Single (1) | 6 · Magnifier Zoom |
| Mirror (1) | Multi (2) | 5 · Live Zoom |
| Non-mirror (2) | Single (1) | 0 · None |
| Non-mirror (2) | Multi (2) | 1 · PiP |

The numbers are verified. Names come from the [LG O20 archive](#what-does-lgs-public-o20-archive-show),
`core/de/vsc/hal_vsc_hwrap.h:409–437,546` and
`include/de_kapi.h:2439–2455`. Exact build equivalence remains unknown.
The saved C1 VAL SUB connection constructs `(1,2,2)` at
`0x1e9f6–0x1ea12` (`val-starfish.elf`, `344afde92a52`), consistent
with ordinary PiP. We did not establish an end-to-end caller from VAL
to that kernel branch. Neither selection identifies a physical jack.

**Caller checks.** Two saved legacy backend images
contain `interface_videosinkmanager_connectForLiveZoom` and
`DASS_ConnectForLiveZoom`. Both just return zero in each saved image
(`7d6ed117b10a`, `0x4d9410` and `0x4db840`, and `aca6401ce435`,
`0x68f2a0` and `0x6916d0`). The DVB path manager looks up an existing
Zoom In unit and copies its ID at `0x57be48–0x57be54`.
The aspect-ratio zoom calls in `videooutput.elf` (`e3f86a398e68`,
`0x2b76c–0x2b776`) adjust the input rectangle.

The [AVF check](#can-avf-select-hdmi-1-for-pip) follows the separate
question of whether the app can pick an independent PiP source.

**Reproduction.** Under ignored `build/phase-2/c1-zoom-in-20261215-001/`
run `python -B zoom.py` and `python -B modes.py`. Both reruns matched.
SHA-256 prefixes for `zoom.py` and `zoom.json` are `21e00e224ef1` and
`7cb161cf8572`. For `modes.py` and `modes.json` they are `c92f6516f0a5`
and `2af2077d0420`. No TV connection, app build or device trial.

### Can AVF select HDMI 1 for PiP?

**Parked on OLED55C14LB, firmware 03.53.45, 2026-12-15.** The
[AVF lookup](../device-tests/c1-journal.md#avf-provider-lookup) found no
running or declared provider in scope. The earlier display survey had
filtered for different names. Neither HDMI source needed to be active
to check the declarations.

| Evidence checked offline | Result |
|---|---|
| C1 `admission-permission-20261112/compat.api.json` (`8d648277fa2f`, lines 1537–1538 and 1552–1553) | `setInputSrcPIP` occurs once under `com.webos.service.avf`. All 40 AVF entries are private. The list identifies no implementation, input argument or permission for MultiView. |
| [Saved ARM inventory](#move-hdmi-1-to-sub0-before-opening-hdmi-4) | Checked 114 distinct images including local build outputs, with digest verification. No case-insensitive ASCII or UTF-16 LE/BE match for the service, `setInputSrcPIP`, `InputSrcPIP`, `input_src_pip`, `inputSourcePIP` or `pipInputSrc`. Longer names such as `setPipeline`, `SetPIPMode` and `SetPipMask` accounted for the short ASCII `setPIP` matches. |
| [Previously verified C1 display providers](#can-the-registered-display-services-select-sub0-before-acquisition) | The scan included the hash-matched UTP, legacy DVB and video-output images. The saved UTP display table contained only `freezeDTV`. The scan found known `freezeDTV`, `setDisplayWindow` and `setPipHotkey` strings as controls. |

**Decision.** There is no identified handler to replay. Physical HDMI
selection, a second picture while HDMI 4 retains MAIN, and app access
remain unverified. Missing images, dynamically built names and other
registrations remain possible. Reopen for a concrete C1 provider, alias
mapping or working caller. Skip another identical lookup, default switch
or pair trace. No conclusion about a hardware limit follows.

**Offline reproduction.** In ignored `build/phase-2/c1-avf-provider-20261215-001/`,
`node selectors.cjs` exercised the saved filters with synthetic live and
multi-name declaration matches, a near match and missing controls.
`python -B verify.py` checked the saved receipt and image inventory.
The rerun matched `verified.json` (SHA-256 prefixes `435e50cc5458` for
the script and `8aef183ce6cd` for the receipt). This supersedes the
initial local `audit.py` comparison, which compared a tuple with a JSON
list on reload. Both used the same single TV receipt.

### Can a second display connection keep HDMI 1 on SUB0?

**Candidate, OLED55C14LB firmware 03.53.45, 2026-12-15.** A separate
display ID kept the SUB0 client marked connected when HDMI 4 took MAIN
in the offline replay. Reusing the original HDMI 1 ID lost that flag.
Neither result measures frames, an HDMI child changing role or a scaler
release. The [external C1 report](prior-art.md#c1-hdmi-and-twitch-follow-up-2026-12-15)
uses a stream for the second picture. We extended only the display part
of its sequence with a simulated HDMI 4 takeover.

**What reached the display driver.** We followed ordinary SUB0 connection
through a different entry from the [Zoom In selector](#can-zoom-in-show-hdmi-1-while-hdmi-4-keeps-main).
Offsets below refer to the saved images. Names for mode 1 and non-mirror
come from the LG headers cited there.

| Saved image and location | Observed in the isolated guest |
|---|---|
| `videooutput.elf` (`e3f86a398e68`), `doConnect` at `0x6fd58–0x6fdea`, HDMI descriptor at `0x6feee–0x6fef8` | Selects the target sink and calls the service's `setDualVideo(true)` for SUB. The [Starfish branch](#does-releasing-main-suppress-sub0) skips the VAL setter. The older guest selected the alternate branch where VAL at `0x1b880–0x1b882` just returns success. |
| VAL `connect` at `0x1e89c`, `0x1e9f6–0x1ea12`, `0x1e904–0x1e928` | On SUB0, sends property `(1,2,2)` before HDMI input `(3,3,1)`. The HDMI 4 MAIN input is `(3,0,1)`. The middle values are the [observed jack mappings](#what-does-the-native-callers-fixed-port-5-select). |
| `kernel.Image` (`10adace3603b`), `vsc_set_ext_ctrl` → `vsc_set_sub_mode` at `0x664f18`, `0x66a618`, `0x66a8a8–0x66a8d0` | The non-mirror path sends mode 1 (PiP) and window 1 at `0x66a6dc` and `0x66a6f0`. |
| Same image, `vsc_set_input` at `0x669fb8`, `0x66a03c`, `0x66a248–0x66a25c` | At the lower call boundary `0x66a0c0`, HDMI 1 on SUB0 produced five words `(1,6,1,3,3)`. HDMI 4 on MAIN produced `(0,6,0,0,0)`. |

These are presentation routes 1 and 0 and hardware ports 3 and 0.
The [two receiver allocations](#replay-with-measured-hdmi-capacity)
come from a separate replay. We found no receiver grant ID in these
display requests that would join the two results.

**Client lifetime.** Registration reads context and app ID and calls
`addClientInfo` at `0x696f8`. We ran that helper directly. It accepted
three distinct synthetic IDs and rejected a duplicate. It looks up the
ID at `0x690d6` and appends a 200-byte client on the spare-capacity path
at `0x691bc–0x69368`. The [native probe permission map](#tuner-secondary-allocation)
covers register, connect, disconnect and unregister. Runtime admission
and ownership of the underlying HDMI session remain unknown.

| Offline case | Result before general notifications |
|---|---|
| HDMI 1 MAIN → same ID on SUB0 → HDMI 4 MAIN | Both sinks still named HDMI 1 after the second connection. Replacing MAIN cleared that client's connected flag even though SUB0 still named it. |
| HDMI 4 MAIN → HDMI 1 directly on SUB0 | Both clients stayed connected. This assumes a ready HDMI 1 source and skips physical startup. |
| HDMI 1 MAIN → separate inset ID for HDMI 1 on SUB0 → HDMI 4 MAIN | Only the original HDMI 1 client lost its flag. The inset and HDMI 4 stayed connected. No evidence yet that the inset can keep HDMI 1 alive. |
| Fail the mode call, then in a separate run fail the window call | In each run the later input call succeeded and VAL returned success. The SUB0 record alone cannot prove PiP took effect. |
| Fail the SUB0 source call | VAL returned failure. SUB0 stayed inactive and the original HDMI 1 client remained on MAIN. |

The service checks the **target** sink at `0x6fdc0–0x6fdc6` and updates
the sink and client at `0x6ff30–0x6ffa8`. For occupied MAIN it calls
`doDisconnectVideo` at `0x702d0`, looks up the old MAIN ID at `0x70306`
and clears that client's flag at `0x70320` without rechecking its current
sink. This explains the different flags. A later callback or loss of the
source could change either outcome.

**Follow-up.** The [MAIN release replay](#can-hdmi-1-keep-feeding-sub0-when-hdmi-4-takes-main)
checks the displaced child, receiver records and display port selection.

**Reproduction and limits.** In ignored `build/phase-2/c1-pip-reroute-20261215-001/`,
two runs of `python -B route.py` produced identical `route.json`
(SHA-256 prefixes `56887257c2c7` and `8dd007e152e3`, respectively).
The ARM and ARM64 guests used the [saved plane order](../device-tests/archive/c1-hdmi-collection-2026-11-15-to-17.md#val-capability-json--bounded-single-file-collection)
(`408f13b13d2c`), synthetic clients, sink records and provider objects.
The replay starts after parsing, models capability checks, library helpers,
transport and lower hardware returns, and skips subscriber notifications.
It never ran a live service, allocated a receiver, issued a device call
or tested an app on the TV.

### Can HDMI 1 keep feeding SUB0 when HDMI 4 takes MAIN?

**Candidate on OLED55C14LB, 03.53.45, 2026-12-15.** The saved code can
release HDMI 1's main scaler while preserving its separate receiver record
and SUB0 port selection in isolated replays. **Continuous video is unknown.**
The original HDMI 1 child still wants MAIN. The inset has its own display
ID but no demonstrated hold on the receiver or secondary scaler.

**Scope.** We reused the [distinct-client receipt](#can-a-second-display-connection-keep-hdmi-1-on-sub0)
and the [HDMI 1 trial](../device-tests/c1-journal.md#browser-hdmi-1-connector-ownership)
which separated receiver and video registrations. That trial's saved
events contain no release or disconnect. We supplied a synthetic scaler
loss to the video child. A display replacement by itself has yet to be
shown to generate that event.

#### Displaced child and resource manager

1. In `libav-proxy.so.1` (`bcbd9740e258`), the policy callback at
   `0x72c0` parsed the request and called the connector at `0x74f2`.
   In `libav-connector.so.1` (`c7cffeb1437f`), the handlers at
   `0x18904` and `0x18b20` checked the held resource names. Separate
   SUB_SCALER and VHDMIRX controls caused no disconnect in the modeled
   MAIN-only video child.
2. MAIN_SCALER matched. The guest ran the queued disconnect, including
   `0x1c184` → `0x12310`. It sent the original HDMI 1 context, MAIN and
   source port 3 to videooutput disconnect at `0x123a6`, then requested
   release of MAIN_SCALER[0] alone at `0x1c314`. With status 31 the
   modeled surface with no resource list stayed connected. Clearing bit
   16 also triggered surface detachment at `0x14d36`. Neither case sent
   a receiver close. Simulating a failed disconnect send or failed release
   still cleared local video state. Local cleanup cannot prove a grant moved.
3. We passed that release list through `resource-client.elf` (`5f731199a4af`,
   `0xa764–0xa8ce`) and `media-server.elf` (`1f3a45553139`,
   `0x584a8–0x5882a`). The outgoing connection ID selected the video
   record. The saved `libresource_mgr.so.1.0.0` (`241500b9b1ad`) ran
   acquire at `0x219fc`, release at `0x20980` and pool release at `0x12680`.

| Synthetic manager sequence | HDMI 1 receiver | HDMI 4 receiver | MAIN_SCALER[0] |
|---|---|---|---|
| HDMI 1 starts, then HDMI 4 requests its receiver | 1 | 0 | HDMI 1 |
| HDMI 4 requests MAIN before release | 1 | 0 | HDMI 1 retained it. HDMI 4 got state false and index −1. |
| HDMI 1 video child releases MAIN | 1 | 0 | Free |
| HDMI 4 requests MAIN again | 1 | 0 | HDMI 4 |
| HDMI 1 retries while HDMI 4 holds MAIN | 1 | 0 | HDMI 4 retained it. HDMI 1 got state false and index −1. |

This modeled one main scaler, two receivers, separate registrations and
no resource exclusions. The indices belong to this synthetic pool. The
test omitted HDMI_INPUT, SUB_SCALER, device policy, queue arbitration and
backend lifecycle callbacks. The TV's [external-input count](#replay-with-measured-hdmi-capacity)
does not determine the media server's pool configuration.

**Retry risk.** The displaced child retained `MAIN_SCALER` in its
suspended-resource string (+176). After release we delivered two synthetic
availability updates via `AVProxy::updateResourcesStatusCallback`
(`0x6858–0x68d8`). Both reached `tryConnect` (`0x19804`).
SUB_SCALER caused no acquire. MAIN_SCALER produced a new request for one
MAIN_SCALER at `0x1b644` after the resume check (`0x13894`). The manager
retry above uses that request. Actual notification timing is unknown.

#### Display and receiver checks

- **Disconnect ordering.** We restored the prior distinct-client snapshots
  and passed the child's disconnect to `videooutput.elf` (`e3f86a398e68`,
  `0x6eea8–0x6efe4`). Before takeover, only MAIN cleared. After takeover,
  the old client failed the identity check with internal error 69 before
  either sink changed. Disconnecting the inset by its own ID cleared SUB0
  alone. These checks stop before notifications and do not test unregister.
- **Display selection.** We replayed the saved five-word source requests
  past the previous boundary in `kernel.Image` (`10adace3603b`).
  `resource_mgr_ioctl` at `0x6407a0` reached `_ioctl_source` at
  `0x63fc90–0x63fcf4`, `DE_IO_SetWinPortSrc` at `0x648f78` and the HAL
  dispatch at `0x64d630`. With the O20 implementation selected in the
  guest, `DE_REG_O20_SetWinPortSrc` (`0x6815e0`) and `CviMap` (`0x681278`)
  retained the [HDMI 1 port](#what-does-the-native-callers-fixed-port-5-select)
  on SUB0 when MAIN cleared, then selected HDMI 4 on MAIN. Both revision
  branches around `0x24af` ended with HDMI type 6 on both windows and
  selectors **MAIN 0, SUB0 3**. Rejecting the last processor message at
  `0x6490b0` still left these selectors set. Selector values also outlived
  SUB0 disconnect. They cannot establish frames.
- **Receiver activation.** The input plug-in's [index plus one](#what-does-the-native-callers-fixed-port-5-select)
  feeds the kernel input handler (`0xb31694`). We followed the previously
  untested receiver thread branch at `0x74e534–0x74e544` and its getter
  at `0x73a360`. Both ports reached the active branch after the two
  selections. A separate HDMI 1 disconnect control (`0x793920–0x793928`)
  cleared only its flag. This assumed execution reached that branch.
  The full thread, signal lock and pixels were outside the guest. The
  HDMI input plug-in (`f6b8e5c055b4`) has its own close path at
  `0x34e48`, `0x3b9ac–0x3b9e6`, distinct from the scaler release above.

**Follow-up.** The [queue replay](#does-the-queue-close-hdmi-1-or-give-it-main-back)
below replaces the assumed release request and checks the timing of the retry.

**Reproduction.** Under ignored `build/phase-2/c1-pip-feed-20261215-001/`
run `python -B loss.py`, `python -B release.py`, then `python -B port.py`.
Two runs gave identical JSON. SHA-256 prefixes follow in script and receipt
order. These are isolated ARM and ARM64 slices with synthetic objects,
callbacks, RAM-backed registers and simulated message transport. No TV,
device operations, firmware changes, build or packaging.

| Script | Script hash | JSON hash |
|---|---|---|
| `loss.py` | `1de48d12f2cc` | `1e154efd6f67` |
| `release.py` | `e942045cd7db` | `79a9d5779f42` |
| `port.py` | `aef4ed936a63` | `4579e052f9ec` |

### Does the queue close HDMI 1 or give it MAIN back?

**Verified offline on OLED55C14LB firmware 03.53.45, 2026-12-17.**
With equal video priorities and newer HDMI 4 activity, the C1 queue
asked only HDMI 1's video child to release MAIN. The child disconnected
its MAIN output. Both receiver records survived. The queue gave MAIN to
HDMI 4 without immediately inviting HDMI 1 to reclaim it. **Unknown**
whether the HDMI backend keeps the first port feeding live pictures.

The [previous replay](#displaced-child-and-resource-manager) supplied a
loss and called the allocator directly. This replay starts with the
server's acquire command. The queue chooses the target, the child sees
the resulting resource list and the server processes the release with
its callbacks installed. There is only one initial HDMI 4 scaler request.

#### Queue and callback order

1. In `media-server.elf` (`1f3a45553139`), `initAcquireQueue` at
   `0x20d7c` installs the policy and completion handlers. HDMI 1's
   synthetic video ID subscribed via `trackResourcesStatusCommand`
   (`0x5c404`). The initial reply carried an empty resource object.
   `acquireCommand` (`0x562b8`, enqueue at `0x5690a`) enables arbitration.
   The `tryAcquireCommand` control (`0x576c0`, enqueue at `0x57d12`) disables it.
2. In `libresource_mgr.so.1.0.0` (`241500b9b1ad`), `enqueueRequest`
   (`0x2ac20`) enters `processRequest` (`0x28590`). On contention,
   `selectPolicyCandidates` (`0x148a4`) compares level, sublevel and
   activity time (`0xf28a–0xf2ca`). `triggerPolicy` (`0x2746c`) calls
   the server at `0x2b5a8 → 0x2a6e0`. The send at `0x2ac5e` targets
   the HDMI 1 video service with action `release`, quantity 1,
   `MAIN_SCALER`, index −1. Neither receiver gets a policy command.
3. The [child callback](#displaced-child-and-resource-manager) accepted
   that list, sent a disconnect for its HDMI 1 MAIN context on port 3
   and returned the held index **0** for release. Passing its positive
   result to `policyActionResult` (`0x2afd0`) left HDMI 4 waiting.
   Delivering the actual release via `resource-client.elf` (`5f731199a4af`,
   `0xa764`) and the server (`0x584a8`) changed ownership.
4. The manager removed the resource at `0x20b8a`. Its callback at
   `0x20bb0` entered the server (`0x298c4 → 0x291b4`), which reported
   the video registration alive with an empty resource list and called
   `resourceReleased` at `0x294c4`. The queue reprocessed the waiter
   (`0x2b2a0 → 0x2b2e2`), sent successful `acquireComplete` for HDMI 4
   with MAIN index 0 and emptied. HDMI 1 retained VHDMIRX[2] and
   HDMI 4 retained VHDMIRX[1] in this synthetic pool.
5. Only then did the manager check `existRequest` (`0x20bc2`, server
   `0x20230`, queue `0x26a18`) and call `observeAvailableResource`
   (`0x20d8a → 0x1aeb0`). The ID comparison at `0x1aee8–0x1aeee`
   skipped the releasing video child. No MAIN availability message went
   to HDMI 1. When HDMI 4 later released MAIN, the callback at `0x1baea`
   reached server `0x28aa4` and sent the HDMI 1 subscriber index 0.

**Why a retry can matter.** The saved connector (`c7cffeb1437f`) calls
`notifyActivity` at `0x1b62a` just before `acquire` at `0x1b644`.
The earlier child fixture stubbed that notification. Here the client
(`0xb9b0`) sent the video ID through server `0x59b5c` to manager
`0x10cc4`, which refreshed the timestamp at `0x10d0a`. The earlier
direct allocator denial cannot predict the queue's response to a fresh
request. The early event below was deliberately injected.

| Case | Result | JSON SHA-256 prefix |
|---|---|---|
| `handoff` | HDMI 4 got MAIN. No receiver release or immediate retry. | `561091b00468` |
| `try` | HDMI 4 tried without arbitration, got state false and index −1. HDMI 1 kept MAIN. | `3a199c857653` |
| `older` | With HDMI 1 more recently active, HDMI 4's normal request failed without a policy action. | `706e5491aacf` |
| `retry` | Forcing a stale HDMI 1 request after handoff failed without displacing HDMI 4. | `ad3eed0cf190` |
| `fresh` | Injecting MAIN availability while busy prompted activity and a request to release HDMI 4's MAIN. HDMI 1 was waiting when the case ended. | `723a161f3dd5` |
| `unrelated` | Explicitly releasing HDMI 4's receiver alone while its video child held MAIN produced no availability update for HDMI 1. | `de48349627a9` |
| `later` | Explicitly releasing HDMI 4's MAIN generated an offer. Passing it to the HDMI 1 child prompted activity and successful reacquisition. | `797926a4d289` |

**Bounds and reproduction.** The saved `umediaserver_resource_config.txt`
(`50609323ba9e`, lines 92–94, 278–286, 436–441) lists three VHDMIRX
units, one MAIN scaler and priority 4 for avconnector. These are software
settings. The [C1 input service](../device-tests/c1-journal.md#hdmi-receiver-capacity)
reported two physical video receivers. The fixture used two separate
receiver registrations and two foreground avconnector records with tied
levels, distinct synthetic activity times and no app grouping. It modeled
only VHDMIRX and MAIN without exclusions. The bridge supplied the registry
name, clock, logging, timers and bus transport and passed messages between
isolated ARM guests. No full TV policy initialization, timer expiry,
transport races, HDMI backend, SUB grant, hardware or pixels were tested.

Under ignored `build/phase-2/c1-pip-queue-20261217-001/` run
`python -B queuecheck.py <case>` for each row above. Runner SHA-256
prefix `13e0aeff0cbd`. Repeated runs produced identical receipts.

**Follow-up.** The [backend and reconnect review](#does-main-disconnect-stop-the-hdmi-1-feed-or-reconnect-early)
below checks the port close path and the displaced child's local event triggers.

### Does MAIN disconnect stop the HDMI 1 feed or reconnect early?

**Candidate on OLED55C14LB firmware 03.53.45, 2026-12-17.** The saved
C1 code separates the MAIN video output disconnect from HDMI backend
unload. The queue's policy release calls the former. It retains the
receiver registration in the [queue replay](#does-the-queue-close-hdmi-1-or-give-it-main-back).
No observed call proves that the physical HDMI 1 receiver keeps delivering
frames to SUB0. An early foreground or render event can make the original
video child request MAIN again while HDMI 4 holds it.

**Exact disconnect path.** The saved policy payload addressed only HDMI 1's
`avconnector` video ID. The child (`libav-connector.so.1`,
`c7cffeb1437f`) sent `videooutput/disconnect` at `0x123a6` with
source HDMI, port 3 and sink MAIN, then released MAIN_SCALER[0] at
`0x1c314`. Port 3 is the laptop fixture's synthetic HDMI 1 context,
not a measured kernel port. `videooutput.elf` (`e3f86a398e68`)
parses sink and context in `VideoService::doDisconnect`
(`0x6ec1c–0x6ed6e`), finds the client and sink
(`0x6eeac–0x6efdc`) and calls `doDisconnectVideo` at `0x6efe0`.
That routine clears sink state and invokes VAL disconnect at `0x65344`.
The [Starfish check](#does-releasing-main-suppress-sub0) also found a
separate scaler callback before this step. The service updates
subscribers at `0x6f008`. The reviewed path has no call
into the HDMI element close routine or TVRM release.

**A different close path exists.** GIBB constructs the `policyUnload`
event in its [policy callback](#does-hdmi-4-startup-restart-or-unload-hdmi-1).
In `libextinput-service.so.1.0.0` (`7e497c76c377`),
`WatchPipeline::_unload` compares the supplied string with
`policyUnload` at `0x692e8–0x692f0` and has an unload dispatch at `0x6966e`.
`WatcherHDMI::cbPolicyUnload` at `0x8a640` branches on resource
type. Type `0x200` calls `stopVideoSink` via
`PipelineBase::callMethod` at `0x8a6e2–0x8a714`. The controller
then calls `ElementController::doStop` at `0x61d40–0x61d72`.
An unload can continue through the GIBB pipeline's element close
(`libgibb-pipeline.so.1.0.0`, `98c22261bab5`,
`PipelineManager::policyUnload` at `0x24324`, `Element::Base::close`
at `0x2451e`). The HDMI element's `_close` at
`video-hdmi.elf` (`f6b8e5c055b4`, `0x34e24–0x34e48`)
reaches `HdmiVideoControl::hdmi_driver_close`
(`0x3b9ac–0x3b9e6`). The saved queue handoff did not generate or
observe `policyUnload`. The TVRM policy flow is independent of the
media server queue in this review, so this is a possible physical
closure path, not a demonstrated consequence of MAIN loss.

**Reconnect triggers.** We passed the saved queue's `release` payload
to the displaced child's real proxy and connector code using synthetic
objects. We then let each later event drain its scheduled callback.
Two repeated `videoInfo` updates via `video-sink.elf`
(`61fcee10303e`, `setVideoInfo` at `0xa27c`) did not request
MAIN. A single foreground status via `AVProxy::updateAppStatusCallback`
(`libav-proxy.so.1`, `bcbd9740e258`, `0x6cd8`) did.
So did a render-ready true update at `0x5f14`. Turning render-ready
off and on, or background then foreground, also scheduled a new
request. Each new request reached `libav-connector.so.1`
`notifyActivity` at `0x1b62a` and `acquire` for exactly one
MAIN_SCALER at `0x1b644`. This is a conditional risk. The queue
replay emitted no foreground or render-ready change during handoff,
and we have no saved event proving one arrives before HDMI 4 releases MAIN.
If it does, the [fresh retry case](#does-the-queue-close-hdmi-1-or-give-it-main-back)
shows that HDMI 1 can ask HDMI 4 to release MAIN.

The ignored offline runner at
`build/phase-2/c1-pip-backend-20261217-001/backend.py`
uses the saved queue receipt and emits `backend.json`. Their SHA-256
prefixes are `ab0c14f205a8` and `3e4660ff2c22`, respectively.
Two runs produced the same receipt.
This models the child event handlers only. The video output and backend
paths above are static binary analysis. No TV, actual IPC, decoder,
receiver thread, pixels or policy unload execution occurred.

**Decision.** Keep the inset route offline. The queue does not itself
close the receiver or cause an immediate retry. A separate TVRM policy
unload or a later foreground/render event could defeat the arrangement.
The [startup check](#does-hdmi-4-startup-restart-or-unload-hdmi-1)
below follows the producers of these events.

### Does HDMI 4 startup restart or unload HDMI 1?

**No automatic trigger found in the covered paths.** OLED55C14LB,
03.53.45, 2026-12-17. These were two separate offline ARM replays
and a static sink review. There was no end-to-end playback. The
[browser pair trial](../device-tests/c1-journal.md#browser-hdmi-pair--40-second-retry)
opened HDMI 4 first, so its freeze cannot decide this reverse order.

#### Which child receives foreground?

The [earlier replay](#does-main-disconnect-stop-the-hdmi-1-feed-or-reconnect-early)
supplied a foreground event directly to the displaced child. This time
we observed what the server **sent**. We linked the two synthetic media
records and both video children to one foreground card app, installed the
app status callbacks and subscribed both video IDs. We reused the
[queue fixture](#does-the-queue-close-hdmi-1-or-give-it-main-back)
with one MAIN and three synthetic media receiver units. The fixture
preallocates both receiver rows, supplies a successful policy reply
and passes the prior child release list into the client and server.

| Step | Observed server output |
|---|---|
| Associate HDMI 4's media and video IDs and subscribe its child | Only the new subscriber got its initial foreground reply. No update went to HDMI 1. |
| Newer HDMI 4 child asks for MAIN and HDMI 1 releases it | HDMI 4 got MAIN[0]. Policy and pipeline reports identified the handoff. No app status update went to either child. |
| Control after takeover, notify foreground for HDMI 4's child | Only HDMI 4 got a foreground update. |
| Control after takeover, repeat foreground for the entire app | Both got foreground, even without intervening background. This could provoke the earlier MAIN retry. We supplied this app event. |

Both boolean variants of `registerConnection` gave these results with
distinct activity times. A clock control tied HDMI 1's media and video
activity at 40000 instead of 35000 and 40000, leaving HDMI 4 at 50000
and 60000. HDMI 4 was denied before any policy action. This is a fixture
sensitivity, with no evidence of equal timestamps on the TV.

In `libav-proxy.so.1` (`bcbd9740e258`), initialization registers and
tracks status at `0x7114/0x7158`. In `media-server.elf` (`1f3a45553139`),
registration checks foreground at `0x5536a` and associates the connection
at `0x5570c`. We exercised that association in `libresource_mgr.so.1.0.0`
(`241500b9b1ad`, `0x2ed7c`), the connection callback at server `0x20398`,
status tracking at `0x5bce4` and publication at `0x2885c–0x289ee`.
The controls used server `notifyForegroundCommand` at `0x58c04` and
`notifyAppLifeStatusCommand` at `0x4de48`. The latter calls
`updateAppStatus` at manager `0x2cfb8`. The server also observes
application-manager events (`0x1a022/0x1a03c`, updates at
`0x20a58/0x20aa0`). No such external producer ran here.

**Render-ready, static only.** In the external-input library above,
`HdmiController::play` finds `video-sink` in the supplied element list
at `0x6609a–0x6609e` and starts that entry at `0x66124–0x66158`.
`video-sink.elf` (`61fcee10303e`) constructs an AV proxy and stores it
at instance offset `0x18c` (`0xaf18–0xaf8a`). The two direct calls to
`setRenderReady` use that instance, true on start at `0x9c20` and false
on stop at `0x9126`. No broadcast to another sink was found here.
Distinct sink instances and absence of an independent restart on the TV
remain unverified.

#### Would TVRM displace the first receiver?

Unlike the [earlier capacity simulation](#two-hdmi-receivers-in-the-c1-allocator),
both requests ran with TVRM simulation **off** in an isolated guest.
We installed the normal conflict callback from `tvrm.elf` (`82b6ef471b79`,
`0x5f490–0x5f498`), used distinct pipeline and window names under one
synthetic app, and requested video only, purpose 32, HDMI 1 then 4.

- **Saved provider counts, four inputs and two receivers.** HDMI 1 kept
  HDMI_INPUT[0] and VHDMIRX[0] unchanged. HDMI 4 obtained HDMI_INPUT[3]
  and VHDMIRX[1] locally with conflict 0. No release or conflict callback
  occurred on the second request.
- **Artificial one-receiver control.** The policy selector at `0x44104`
  and release routine at `0x4c6e8` ran. At `0x47e98 → 0x608d8` the
  callback's two-resource list named HDMI 1's pipeline, HDMI_INPUT
  and VHDMIRX. We stopped at callback entry, before IPC or a driver close.
- **Central arbitration remains unknown.** Readiness at `0x4584c` was
  false. The central precondition at `0x459f0` returned −4. The wrapper
  accepted that result at `0x46818–0x46826` without reaching
  `rmc_requestResourceToCentralRM` at `0x39f28`. Neither the local
  success nor the separate queue fixture proves simultaneous central grants.

**Where a conflict could lead.** In `libgibb-pipeline.so.1.0.0`
(`98c22261bab5`), registration runs through `0x20dee → 0x27f32`.
`PipelineManager::policyCallbackHandler` constructs `policyUnload` at
`0x20ff6`, calls the service callback at `0x21152` and on zero calls
`PipelineBase::policyUnload` at `0x2116a`. The manager can close elements
at `0x2451e`. Element sharing affects close dispatch
(`libelement-base.so.1.0.0`, `951ffed42164`, `0x18da8–0x18dc0`).
Stopping the video sink alone does not demonstrate HDMI driver closure.

**Reproduction.** Ignored directory `build/phase-2/c1-pip-startup-20261217-001/`.
Run each command there. Two passes gave identical SHA-256 prefixes.

| Offline command | Runner | Receipt |
|---|---|---|
| `python -B status.py 0 distinct` | `56d1233e9c1d` | `status0.json` · `42a0df1cbf4a` |
| `python -B status.py 1 distinct` | same | `status1.json` · `eb52c0cdacf0` |
| `python -B status.py 0 tie` | same | `status0-tie.json` · `78e3bc593d51` |
| `python -B receiver.py` | `a8ef45383ae9` | `receiver.json` · `65b0ef231fe0` |

Host checks passed with `npm.cmd run lint`, `npm.cmd run test:controls`,
`npm.cmd test` and `git diff --check`. The main test suite required a
rerun outside the sandbox after exit 3221225794. No build, packaging
or TV access was involved.

**Follow-up.** The [linked central replay](#can-hdmi-4-get-a-central-receiver-while-hdmi-1-keeps-its-own)
below checks the missing receiver request and policy target.

### Can HDMI 4 get a central receiver while HDMI 1 keeps its own?

**Verified offline for the modeled sequence, OLED55C14LB, 03.53.45,
2026-12-17.** Yes. The saved central manager granted HDMI 4 a different
receiver while HDMI 1 still held its receiver and MAIN. Both receiver
records remained after the HDMI 4 video child took MAIN. The only release
request in this sequence targeted HDMI 1's video child for MAIN_SCALER.
Simultaneous physical reception and motion on SUB0 remain **unknown**.

| Point in one continuous replay | HDMI 1 TV pipeline | HDMI 4 TV pipeline | MAIN_SCALER[0] |
|---|---|---|---|
| Before HDMI 4 | HDMI_INPUT[0], VHDMIRX[0] | Absent | HDMI 1 video child |
| After HDMI 4 receiver completion | Unchanged | HDMI_INPUT[3], VHDMIRX[1] | HDMI 1 video child |
| After HDMI 1's video release and HDMI 4's scaler completion | Unchanged | Unchanged | HDMI 4 video child |

**What changed.** The previous TVRM guest had no central manager ready.
The [queue fixture](#does-the-queue-close-hdmi-1-or-give-it-main-back)
started with preallocated, receiver-only `media` rows. Here we started
with empty pools, ran the saved TVRM ready callback, and passed the
resource JSON from each TVRM client call to the corresponding saved
media server command. The adapter returned each server completion to
TVRM for parsing. The receiver clients registered as `tv`. Both window
and pipeline names were distinct under one synthetic foreground app.
Requests used video purpose 32, HDMI 1 then 4.

1. **Request generation.** In `tvrm.elf` (`82b6ef471b79`), the callback
   registered at `0x458a6–0x458b0` enters `0x46770 → 0x464d8`.
   Readiness at `0x4584c` returned true with simulation off. For each
   pipeline, `0x467fc–0x46814` selected a slot. The precondition at
   `0x459f0` now reached connect at `0x449ea`. We observed two different
   client handles and two registrations with the same app at `0x39914`.
   Resource formatting at `0x45a38` and condition selection at
   `0x45fb6` led to `0x45ab8 → 0x39f28`.
2. **Central decision.** TVRM used `Acquire` at `0x3a06a` for HDMI 1.
   The second request passed the existing normal-watch check
   (`0x45f84`, `0x4606a–0x46078`) and used **`TryAcquire`** at
   `0x3a1ea`. It asked for one HDMI_INPUT at index 3 and one VHDMIRX at
   index 1. In `media-server.elf` (`1f3a45553139`), we used `0x562b8`
   and `0x576c0` respectively. The queue in `libresource_mgr.so.1.0.0`
   (`241500b9b1ad`, `0x2ac20 → 0x28590`) sent successful
   `acquireComplete` results for both IDs with the requested indices.
   TVRM parsed both at `0x45ae6` and returned status and conflict zero
   twice. Its first table row was unchanged. No receiver release ran.
3. **Separate scaler conflict.** In that same manager, the second
   `avconnector` request for MAIN entered policy selection at `0x28a6a`.
   We routed the resulting release list through the
   [displaced child's policy handler](#displaced-child-and-resource-manager).
   It requested MAIN disconnect and released just MAIN_SCALER[0].
   The client release at `resource-client.elf` (`5f731199a4af`, `0xa764`)
   reached server `0x584a8`. We checked the successful HDMI 4 completion,
   empty queue and all four connection lists again after release.

**Occupied-index control.** With both local receiver slots configured
as before, an extra central client held VHDMIRX[1] before HDMI 4 arrived.
Index 2 was still free. HDMI 4's indexed try failed and left it with no
partial grant. TVRM then used ordinary `Acquire` for the same pair.
The queue asked the extra holder to release VHDMIRX[1]. HDMI 1 kept
both its receiver and MAIN. We stopped at that policy request. The
control demonstrates why a spare unit count alone cannot predict a grant.

**Bounds and cross-checks.** The two ARM guests used a synchronous host
adapter in place of client transport and IPC. Client handles, connection
IDs, registration plumbing, clock, provider responses, policy name lookup
and display replies were modeled. The manager used the fixture's policy
metadata defaults and distinct activity times. The three relevant pool
sizes came from the C1 `umediaserver_resource_config.txt` (`50609323ba9e`,
lines 92–94, 248–250, 278–280, types at 402–404 and 437–440).
Its three central receiver units are distinct from the
[two external-input receivers](../device-tests/c1-journal.md#hdmi-receiver-capacity).
The [visible PS5 receipt](../device-tests/c1-journal.md#current-scaler-holder-status)
had HDMI_INPUT[3] and VHDMIRX[0] when HDMI 4 was playing alone. Index 1
here reflects this allocation order. No TV, audio, driver, physical
signal, SUB grant or pixel output was tested.

**Reproduction.** In ignored `build/phase-2/c1-pip-central-20261217-001/`,
`bridge.py` (`8877908d2e62`) calls `central.py` (`d1f7ed56529d`).
They reuse the pinned pair, queue and child fixtures. Two runs of
`python -B bridge.py` produced `pair.json` (`f0d13075a048`).
Two runs of `python -B bridge.py busy` produced `busy.json`
(`b356e342b3d8`). Hashes are SHA-256 prefixes.
Host checks passed with `npm.cmd run lint`, `npm.cmd run test:controls`,
`npm.cmd test` and `git diff --check`. The app and IPK were unchanged.

**Follow-up.** The [inset replay](#can-multiview-hold-a-secondary-scaler-for-an-hdmi-1-inset)
adds a distinct scaler client to this sequence.

### Can MultiView hold a secondary scaler for an HDMI 1 inset?

**Verified offline for an admitted client. App access and HDMI binding
remain unknown.** OLED55C14LB, 03.53.45, 2026-12-17. A separate
presentation registration held all three secondary units through
HDMI 4's takeover of MAIN. Both receivers stayed allocated. Removing
the inset released its units without disturbing HDMI 4. The scaler
request contains a name and quantity. It identifies neither an HDMI
jack nor a display context.

#### Which registration needs the grant?

- In the [earlier default-main TV run](../device-tests/archive/lg-c1-phase-1.md#retained-log-ownership-attribution-2026-11-11),
  B's media pipeline had SUB_SCALER[2] while its separate presentation
  registration took MAIN_SCALER[0]. See
  `build/reports/c1-phase1-load-only-attribution-0.1.0.json`
  (`5877ce431de7`, original log lines 3298, 3503 and 4192).
- In the [explicit secondary local-video control](../device-tests/archive/lg-c1-phase-1.md#mainsub-010-load-only-a-mainb-sub--passed-2026-11-11),
  B's **presentation** registration held indices 2, 1, 0 while A kept
  MAIN. See `build/reports/c1-phase1-sinks-load-only-resource-0.1.0.json`
  (`00a654c055b0`, original log lines 1080 and 2196). These were local
  video sessions. The [HDMI child replay](#hdmi-4-startup-replay)
  independently produced a single request for quantity 3 with the
  secondary role already supplied.
- The player helper is a different operation. In `libplayerAPIs.so.1`
  (`0b0f665415e6`), `StarfishMediaAPIs::acquireSubScalerResource`
  (`0x37770–0x37788`) calls the player's existing resource manager.
  At `0x767c2–0x7684a` it checks a flag, builds SUB_SCALER with
  **quantity 1**, calls acquire on its existing client and records
  success. The direct callers found at `0x49c9c/0x4acb6/0x4ae3a`
  are in the player callback. The helper supplies no HDMI 1 context,
  video-child role change or SUB0 connection. A grant for this helper
  alone is insufficient evidence of independent presentation.

#### One queue with both receivers, MAIN and SUB

We extended the [linked TVRM and central replay](#can-hdmi-4-get-a-central-receiver-while-hdmi-1-keeps-its-own)
with a fourth pool from `umediaserver_resource_config.txt`
(`50609323ba9e`, lines 284–286, SUB_SCALER quantity 3). Each case
started empty. The guest registered a separate client under the same
synthetic foreground app via `libresource_mgr.so.1.0.0`
(`241500b9b1ad`, `0x1f224`, app association `0x2ed7c`). This assumes
registration is permitted. The saved server (`1f3a45553139`) ran
`acquire` at `0x562b8` or `tryAcquire` at `0x576c0`.

| Case | Result | JSON SHA-256 prefix |
|---|---|---|
| `presentation` — `avconnector` acquire before takeover | The saved HDMI child request obtained 2, 1, 0. The ordered grant matched the local-video presentation control. | `3b95e703eb30` |
| `all` — separate `media` client tries 3 before takeover | Kept 2, 1, 0 through the pending MAIN policy and completion. | `14572fdb77f2` |
| `late` — same try after HDMI 4 holds MAIN | All three granted while MAIN remained on HDMI 4. | `c68551089c15` |
| `one` — media acquire for 1 | Held index 2 only. No output binding was supplied. | `e2547ac245d6` |
| `occupied` — another client already holds 2 | Try for 3 failed with no partial grant or SUB eviction. The prior client kept index 2. | `0fbd776f8b2d` |
| `drop` — unregister with 3 still held | All three returned to the free pool without an explicit release first. | `bccf12b3ba61` |

Across all six cases the only policy request targeted HDMI 1's original
video child for MAIN. The final rows retained HDMI 1 input 0 / receiver 0,
HDMI 4 input 3 / receiver 1 and HDMI 4 MAIN[0]. Explicit cleanup passed
the granted indices to server release at `0x584a8`. Server unregister
at `0x55dfc` removed the inset ID. We checked the lookup, empty queue,
remaining rows and SUB free mask after unregister. The guest modeled
client watchers and used the linked fixture's policy and transport
assumptions. No competing SUB request arrived after a successful grant.

#### Display cleanup and app access

In a separate `videooutput.elf` (`e3f86a398e68`) replay we kept the
same display service state throughout. We connected HDMI 1 to MAIN
and to a distinct SUB0 client, disconnected its MAIN, connected HDMI 4
to MAIN, then disconnected and removed the inset. The active flags
for MAIN and SUB0 went through `11 → 01 → 11 → 10 → 10`. The disconnect
path at `0x6eea8–0x6efe4` and name reset at `0x6f012–0x6f02a` left
SUB0 inactive with name `unknown`. Unregister at `0x68204–0x6840c`
reached `removeClientInfo` at `0x66f98` and removed only the inset
from the three-client vector at `0x67032 → 0x730f4`. HDMI 4 stayed
active on MAIN. The detached original client's flag still read 1
in this slice. We skipped notifications and used an empty optional
service pointer at `0x68236`. Full service cleanup remains unknown.

The [saved permission check](../device-tests/c1-journal.md#hdmi-4-secondary-selector-read-only-check)
found no direct media `registerPipeline` group coverage for either probe.
The saved `admission-permission-20261112/compat.api.json`
(`8d648277fa2f`, lines 877, 899–900, 948 and 951) lists acquire,
registration, release, tryAcquire and unregister under private.
The [native videooutput coverage](#tuner-secondary-allocation) applies
to a different service. The direct resource-client acquire call found
in videooutput at `0x44b1a` requests VT_CAPTURE (`0x44b0a`).
Display registration alone supplies no demonstrated SUB grant.

**Reproduction.** Ignored directory `build/phase-2/c1-pip-inset-20261217-001/`.
Run `python -B inset.py CASE` for each of the five media cases above
(`inset.py`, `b3d7025b46e5`). Run `python -B presentation.py`
(`d849aa322e87`) for the presentation comparison with
`c1-hdmi4-role-simulation-20261212-001/replay.json` (`4ef3118d097f`).
`python -B display.py` (`45d7055f7d78`) produced `display.json`
(`5ce4eaddd448`). Two passes produced identical receipts. No TV access,
app launch, hardware output, permission change or new build occurred.
Host checks passed with `npm.cmd run lint`, `npm.cmd run test:controls`,
`npm.cmd test` and `git diff --check`.

**Decision.** Park standalone reservations. The [native client check](#can-a-native-presentation-client-reuse-hdmi-1-on-sub0)
follows the caller that would have to supply the source and own the grant.

### Can a native presentation client reuse HDMI 1 on SUB0?

**C1 OLED55C14LB, 03.53.45, 2026-12-17. Verified offline through request
construction only.** Our Starfish path can create a secondary video client.
Its video source is a decoder. A separate local AV proxy wrapper can build
an HDMI 1 request for SUB0 without taking the port-opening branch, **if the
caller supplies the source**. This is a candidate. App admission, acceptance
of the existing physical feed and simultaneous pictures remain unknown.

#### Where the player chooses its source

The [native helper](../../native/phase1/smp-session.h#L65-L97) creates
Starfish and loads BUFFERSTREAM with an optional `sub_video` sink.
The [local playback control](c1-smp-ndl-resource-path.md) used two decoded
clips. This check starts at proxy creation, after the player would have
obtained its ID. It tests a new presentation, without changing the existing
HDMI child or using the [fixed port 5 path](#what-does-the-native-callers-fixed-port-5-select).

- In `libplayerAPIs.so.1` (`0b0f665415e6`), the callback creates an AV
  proxy at `0x4a442` and passes its sink at `0x4a46a–0x4a470`.
  `createAVProxy` reads the player's media ID, builds and stores the
  proxy (`0x3a6ce`, `0x3a760`, `0x3a7d2–0x3a7da`). We ran this constructor
  with a synthetic video track and normal window, stopped before service
  initialization at `0x3a856` and modeled readiness.
- The internal `setSink` cached the supplied options at `0x46b56–0x46b62`.
  Both player and video connector selected role 4 (`0x46ea6–0x46eb0`,
  proxy call `0x46ca0`). Calling `SetProperty` with that payload returned
  zero (`0x37430–0x37448`). We exercised the internal setter separately.
  Acceptance of extra fields in a public Load request is unverified.
- The allocation log at `0x45ef4–0x45f24` distinguishes decoder port
  +0x160 from HDMI input +0x16c and receiver +0x170. In
  `MediaApiPrivate::setRenderReady(true)`, role 4 selects SUB0
  (`0x44972–0x44978`, `0x44e66–0x44e6a`). The video branch requires
  decoder port != −1 (`0x4498c–0x44992`). It uses its own media ID,
  literal `VDEC`, decoder port and sink (`0x44c70`, `0x44cc4–0x44cc6`,
  `0x44cf4–0x44cfe`, `0x44d2c–0x44d56`) and calls the proxy at `0x449d2`.
- **Static NDL cross-check.** In `libNDL_directmedia_impl.so.1`
  (`a8977319badb`), DirectMediaLoad calls DMPlayer at `0xa3a0`.
  This load path constructs Starfish at `0x129f2`, builds parameters at
  `0x12c18` and calls Starfish Load at `0x12fb4`. No independent source
  selector surfaced on this path.

Each video-only case requested three SUB_SCALER units. The guest checked
the request against the [prior inset receipt](#can-multiview-hold-a-secondary-scaler-for-an-hdmi-1-inset)
and returned its saved grant. HDMI options below added `source=HDMI`,
`sourcePort=3` and `context=laptop` to `avSink.videoSink` with HDMI input
and receiver fields both set to 0. [HDMI 1's display port is 3](#can-hdmi-1-keep-feeding-sub0-when-hdmi-4-takes-main).

| Input to the offline guest | Intercepted videooutput/connect body |
|---|---|
| Plain secondary sink, decoder 6 | VDEC 6, SUB0, player context |
| HDMI options, decoder 6 | VDEC 6, SUB0, player context |
| HDMI options, decoder 3 | VDEC 3, SUB0, player context |
| HDMI options, no decoder | Empty object. The player also sent an empty render-ready object. |
| Control supplying HDMI 1's display port directly to the proxy with sink MAIN | HDMI sourcePort 3, SUB0, supplied context |

This first guest reused the synthetic label `inset` for the player and
the recorded grant. Only the next guest distinguishes parent and child.

#### A separate local wrapper handle

The [earlier handle check](#move-hdmi-1-to-sub0-before-opening-hdmi-4)
looked for an existing child. Here the saved `libav-proxy-wrapper.so.1`
(`ff0f304e0a26`) **created its own** handle via `AVProxyCreateWithParamList`
(`0x4d88 → 0x4810`, constructor `0x4a52`, insertion `0x4ada–0x4b02`).
We used synthetic app and window IDs, pipeline `pane1`, type `media`,
decode type 200 and window type 400. Each run used a fresh guest.

1. Wrapper initialization (`0x3750 → 0x37a0`) reached
   `libav-proxy.so.1` (`bcbd9740e258`, `0x6e78`). The connector supplied
   `pane1` to window registration and videooutput/register
   (`libav-connector.so.1`, `c7cffeb1437f`, `0x142c4`, `0x12714`).
   The proxy requested `avconnector` registration then owner `pane1`
   (`0x7114`, `0x7148`). The simulated resource service assigned the child
   ID `inset`. The same client object made the scaler request.
2. The wrapper applied the secondary sink, foreground status and supplied
   videoInfo via its local handle (`0x38e0`, `0x4458`, `0x3a24–0x3abe`).
   The proxy forwarded ready at `0x5f14`. The connector read videoInfo
   (`0x1a6a4`, `0x1a9c6`), queued work at `0x1bf60` and requested three
   units at `0x1b644`. After the modeled grant, `0x13ede → 0x13a2c`
   changed MAIN to SUB0. We stopped at `0x13f58` before sending.
   The video constructor ran at `0x1930c`. Neither UTP construction
   site (`0x1929a`, `0x195c0`) nor UTP connect (`0x16048`) ran.
3. With the new context `pane1`, the request carried HDMI port 3,
   SUB0 and `pane1`. Changing only the supplied context to `laptop`
   sent `laptop` even though registration still named `pane1`. The caller
   controls that field. Copying an old context does not bind it to a new
   client. Neither request established access to the open source.
4. **Negative control.** With resource registration and owner replies
   both false, initialization still returned 1. The proxy skips the
   success log on failure, still tries the owner and returns through
   `0x7162 → 0x6f0e`. We stopped there without a grant. Require actual
   service acceptance, owner linkage and granted indices as evidence for
   this route. Whether the service requires an accepted owner to display
   video is a separate question.

**Limits and reproduction.** Both guests modeled external calls, logging,
thread scheduling and window services. The player guest supplied track,
content and allocation fields and used the embedded serialization regex
with Python replacement. The wrapper guest ran initialization with
simulated worker readiness and service replies. The prior receipt
(`presentation.json`, `3b95e703eb30`) records HDMI 4 on MAIN after
handoff. We checked those rows separately. HDMI 4 did not run alongside
these guests. No TV access, actual port open, IPC, build or app change.

In ignored `build/phase-2/c1-pip-player-20261217-001/`, run
`python -B player.py` (`cf5ea4c61115`) and `python -B wrapper.py`
(`61e01b667203`). Two passes produced identical `player.json`
(`e38857f87214`) and `wrapper.json` (`913a9d49a8f3`). The fixtures reuse
`role.py` (`bc6aa37fe675`) and `windows.py` (`8a926d1457ed`).
Host checks passed with `npm.cmd run lint`, `npm.cmd run test:controls`,
`npm.cmd test` and `git diff --check`.

**Decision.** Park Starfish sink variations. The [registration comparison](#can-the-wrapper-register-like-the-working-secondary-player)
replaces the simulated resource replies above with C1 server decisions.

### Can the wrapper register like the working secondary player?

**Verified offline on C1 OLED55C14LB firmware 03.53.45, 2026-12-17.**
Once requests reached the saved media server, it accepted a separate
wrapper child under a Starfish parent created before Load. The child
received all three SUB_SCALER units while HDMI 4 held MAIN. The parent
needed no decoder in this replay. **Candidate for MultiView.** Whether
the installed app can use that route and show live HDMI 1 remains unknown.

#### Compare with the moving local clips

The [working B sequence](../../native/phase1-sinks/main.cpp#L44-L49)
reserves a window, creates a player, announces foreground, loads
`sub_video`, then feeds and plays. The [visible overlap run](../device-tests/archive/lg-c1-phase-1.md#mainsub-010-full-staged-feedplay--visible-overlap-verified)
has a redacted projection in `build/reports/c1-phase1-sinks-stages-resource-0.1.0.json`
(`8477cf597a04`). The source line numbers below belong to that run only.

| Clip | Media to presentation link | Media grant | Presentation grant |
|---|---|---|---|
| A | 5197 | 5218, VDEC 3 | 5251, MAIN_SCALER 0 |
| B | 6317 | 6332, VDEC 2 | 6356, SUB_SCALER 2, 1, 0 |

The projector (`build/phase-1/correlate-sinks-full.cjs`, `3fd5fcb774dc`)
matched the media UID in a registration log to a separate presentation
ID in that message. It retained no server owner reply. These links and
grants establish the local resource split. We cannot recover the
ownership verdict from them.

#### What the linked guest changed

The [previous wrapper check](#a-separate-local-wrapper-handle) supplied
registration and grant replies. Now the saved client builds the messages,
the server registers both records and the resource manager decides the
association and allocation. Each case starts from the [linked handoff](#can-hdmi-4-get-a-central-receiver-while-hdmi-1-keeps-its-own)
with HDMI 1 on input 0 / receiver 0, its old video child empty, and
HDMI 4 on input 3 / receiver 1 with MAIN[0]. All names below are synthetic.

1. **Parent.** In `libplayerAPIs.so.1` (`0b0f665415e6`) the resource
   manager constructor (`0x749cc–0x74ade`) requested `media` with an
   empty app ID and reserved false. The saved client's response handler
   populated the ID returned by `getMediaID` (`0x37244 → 0x744c4`).
   We used this ID, `pane1`, for the wrapper's pipeline and display
   context. We never passed it to an HDMI open.
2. **Child.** The player (`0x3a7d2`, `0x3a856`) and saved wrapper
   (`ff0f304e0a26`, `0x4a52`, `0x37a0`) reach the same
   `libav-proxy.so.1` (`bcbd9740e258`) initializer at `0x6e78`.
   Both builders produced the same app, window, pipeline, kind 200
   and window type 400. Both requested `avconnector` with the foreground
   app ID and reserved false (`0x7114`). The returned child `inset`
   proposed `pane1` as owner (`0x7148`). The wrapper never registered
   the parent itself.
3. **Server.** `resource-client.elf` (`5f731199a4af`) serialized
   registration at `0x8d1c–0x8fae`, parsed the reply at `0xf50c` and
   built the owner request at `0xe568`. `media-server.elf` (`1f3a45553139`)
   ran registration (`0x54f64`, manager call `0x5537c`, app association
   `0x5570c`, ID reply `0x558c2`), owner selection (`0x4b564`) and status
   (`0x5bce4`). We checked the reply against the child's stored owner
   at record +332 in `libresource_mgr.so.1.0.0` (`241500b9b1ad`,
   association `0x12064`).

| Guest case | Owner reply and stored owner | Result | JSON SHA-256 prefix |
|---|---|---|---|
| `staged` — player proxy with foreground and Load-style app association | true, pane1 | Registration comparison only. Stopped before decoding. | `eaec8a7d9b70` |
| `parent` — wrapper with idle pre-Load parent | true, pane1 | Child held SUB 2, 1, 0. Parent held nothing. | `2f99590abd38` |
| `foreground` — same with parent foreground notification | true, pane1 | Same grant and output request. | `64579094fca5` |
| `name` — same wrapper parameters, no parent record | false, empty | Child still registered, reported foreground and received all three units. | `92bb698b9871` |

**Why the control matters.** The failed association returned
`returnValue: false` alongside `errorCode: 0` and `errorText: "No Error"`.
Initialization returned 1 in every case. To establish ownership, match
the owner reply to the proposed parent and child and require a true
return value. A scaler grant alone cannot distinguish these cases.

For each wrapper case the acquiring client matched the registered child.
The guest passed its quantity-three request at connector `0x1b644` to
server `0x562b8` and returned the resulting grant. With a supplied HDMI
description the outgoing request named HDMI sourcePort 3, SUB0 and
`pane1`. We stopped at `0x13f58`. No UTP connector ran. The only MAIN
policy action preceded the new registration. Explicit server release
(`0x584a8`) and unregister (`0x55dfc`, child first) restored the initial
rows, all SUB units free and an empty queue. Actual wrapper teardown,
window removal and continuing frames were outside this test.

#### App access and remaining work

The [saved group comparison](../device-tests/c1-journal.md#hdmi-4-secondary-selector-read-only-check)
covered direct calls from `hdmiwindow` and `hdmipair`. The working local
app used `sinks` (see `read-hdmi-secondary-permissions.cjs` lines 51–68
in `c1-tuner-placement-20261123-001`, [native ID](../../scripts/hdmi-window-report.cjs#L2)
and the staged report). The native libraries also distinguish the
parent's default resource client from the presentation client shared by
both paths. The former passes bus value 0 and the latter 3
(`resource-client.elf` `0x7f44–0x7f5a`, `0x85a4–0x85b8`, proxy
`0x7188–0x718c`). The saved connector forwards that argument
(`ums-connector.elf`, `1ca5aa376e8d`, `0x43be–0x43c4`).
`ums-connector-impl.elf` (`ade285c32b1e`) selects LSRegisterPubPriv
for 0 and LSRegister for 3 (`0xbb16–0xbb48`, `0xbf56`). These are
library call paths. Neither the group comparison nor the guest determines
the runtime access decision for this combination.

**Reproduce offline.** In ignored `build/phase-2/c1-pip-registration-20261217-001/`
run `python -B admit.py CASE` for the four case names above. Script
`3acc5a2933c9` reuses the pinned player and inset fixtures. Two passes
produced identical receipts. The guest modeled transport, connection ID
generation, client state, worker timing, window registration and the
foreground host. It executed selected constructor and callback paths,
without running a full Load, bus admission or videooutput service.
No TV contact, app build, package change or new live observation.
Host checks passed with `npm.cmd run lint`, `npm.cmd run test:controls`,
`npm.cmd test` and `git diff --check`.

**Decision.** Close the offline registration comparison. Continue at the
[display service](#can-the-wrapper-add-and-remove-hdmi-1-while-hdmi-4-keeps-main).

### Can the wrapper add and remove HDMI 1 while HDMI 4 keeps MAIN?

**Verified offline through the display handlers on C1 OLED55C14LB,
03.53.45, 2026-12-17.** With HDMI 4 already on MAIN, the saved service
accepted the wrapper's HDMI 1 description for SUB0. In the successful
cases the inset disconnected and its context disappeared. MAIN retained
its owner, port, client and allocation throughout. **Unknown on the TV.**
We supplied a ready source and modeled hardware replies. No frames,
uninterrupted motion, sound or runtime app access were measured.

#### What changed

The [earlier display slice](#can-a-second-display-connection-keep-hdmi-1-on-sub0)
pre-created an inset and began after parsing. The [registration guest](#can-the-wrapper-register-like-the-working-secondary-player)
stopped at the outbound connect. This time we carried the registered
child's actual wrapper messages into one persistent display guest, then
returned the service results through the C1 synchronous reply handler.
The wrapper used a separate Starfish parent `pane1`, child `inset` and
the supplied HDMI sourcePort 3. All names and plane IDs are fixture values.
The original HDMI 1 display client started inactive. No HDMI port reopened.

| Wrapper message | C1 display action in the ordered case |
|---|---|
| Register, app and context `pane1` | `doRegister` inserted a new client and copied the app ID. No existing HDMI context was reused. |
| Connect, HDMI port 3 and SUB0 | The service looked up the sink and client, called the video provider and returned true with a separate plane ID. Both service and VAL showed both planes active. |
| Disconnect, same context, source, port and sink | The handler read sink and context, disconnected only plane 1 and reset its owner. VAL also cleared the secondary connection. The client record still existed at this point. |
| Unregister, context `pane1` | Removed only that record. Both original clients remained. The final MAIN client still named HDMI 4's display port 0. |

After establishing MAIN, write monitors saw **zero writes** to its
108-byte sink and 200-byte client records. All subsequent plane-specific
mode, window, input and disconnect operations targeted plane 1. The
service also toggled dual video. This fixture supplied provider type 0.
The [type 2 replay](#does-releasing-main-suppress-sub0) below corrects
that assumption for the saved Starfish library and adds scaler callbacks.
We checked the two receiver rows, HDMI 4's
MAIN_SCALER[0], the empty queue and all three free SUB units after release.

#### Cleanup controls

| Case | Disconnect outcome | After unregister | JSON SHA-256 prefix |
|---|---|---|---|
| `ordered` | Render-ready false, drain queued disconnect, then finalize. Service replied true. | SUB0 off, owner reset, VAL off. | `866b79cfbfd6` |
| `direct` | Finalize invoked disconnect internally. Service replied true. Resource-client finalization was modeled. | Same clean display state. | `aa6c25467688` |
| `lost` | Simulated send failure before delivery. No service disconnect reply. The synchronous caller still returned 1 after the earlier successful connect. | Inset client gone, SUB0 still active with the old owner, VAL still on. | `4c36ca768f34` |
| `rejected` | The lower source reset returned −1. The service returned false with driver error 20. The connector received 20. | Inset client gone, service active flag clear, owner still `pane1`, VAL still on. | `159d03e90237` |

Unregister returned true and wrapper finalize returned 1 in **all four**
cases. In the failed send case the synchronous caller took the branch at
`0x20532–0x2053a` without receiving a new reply, then read the previous
success flag at `0x20554`. In the rejected reset case the service cleared
the active flag at `0x65330` before calling VAL at `0x65344`. After the
failure it skipped the owner reset. **Neither finalize success nor a
cleared service flag proves teardown.**

The normal-window connector emitted one release containing SUB indices
2, 1, 0 **twice**. The guest forwarded all six entries unchanged to the
saved server's `release` handler at `0x584a8`. The child's allocation
emptied and the SUB free mask returned to 7 before resource unregister,
including in both failed display cases. That check covers only this grant
and queue. The earlier hand-built release contained three entries.

#### Firmware references and limits

- `libav-proxy-wrapper.so.1` (`ff0f304e0a26`) ready `0x3a24` and finalize
  `0x3804`. `libav-proxy.so.1` (`bcbd9740e258`) requests resource-client
  finalization at `0x5bf6` before connector finalization at `0x5c04`.
- `libav-connector.so.1` (`c7cffeb1437f`) sends register, connect,
  disconnect and unregister at `0x12714`, `0x13f58`, `0x123a6` and
  `0x128be`. The synchronous caller at `0x204e0` consumes results from
  `0x209d8` (`returnValue` and `errorCode` at `0x20abc–0x20af8`).
  Queued disconnect enters at `0x1ce48`, release at `0x1c314`.
  Finalize calls disconnect at `0x1cc02` and the unregister loop at
  `0x1cc40`.
- `videooutput.elf` (`e3f86a398e68`) handler entries `0x694ec`,
  `0x6f930`, `0x6ec1c`, `0x6805c`. Client insertion and app assignment
  at `0x696f8` and `0x69872`, provider connect at `0x6fdea`, disconnect
  at `0x6efe0`, failure at `0x6f19a`, owner reset at `0x6f026`, removal
  at `0x683f8`. `val-starfish.elf` (`344afde92a52`) calls the lower
  disconnect at `0x1ead4` and clears its connected flag at `0x1eaea`
  only on success.
- The guest modeled LSHelpers field extraction, parse completion, JSON
  response construction, transport and worker timing. It passed typed
  fields to the handlers and used their reply keys and values. The test
  assumes the extra disconnect fields are accepted. It modeled absent
  success error codes as zero. Subscriber delivery, window operations,
  the optional service at `0x68236`, client watchers and actual bus
  admission were outside scope. It ran the saved VAL and driver paths
  with simulated processor replies. Resource release used the wrapper
  payload, followed by explicit server unregister, child before parent.
  Complete native destructor behavior remains unknown.

**Reproduce offline.** In ignored `build/phase-2/c1-pip-display-20261217-001/`
run `python -B linked.py CASE` for each case above. `linked.py`
(`90647538aab9`) and `service.py` (`2b3b0d042668`) reuse pinned
`admit.py` (`3acc5a2933c9`) and `route.py` (`56887257c2c7`).
Two passes produced identical receipts. No TV access, actual IPC,
package changes or hardware tests.
Host checks passed with `npm.cmd run lint`, `npm.cmd run test:controls`,
`npm.cmd test` and `git diff --check`.

The [pre-removal check](#can-the-app-confirm-sub0-disconnected-before-removing-the-client)
below follows the callback and the display state before unregister.

### Can the app confirm SUB0 disconnected before removing the client?

**No reliable confirmation through this wrapper.** Verified offline on
saved C1 OLED55C14LB firmware 03.53.45, 2026-12-17. The wrapper released
the inset's SUB grant before reporting the same disconnect callback on
success, rejection and missing delivery. Waiting to remove the client
still leaves a period when SUB is free and the lower layer can be connected.

#### What the app could observe

We reused the [linked display setup](#can-the-wrapper-add-and-remove-hdmi-1-while-hdmi-4-keeps-main)
with the supplied HDMI 1 source on SUB0. We attached all four wrapper
callbacks before selecting the sink and confirmed a connect callback
on the right handle. We then set render-ready false, drained the queued
disconnect and stopped **before finalize or unregister**. In every case
the same handle received disconnect code 8 and sink value 4. No error
or info callback distinguished the outcomes. The internal result in the
table was visible to the replay, absent from that callback.

| Case and simulated condition | Internal result | Disconnect update reached | SUB0 after handler or wait (connected, context) | VAL connected | JSON SHA-256 prefix |
|---|---|---|---|---|---|
| `ordered` normal reply | 1 | Yes | false, unknown | No | `476edc2d817b` |
| `rejected` source reset failed | 20 | No | false, pane1 | Yes | `2b8cb23e57ae` |
| `lost` send failed | 1 cached | No | true, pane1 | Yes | `916a766ebe23` |
| `noReply` service completed, reply missing | −1 | Yes | false, unknown | No | `416d43f3022d` |
| `timeout` send accepted, no delivery by timeout | −1 | No | true, pane1 | Yes | `866dfb7f248d` |
| `mode` mode reset returned −1 | 1 | Yes | false, unknown | No | `77858e841d6a` |
| `window` window reset returned −1 | 1 | Yes | false, unknown | No | `0551c7bda69f` |

Both receivers and HDMI 4's `MAIN_SCALER[0]` remained allocated. MAIN
kept its connected flag, owner and port with zero writes to the monitored
sink and client records. The `pane1` client row remained registered in
every case. Only the sink's context changed to the literal `unknown`.

#### Why a status update or retry can mislead

- On success the service calls its subscriber update with SUB0 **false,
  pane1**. Only afterwards does it clear the name. A rejected reset skips
  that update but leaves **false, pane1** in the status formatter while
  VAL remains connected. Other actions such as blanking or moving a window
  can publish the same status fields. A fresh read showing **false,
  unknown** after a known **true, pane1** distinguished VAL flag clearance
  in this fixture. It loses the owner identity and carries no request ID.
  The mode and window cases also show why it cannot certify every reset.
- As a negative control, after error 20 we removed the simulated fault
  and passed the identical request once more to the saved handler.
  It returned error 68, “Video not connected”, without another provider
  call. VAL's own `isSinkConnected(SUB0)` still returned 1. Treat this
  result as unresolved. A second request cannot repair this state.

#### Evidence and limits

- Same images and hashes as [above](#firmware-references-and-limits).
  Wrapper callback setters at `0x3ee4/0x3fe4/0x40e4/0x41e4`, disconnect
  binding at `0x4058`. The connector's wait at `0x2056e` returns −1 via
  `0x20590` on timeout. After release it calls `getUnmarkedStatus` at
  `0x1c880`, invokes the callback at `0x1c8a2` and sets status at `0x1c85a`.
- `videooutput.elf` checks the active bit at `0x6eeb8–0x6eebe` and builds
  error 68 at `0x6f14e–0x6f158`. It clears the bit at `0x65330` before
  the provider call. The update at `0x6f008` precedes context reset at
  `0x6f026`. Status reads and notifications share the builder via
  `0x6c25a/0x6c484`. Blank and window updates call it through `0x6c454`
  at `0x6e8b2/0x7167a`. We replayed the first three sink fields
  (`0x6b74c–0x6b7d6`) from snapshots at update entry and after the wait.
  This tests field construction only. Subscriber delivery, app permission,
  competing owners and late messages remain unknown.
- `val-starfish.elf` reads its cached sink flag at `0x1e5ac–0x1e5c6`.
  The SUB reset calls window property and source disconnect at
  `0x1eac4/0x1ead4`. Simulated processor returns at `kernel.Image`
  (`10adace3603b`) `0x66a6dc/0x66a6f0/0x66a0c0` cover mode, window and
  source respectively. No hardware readback or physical playback test.

**Reproduce offline.** In ignored `build/phase-2/c1-pip-confirm-20261217-001/`
run `python -B confirm.py CASE` for each table key, then
`python -B duplicate.py`. Scripts `66f489f5c8a6` and `1202983f2a11` reuse
the pinned display guest and its transport, window and worker assumptions.
Two passes matched all eight receipts, including `duplicate.json`
(`bab7cd567744`). Host checks passed with `npm.cmd run lint`,
`npm.cmd run test:controls`, `npm.cmd test` and `git diff --check`.
No TV connection, app build or package change.

**Decision.** Park wrapper-led teardown. The [direct request](#who-owns-the-first-inset-disconnect)
below tests a different order.

### Who owns the first inset disconnect?

**Verified offline, OLED55C14LB 03.53.45, 2026-12-17.** The guest called
the display handler directly and saw its result with SUB still held. The
wrapper still believes it owns a connected inset. **Finalize sends its
own disconnect.** There is no demonstrated exclusive handoff or reliable
recovery. Keep this combination **unsafe_to_test** on the TV.

We kept the [linked wrapper](#can-the-wrapper-add-and-remove-hdmi-1-while-hdmi-4-keeps-main)
ready and submitted only the registered inset context and SUB0 to
`videooutput.elf` (`e3f86a398e68`, `0x6ec1c`, fields at
`0x6ed12/0x6ed48`). The guest read the fresh handler result directly
instead of the connector's cached result. It checked the server after
each direct step, including the simulated deadline. SUB indices 2, 1, 0
remained assigned to the inset, both receivers and HDMI 4's MAIN[0]
stayed allocated, and the queue was empty. There was no competing policy
event. The grant was held by leaving the wrapper alone. The app did not
acquire a lock against release.

| Case | Direct result before wrapper cleanup | Wrapper disconnect and final lower state | JSON SHA-256 prefix |
|---|---|---|---|
| `ok` | True, VAL clear | Finalize got 68, still clear | `56284e2708cd` |
| `queued` | True, VAL clear | Ready false got 68, then finalize sent no third request | `f3b88236c261` |
| `wrong` | Other registered context rejected with 69, VAL on | Correct context succeeded, clear | `9ec5acabb2dd` |
| `reset` | Source reset rejected with 20, VAL on | 68, still on | `07ac63b4d4e4` |
| `rebind` | 20, same inset reconnected, new disconnect succeeded after fault cleared | 68, clear | `74fb65a3ffa7` |
| `persistent` | Same sequence with fault retained, second reset returned 20 | 68, still on | `bb374da4627c` |
| `pending` | No delivery by deadline, VAL on | Wrapper reached service first and cleared it | `41324e1c43bb` |
| `missing` | Delivered, reply withheld, VAL clear | 68, clear | `d6cd01e9a441` |
| `late` | No delivery by deadline, then original request delivered successfully before finalize | 68, clear | `7b5bad00469e` |
| `stale` | True, then a fresh connection under the same context | Old wrapper disconnected the replacement successfully | `dc58a4e2c97a` |

**Why recovery remains open.** On error 20 the service cleared its active
bit but retained the context. Reconnecting restored the bit. VAL already
considered the sink connected and returned early (`344afde92a52`,
`0x1e8c4–0x1e8cc → 0x1e986`). No new input command ran. The plane output
still held the guest's sentinel 999. This only allowed another reset to
reach VAL. It did not demonstrate restored video. A persistent failure
survived removal. Reconnecting to an occupied sink can displace its
owner at `0x702d0`. Do not use this control as a recovery procedure.

The two missing replies were indistinguishable to the caller at deadline.
Only the guest knew VAL's state. A late reply was scheduled explicitly,
without testing real cancellation or delivery after shutdown. The handler
checked active state and context (`0x6eeb8–0x6ef0a`, `0x6f1c2–0x6f1cc`).
Reusing the same name let the old wrapper remove a newer connection.
Neither 68 nor a timeout authorizes release, unregister or context reuse.

In all ten shutdown controls, the wrapper emitted one disconnect at
`0x123a6` and released SUB regardless of its result. Direct finalize
entered the wrapper at `0x3804`. Its [connector](#firmware-references-and-limits)
called disconnect at `0x1cc02` after the resource-finalize call.
With ready false the queued path ran first. All ten unregistered and
returned finalize success. MAIN sink and client writes were zero. These
are forced offline endings to expose the failure state. Resource-client
finalization was stubbed and server unregister explicit. Full destructor,
process death, hardware state and uninterrupted MAIN playback are unknown.

**App access is a candidate.** The [native group check](../device-tests/c1-journal.md#live-tuner-and-secondary-output-read-only-checks)
covers display disconnect. The [existing native adapter](../../native/phase2-hdmi-dispatch/adapter.h#L34-L60)
has one-reply callbacks and cancellation for the HDMI control. No display
call was added. The guest modeled typed parsing, reply construction and
transport. Actual bus admission, sender checks, delivery to our app and
independent lower-layer confirmation remain unverified. A future caller
would need a fresh request correlation and exclusive control of teardown.

**Reproduce offline.** In ignored `build/phase-2/c1-pip-first-20261217-001/`
run `python -B first.py CASE` for the ten keys above. Script
`9ee73b65dbce` reuses `linked.py` (`90647538aab9`) and its pinned inputs.
Two passes matched. Park further wrapper variations until a different
ownership or recovery mechanism is identified.

### Does SUB0 still query HDMI 1 after MAIN takeover?

**Verified offline, OLED55C14LB 03.53.45, 2026-12-17.** The saved
kernel's periodic video task continued to request HDMI 1 timing for SUB0
while MAIN requested HDMI 4. A change to HDMI 1 alone produced a separate
inset format command. **Live frames remain unknown.** Two controls show
why correct-looking timing can coexist with a stopped or failed path.

We extended the [port selection replay](#display-and-receiver-checks)
in a separate ARM64 guest. We ran the periodic task between display
input changes, keeping one kernel state. We supplied synthetic receiver
records, including readiness and dimensions, and ran the saved stable
timing getter. The [jack mapping](#what-does-the-native-callers-fixed-port-5-select)
puts HDMI 1 on hardware port 3 and HDMI 4 on port 0. The global input
field held the one-based value 1 after selecting port 0. The periodic
task used the individual window selectors.

| Stage in `stable` | MAIN query and returned size | SUB0 query and returned size |
|---|---|---|
| HDMI 1 alone, then inset added | Port 3, 1920 × 1080 | Initially none, then port 3, 1920 × 1080 |
| MAIN disconnected | None | Port 3, 1920 × 1080 |
| HDMI 4 on MAIN | Port 0, 3840 × 2160 | Port 3, 1920 × 1080 |
| Change only port 3's synthetic timing | Port 0, 3840 × 2160 | Port 3, 1280 × 720 |
| Deactivate port 3, read immediately | Port 0, 3840 × 2160 | Port 3, **still 1280 × 720** |
| Separately clear port 3's byte +0xe93 | Port 0, 3840 × 2160 | Port 3, success with **0 × 0** |

**Receiver control.** The input disconnect cleared port 3's activation
byte +0xea9. The getter still returned the previous dimensions before any
receiver thread could invalidate them. We manually cleared +0xe93 for
the final control. Neither the duration of retained timing nor the real
effect of MAIN loss on either byte is known.

**Presentation control.** With MAIN unchanged, the 720p change sent
processor messages 0x35 and 0x0d for window 1 alone. In `timing`, a
second guest with simulated timing replies, we rejected the 0x0d format
message. The call returned −1 and skipped the O20 setter. Both the
per-window resource record and the timing getter nevertheless reported
1280 × 720. The next unchanged poll sent no replacement. A further size
change reached the setter. A failed timing read zeroed only SUB0's
dimensions and a restored reply repopulated them. A cached size cannot
confirm processor acceptance, signal lock or motion.

**Saved `kernel.Image` (`10adace3603b`) offsets**

| Path | Evidence |
|---|---|
| Select and poll | `vsc_set_input` stores the HDMI port per window at `0x66a248–0x66a25c` and copies the descriptor [even on a failed submission](#sub0-source-and-reset-at-the-processor-mailbox) at `0x66a0cc–0x66a0e4`. `vsc_v4l2_vp_thread` walks four records at `0x66c04c–0x66c07c`. The HDMI branch reads the selected byte at `0x668f2c` and follows `0x668f3c → 0x6545b0 → 0x792ff0 → 0x6f7490`. |
| Receiver | The chip branch above 0x249f binds `HDMI21_HAL_Rx_Get_StableTimingInfo` at `0x6f6878–0x6f6884`, `0x6f696c–0x6f699c`. The getter indexes rows at `0x7415ec–0x741620`, checks readiness through `0x741774–0x741814` and uses +0x6dc/+0x6d0 at `0x741ee8`. Input select `0xb316cc–0xb316f0` and disconnect `0x793920–0x793928` call the separate activation setter `0x73a290`. |
| Format | `0x669008–0x66901c` sends the 100-byte request and continues without checking the result. `_ioctl_source` copies it by window before calling `DE_IO_SetCviSrcType` at `0x63fdcc–0x63fdfc`. Message calls at `0x64393c/0x643988` precede HAL dispatch at `0x643998 → 0x64c710`. The O20 routine copies to one shared last-request location at `0x681724–0x681730`. The periodic cache write and getter are separate at `0x668ce8–0x668d24` and `0x66c3e8`. |

**Limits and reproduction.** In the same ignored directory run
`python -B stable.py` and `python -B timing.py`. Script → JSON SHA-256
prefixes are `27732f6079d1 → 839825a53875` and
`d8e50bfe91ef → 80a122a01cb4`. Both ran twice with matching receipts.
The guests reused `route.py` (`56887257c2c7`), modeled initialization,
hot plug, ancillary format and active-window checks, picture processing,
input selection acknowledgments and processor replies. They did not
run the receiver update loop, real IPC, physical inputs or pixel output.
The display client and kernel tests were separate. No TV access, app
build, package change or new device observation.
Host checks passed with `npm.cmd run lint`, `npm.cmd run test:controls`,
`npm.cmd --offline test` and `git diff --check`. The full suite passed
outside the sandbox after the sandboxed `npm.cmd test` failed in the
synthetic Git for Windows pipeline checks.

### Does HDMI 1 produce fresh timing for SUB0?

**Verified offline, OLED55C14LB 03.53.45, 2026-12-17.** With both
simulated links powered and locked, the saved receiver loop kept sampling
HDMI 1 while HDMI 4 took MAIN. It published a changed HDMI 1 size during
the handoff sequence and a second one after MAIN settled. Both reached
SUB0 alone. Neither receiver asserted local video mute in the ordinary
run. **Unknown on hardware.** The experiment supplies the signal and
lock. It cannot establish that the C1 sustains both, or that either
pane shows advancing frames.

We replaced the [seeded receiver records](#does-sub0-still-query-hdmi-1-after-main-takeover)
with per-port simulated video monitor (VMON) registers. Pending and
stable sizes started at zero. One ARM64 guest ran all four receiver rows
per scan and the periodic display task at the checkpoints below. The
trace records register reads, comparisons, writes to the stable width,
mute requests and bit values, window queries and format messages.
Scan numbers refer to the replay schedule. Actual C1 timing is unknown.

| Scan in `normal` | Receiver observation | Returned MAIN / SUB0 dimensions |
|---|---|---|
| 24–29 | Port 3 published 1920 × 1080 at 24. Added the inset, then released MAIN. | At 29 only SUB0 queried HDMI 1 and got 1920 × 1080. |
| 30–32 | Selected port 0 on MAIN. Both read their own monitors on every scan. | 0 × 0 / 1920 × 1080 |
| 33 | Changed only the HDMI 1 signal to 1600 × 900. Its stability counter reset while the old size remained in memory. | 0 × 0 / 0 × 0 |
| 53, 57 | HDMI 4 published 1280 × 720 at 53. HDMI 1 published 1600 × 900 at 57. | 1280 × 720 / 0 × 0, then 1280 × 720 / 1600 × 900 |
| 58, 82 | Changed only HDMI 1 back to 1920 × 1080. The loop detected it at 58 and published at 82. | 1280 × 720 / 0 × 0, then 1280 × 720 / 1920 × 1080 |
| 103–128 | Removed only port 3 lock and clock, keeping 5 V present. Offered 1600 × 900. No port 3 VMON size reads or stable writes in 26 scans. Stored size stayed 1920 × 1080. | 1280 × 720 / 0 × 0 at both polls |
| 129–153 | Restored lock and clock. The loop detected the pending change and published it at 153. | 1280 × 720 / 1600 × 900 |
| 154–178 | Cleared port 3 activation with the input disconnect while continuing to supply a powered, locked signal. The loop read the cleared flag and still published a new size. | 1280 × 720 / 1920 × 1080 |

After scan 53, every format change sent the pair `0x35`, `0x0d` for
window 1 only, including the temporary zero sizes. Port 0 kept its
1280 × 720 record. The final control isolates the activation flag.
It does not simulate closing the whole input pipeline or losing power.

**Controls**

- In `warm`, both simulated signals were present from scan 1. Both
  receivers published at scan 24, before selecting HDMI 4. MAIN returned
  1280 × 720 on the first poll after takeover. HDMI 1's recorded state
  matched `normal` on all 178 scans. The initial zero on MAIN in
  `normal` depended on when we supplied HDMI 4.
- In `steady`, HDMI 1 kept the same signal through scan 57. All 57
  scans read its dimensions. Only scan 24 published them. An unchanged
  record alone cannot distinguish continued sampling from a stale row.
- In `muted`, we explicitly called the saved timed local mute setter
  for port 3 after scan 57. Its mute bit stayed set through scan 101.
  At 82 the receiver still published 1920 × 1080 and SUB0 sent that
  format. The loop requested unmute on scans 58–102. The bit cleared at
  102 after 900 simulated ms, with no new format message. All 14 display
  checkpoints matched `normal` apart from the recorded mute bit. Even
  fresh timing and a format command can coexist with receiver mute.

**Saved `kernel.Image` (`10adace3603b`) offsets**

| Path | Evidence |
|---|---|
| Scan | `__HDMI21_HAL_Rx_MainThread` from `0x74e3c0` to the sleep boundary `0x74ed70`. Port rows start at `0x2306938`, stride `0x1060`. Supply 5 V at `0x74e4d4` and PHY lock and clock at `0x74e6ac/0x74e6b4`. The activation check `0x74e538 → 0x73a38c` read +0xea9 after sampling on the locked path. |
| Sample | `0x74ffd4–0x74ffe0` compares +0x738 with threshold 23. `0x7500a4–0x7500c4` increments and fills +0x6e4 through `0x739c58/0x739c64`. VMON reads packed widths and heights at register offsets 0x1588 and 0x1594 (`0x761e9c/0x761ee4`). |
| Publish | `0x750ca8` checks sync again at the threshold. On a match, `0x7518c4–0x7518dc` advances the counter to 24 and passes zero to `0x73e980`. The 60-byte copy into +0x6a8 at `0x73eb44–0x73eb70` wrote the width at `0x73eb68`. The other caller `0x750de0–0x750dec` passes one to **clear** the record (`0x73eca4–0x73ecb8`). No clear calls occurred here. |
| Recheck | With configuration +0x29ec set to 1, `0x7515a8 → 0x751ce8` compares another reading (`0x73f7b0`). A change resets +0x738 at `0x751d2c`. The getter at `0x741780–0x74178c` withholds dimensions through count 23. |
| Local mute | `0x74e744–0x74e758` checks local mute and +0x1048. `0x750194 → 0x73a690` requests release. `0x73a794–0x73a7a4` checks elapsed time against configuration +0x31c. `0x762790–0x7627d4` changes bit 16 of register 0x428. Other writes to that register preserved the bit. |

**Reproduction and limits.** In ignored `build/phase-2/c1-pip-producer-20261217-001`,
run `python -B rx.py steady`, `python -B rx.py normal`,
`python -B rx.py muted` and `python -B rx.py warm`. Runner SHA-256 prefix
`1d00c74ab1e4`, JSON prefixes in order `650ce64496ff`, `7cffb6402715`,
`d3416177cd72`, `c0fdf770facf`. Each produced an identical receipt on
repeat. The runner reuses
`stable.py` and `route.py` above. It models initialized ports, hot plug,
power, PHY responses, independent register banks, ordinary 60 Hz
timings, 20 ms clock steps, some ancillary packet, bridge, color and
audio operations, display acknowledgments and processor replies. It
starts with ready flags set for each selected port. It does not replay
link training, actual arbitration, concurrent workers, active-window
checks or pixels. No TV access, app build or package change. Host checks
passed with `npm.cmd --offline run lint`, `npm.cmd --offline run test:controls`,
`npm.cmd --offline test` (outside the sandbox for the synthetic shell
tests) and `git diff --check`.

### SUB0 readiness startup

**Verified on OLED55C14LB, 03.53.45 reference firmware, 2026-12-17.**
The [single launch](../device-tests/c1-journal.md#sub0-readiness-launch)
reached the native executable. The exact LS2 duplicate-service-name
diagnostic for this app appeared between exec and close. Its format
string is at file offset `0x2a7e4` in the saved `libluna-service2.so.3`
(`e731f7ab993d`). SAM's wait status 256 decodes to exit 1. In
[main.cpp](../../native/phase2-hdmi-sub0/main.cpp) at revision `5356fef`,
line 185 returns 1 when `Device::start()` fails. The status-only
branch calls `getStatus` at line 197 and would return 0 or 3 after
the indication. This explains why the trial cannot determine display
admission. The monitor's lack of a call alone would be inconclusive.

**Candidate cause.** Readiness 0.1.0 initializes SDL at line 78 and attempts
named LS2 registration at line 88. The saved SDL library (`d3358bab5342`)
contains application-manager registration URIs at offsets `0x8bd50`
and `0x8bda0`. These strings do not identify who held the bus name.
The [earlier adapter](../../native/phase2-hdmi-dispatch/adapter.h)
registers before SDL at lines 71 and 81.

**Verified offline, 2026-12-19.** [Readiness 0.1.1](../build.md#sub0-readiness-011)
registered once, verified its own name and attached to GLib before
starting SDL. The handle stayed registered through SDL shutdown
(0.1.1 source lines 203–205). The readiness branch requested only
`videooutput/getStatus` with `subscribe:false` (0.1.1 line 230).
In `build/phase-2/hdmi-sub0-0.1.1/startup-check.json` (`ffef44df60af`),
all 20 modeled cases returned the expected codes for the packaged ARM
binary (`c5ff9f4e84c3`). Registration failure returned 11 before SDL.
Startup failures sent no query. The successful path sent one. Rejection,
timeout and invalid data produced distinct results.

**Verified on the C1, 2026-12-19.** [The 0.1.1 launch](../device-tests/c1-journal.md#sub0-readiness-011-launch)
still logged a duplicate name 51.939 ms after exec. SAM's raw wait status
14 means SIGALRM, consistent with the 28-second alarm (0.1.1 line 214)
and 28.034 s to close. There was no normal exit code. The monitor only
covered the first part of the run. The duplicate message alone cannot
identify which registration failed. Status admission and the exact
blocking call remain unknown. Unicorn simulated external calls and replies
and did not exercise the C1's callback timing.

**Candidate cause with a C1 comparison.** The 0.1.1 reader attached its GLib
context but only iterated it in `wait` and `exchange` (lines 131 and 148).
Neither runs inside SDL initialization or shutdown. The [working adapter](../../native/phase2-hdmi-dispatch/adapter.h#L77)
starts a [context dispatcher](../../native/phase2-context-dispatch/dispatcher.h#L13)
before SDL and joins it after SDL quits (lines 141–146). In the
[earlier C1 comparison](../device-tests/c1-journal.md#first-picture-development-summary),
0.1.10 measured 20,027 ms in SDL initialization and its trace ended on
entry to quit. With dispatch running, 0.1.11 measured 68 ms in startup
and 13 ms in shutdown. These were different builds of the older native
app. They justify testing continuous dispatch in the reader, without
claiming that it explains the duplicate name or guarantees display access.

**Verified offline, 2026-12-19.** [Readiness 0.1.2](../build.md#sub0-readiness-012)
starts the same dispatcher [before SDL](../../native/phase2-hdmi-sub0/main.cpp#L161)
and [joins it after SDL quits](../../native/phase2-hdmi-sub0/main.cpp#L352).
The worker owns the GLib context, LS2 send, reply and cancellation.
It publishes a copied reply to the main thread. The one-second reply
deadline allows up to 100 ms more for worker completion. A failed join
exits before unregister. The reader has one request slot and [only calls
getStatus](../../native/phase2-hdmi-sub0/main.cpp#L388). The 28-second
process alarm remains in place.

The [host test](../../tests/host/hdmi_sub0_startup_test.cpp) forced
simulated SDL startup and shutdown to wait on real GLib callbacks.
Both returned. SIGALRM in separate child processes left `sdl-init`,
`getStatus` and `sdl-quit` as the respective last markers. A blocked
worker produced code 74 at `join`. These results apply to the host.

**Verified on OLED55C14LB, 03.53.45 reference firmware, 2026-12-19.**
The [0.1.2 trial](../device-tests/c1-journal.md#sub0-readiness-012-launch)
returned identical complete traces through both temporary paths after
exit. With continuous dispatch the interval from `sdl-init` to `window`
was 56 ms and from `sdl-quit` to `join` was 12 ms. One matched successful
status exchange agreed with the reader's result 0. SAM recorded normal
exit 0. A duplicate-name message still appeared. It cannot alone diagnose
registration failure or a stall. This run supports keeping the dispatcher
and leaves the precise cause of the earlier timeout unresolved.

### SUB0 client compatibility

**Verified against saved OLED55C14LB 03.53.45 providers, 2026-12-17.**
The [TV read](../device-tests/c1-journal.md#hdmi-1-sub0-compatibility)
supplied the missing C wrapper. The unchanged ARM32 picture executable
(`788242ec8108`) passed the direct ABI check for 82 imports and 11
dependencies, including all seven C client functions. The wrapper's own
46 required imports resolved across seven direct dependencies. Its C++
provider matched `hdmi-resource-client-evidence-20261116-001/resource-client.elf`
(`5f731199a4af`). These checks cover symbols and version bindings.
Loader execution, full transitive dependencies and runtime replies remain
unverified.

In the TV wrapper, create branches on a null ID at `0x2612–0x2614`.
The ID getter returns client storage at `0x1f7c–0x1f80`. TryAcquire
calls the C++ client at `0x2488`, then malloc and strcpy at `0x249c`
and `0x24aa`. This supports the adapter's buffer handling. The
[client replay](#native-sub-scaler-reservation) verified the returned
grant schema offline.

**Window route corrected.** The original picture binary (`788242ec8108`)
used `/setDisplayWindow`. Saved `videooutput.elf` registers
`/display` and `setDisplayWindow` together in `VideoService::init` at
`0x6aa3c` and `0x6aa52`. The saved AV bridge agrees at
`hdmi-av-output-bridge-offline-20261117-001/raw/bridge-constants.json`
line 153 (`a6338d7ad837`). The other six display methods use the root
category at `0x6a5ee–0x6a894`. The replay below dispatched by handler
address. It verified the effect of supplying the fields inside the
handler and could not catch an incorrect URI. The corrected
[session](../../native/phase2-hdmi-sub0/session.cpp#L263) supplies
`display/setDisplayWindow`. The [host case](../../tests/host/hdmi_sub0_test.cpp#L43-L44)
checks the complete `luna://com.webos.service.videooutput/display/setDisplayWindow`
using the same [URI builder](../../native/phase2-hdmi-sub0/session.h)
as the [adapter](../../native/phase2-hdmi-sub0/main.cpp). The corrected
[ARM picture binary](../build.md#hdmi-1-on-sub0) passed its direct ABI
check and remains local.

**Access is split by service.** The [installation comparison](../device-tests/c1-journal.md#hdmi-1-sub0-readiness-installation)
established display group coverage for the installed app ID, including
the corrected path. It found no group overlap for direct media registration,
tryAcquire, release or unregister. That comparison did not cover the
[separate library client](#native-sub-scaler-reservation).
[The reader](#sub0-readiness-startup)
verified only the status read. A disconnected sink can be reported
without demonstrating an available scaler, a grant or write permission.
See the [device gate](../device-tests/current-plan.md#hdmi-1-alone-on-sub0).

### Native SUB scaler reservation

**Verified offline, OLED55C14LB 03.53.45, 2026-12-19.** The picture lab's
request can obtain three units from the saved allocator if messages get
through. [C1 permission metadata](../device-tests/c1-journal.md#sub0-resource-client-permissions)
covers the library's name and methods. **Runtime admission is unknown.**
The 0.1.2 reader omitted this code. Registration 0.1.3 omits acquisition.

**Which caller?** The original SDK adapter
and ARM lab `7b2eef31f766` (SHA-256 prefix, calls at `0x12ffc`,
`0x13024`, `0x1304c`, `0x130c0`) create with a null ID, register
`media`, read the connection ID and call TryAcquire.

1. In C1 `c.elf` (`2eda533b0a2f`), ResourceManagerClientCreate at
   `0x2840` takes the null branch at `0x2612–0x2614` to `0x278a` and
   the default constructor at `0x2794`. CreateWithBusType is separate
   at `0x2a98`. In `resource-client.elf` (`5f731199a4af`) the default
   constructor passes 0 at `0x7f44–0x7f5a`. This matches the
   [parent path](#can-the-wrapper-register-like-the-working-secondary-player).
   The AV presentation client passes 3.
2. Init generates a suffix beginning with an underscore and builds
   `com.webos.rm.client._…` at `0x79c6–0x7ab4`. It builds its own loop
   and connector at `0x7ab8–0x7ae2`. The destination is
   `com.webos.media` (`0x7f02–0x7f40`, `0x7be6–0x7bf4`).
   `ums-connector.elf` (`1ca5aa376e8d`, `0x43be–0x43c4`) forwards 0.
   `ums-connector-impl.elf` (`ade285c32b1e`, `0xbafc–0xbb48`) passes
   that generated name and public=false to LSRegisterPubPriv. The private
   handle at +0x3c feeds LSCallOneReply and LSCall (`0x8920–0x892e`,
   `0xaa28–0xaa36`, `0xd126–0xd14a`). This is distinct from the app's
   display handle.
3. C registration (`0x20c8`) emitted `registerPipeline` with
   `type="media"`, empty appId and reserved=false. After the reply the
   C++ client also sent **subscribe** with the returned ID as mediaId
   (`0x901c`, `0x8b9c`). TryAcquire (`0x2440` → C++ `0xa75c`,
   send at `0x9dae`) used the same ID as connectionId and a string
   containing `[{"resource":"SUB_SCALER","qty":3}]`. The server sent
   `acquireComplete` to the registered sender. The client callback at
   `0x10580` woke the waiter and the C copy matched the completion JSON.

**Replay boundary.** The constructor and connector paths above are static
ARM findings. The guest began with constructed client state. We linked
the saved C and C++ functions, captured outbound requests and supplied
their fields to `media-server.elf` (`1f3a45553139`, register `0x54f64`,
try `0x576c0`, release `0x584a8`, unregister `0x55dfc`) and
`libresource_mgr.so.1.0.0` (`241500b9b1ad`). We delivered registration
and acquisition replies to the saved callbacks. Transport, peer names,
IDs, scheduling, waits and pool state were modeled. No LS2 authorization,
actual subscription delivery, HDMI receiver, display or TV was exercised.

| Private case | Result |
|---|---|
| `idle`, `main` | C returned true, state true, matching ID and one unit each at SUB indices 2, 1, 0. The optional prior MAIN[0] holder stayed intact. Delivered release and unregister restored the prior records. |
| `occupied` | One SUB unit held elsewhere. C returned false, state false, index −1. No partial grant or eviction. The original lab parser accepted the two complete grants, rejected this response and rejected mismatched IDs. |
| `registerLost`, `subscribeLost` | A false registration send still reached a 30 s wait (`0x8fd0–0x8fe6`), longer than the lab's then-current 28 s alarm. A false subscribe return still left registration true. |
| `denied`, `missing` | With a modeled false TryAcquire send, the client reached an untimed condition wait at `0x9e38`. With delivery but no completion, the server already held all three units for the waiting client. These cases stop at the wait. No real permission denial was simulated by LS2. |
| `releaseLost`, `unregisterLost` | Separately returning false from each send still yielded C success. Before unregister, a missed release left all units held. After delivered release, a missed unregister left an empty registration. Process death was outside the replay. |

**Permission evidence.** The [0.1.0 comparison](../device-tests/c1-journal.md#hdmi-1-sub0-readiness-installation)
(`c1-sub0-install-20261217-001/after.cjs:69–88`, `after.json` `58a39a20c605`)
checked the main app ID. The 0/4 finding cannot decide the generated
name's access. An older C1 app's `hdmi-installed-context-20261114-001/prv-role.json`
(`af139d307f03`, lines 5, 14–16) lists `com.webos.rm.client.*` and allows
both directions with `com.webos.media`. That role belongs to **hdmiwindow**.
The C1 `admission-permission-20261112/compat.api.json` (`8d648277fa2f`,
lines 899–900, 942, 948, 951, 1045–1047, 4575) lists the media methods
and reverse callbacks under private, with subscribe also public.
Pinned OSE [client policy](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/files/sysbus/com.webos.rm.client.perm.json#L2-L4)
and [API policy](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/files/sysbus/com.webos.media.api.json#L2-L33)
share the media group. The retail C1 uses a different intersection here.

**Verified metadata for hdmisub 0.1.2.** The [read-only C1 check](../device-tests/c1-journal.md#sub0-resource-client-permissions)
matched the executable and its generated private role (`private-role.json`
lines 3–5, 14–16). The role allows the RM wildcard and both peer directions.
The broad wildcard lookup alone misses the callback rules. The actual
constructor prefixes the suffix with an underscore. Both the `_*` pattern
and a concrete example returned the same rules. In the saved replies
(`media.json`, `callbackPattern.json`, `example.json`, line 1), compare
each exact `api` entry with the other party's `client` set, ignoring
generic `/*` rules and duplicate groups.

| Sender → recipient | Exact paths | API groups | Shared group |
|---|---|---|---|
| Library → media | `/registerPipeline`, `/tryAcquire`, `/release`, `/unregisterPipeline` | media, private | private |
| Library → media | `/subscribe` | media, public, private | private |
| Media → library | `/acquireComplete`, `/policyAction` | tv, private | private |

**Candidate under existing permissions.** No additional grant is indicated
by this comparison. The earlier direct app-ID result still stands. The
metadata cannot establish successful name registration, message delivery,
a grant or cleanup. The later [identity check](#can-the-app-create-its-own-resource-client)
examines a direct implementation of the same client contract.

**Unsafe to test on TV.** The earlier SDK controller
can wait inside synchronous calls and trusts local cleanup booleans.
Bound the waits and verify actual release and removal independently.
A grant alone says nothing about an advancing HDMI source.

**Reproduce offline.** Private folder `build/phase-2/c1-sub0-resource-20261219-001/`.
Run `python -B trial.py CASE` for each case above without overwriting the
original receipts. The runner (`7c255944513c`) reuses the saved registration
fixture (`admit.py`, `3acc5a2933c9`). `python -B verify.py` checks all nine
receipts and input hashes against `verification.json` (SHA-256
`2ac6aec8ff315b0507a8dbced58c40257f9eca6c6f794ba5d1028503e0c0f9cf`).
See `rea-exports.json` for the C entry point and
`python -B inspectpath.py c:2604:22 r:7f44:22 i:bafc:60` for branch checks.
[Host parser and ARM verification](../build.md#native-resource-client-replay).

### Client loss before grant delivery

**Verified offline, OLED55C14LB 03.53.45, 2026-12-19.** With the media
subscription installed, a matching LS2 disconnect reclaimed all three
SUB units before the client received its completion. A fresh ID immediately
obtained indices 2, 1 and 0. MAIN retention and the MAIN-free control both
passed. **Recovery depends on notification.** Registration can succeed
when subscribe fails. After an initial connected status in that case,
disconnect left the grant held through the next request.

We extended the [native replay](#native-sub-scaler-reservation) at the
client watcher and subscription boundaries. The guest stopped the
requesting client inside its condition wait. The server had already
emitted a successful `acquireComplete` for the same ID. We withheld it,
sent no release or unregister, and passed the indicated events to the
saved code. A second manager registration then made a non-preemptive
three-unit request through the server.

| Private case | Events and result |
|---|---|
| `upDisconnect`, `idleDisconnect` | Subscription recorded, connected status, then matching LS2 peer loss. Subscription cancellation removed the ID and freed all three units, with MAIN held and free respectively. |
| `downFirst`, `cancelFirst` | Service down and transport disconnect delivered in either order. The first matching callback reclaimed the grant. The second did not unregister it again. |
| `downNoSub` | False subscribe send, service down as the first status, then disconnect. The service watcher alone reclaimed the grant. |
| `upNoSub` | False subscribe send, connected status, then matching transport disconnect. No remaining status token or subscription. The ID and units stayed present. A fresh request failed with index −1. |
| `noNotice`, `upOnly`, `wrongSender` | No event, connected only, or an unrelated transport peer disappearing. Original grant retained and new request rejected. |

For every recovery, the old manager lookup failed, SUB availability
changed from mask 0 to 7, and the fresh grant returned it to 0.
The queue was empty at each checkpoint. All eight occupied-MAIN cases
kept the same MAIN owner, record, list node and index 0. Write hooks
saw no writes to the MAIN availability mask or watched allocation fields
during loss and reallocation. No policy request was observed. This checks
allocator state for a synthetic MAIN client. It cannot verify HDMI 4 motion.

**Why the order matters.** Addresses below are relative to the saved
ARM providers, with SHA-256 prefixes.

1. `media-server.elf` (`1f3a45553139`) binds the connection ID into a
   watcher before the registration reply (`0x55888–0x558c2`).
   `ums-connector-impl.elf` (`ade285c32b1e`) indexes the callback by
   unique sender and associates it with the service name at
   `0x91ce–0x9406`. The registered status function at `0x8c7c` invokes
   the watcher for disconnected at `0x8d20`. Connected skips that call.
   Both paths cancel the matched status watch at `0x8d30`. A later
   service-down event cannot be assumed after connected.
2. The server binds `subscribe` at `0x24e18–0x24e42` through
   `0x68120` to `stateChangeCommand` at `0x3110c`. Its call at
   `0x3132c` reaches LSSubscriptionAdd through connector `0xadec`.
   The successful fixture emitted `{"subscription":true}` and a separate
   success response matching the requested mediaId. These are server
   observations. The C registration return alone cannot confirm them.
3. Connector `0x856a` installs the cancellation function. Saved
   `libluna-service2.so.3` (`e731f7ab993d`) stores it at `0x16248`,
   adds the subscription at `0x1638c` and processes transport loss via
   `_LSDisconnectHandler` at `0xfb74`. Catalogue removal at `0x15d7c`
   looks up the unique sender, then calls the cancellation function at
   `0x15978`. Connector `0x8ef4–0x8f4c` invokes and erases the matching
   watcher. This path still works after connected consumed the status watch.
4. Either notification reaches the saved server closure at
   `0x20394 → 0x20244`. It calls manager unregister at `0x2026e` and
   app-life removal at `0x2027a`. In `libresource_mgr.so.1.0.0`
   (`241500b9b1ad`) we observed unregister `0x1c86c`, reset `0x1c290`
   and pool release `0x12680` once before the replacement request.
   The pinned OSE [server](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/server/uMediaserver.cpp#L1568-L1571)
   and [connector](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/ums_connector/UMSConnector_impl.cpp#L711-L744)
   explain the cancellation design. The extra status watch was traced
   in the C1 binary.

**Limits and decision.** The guest modeled transport identities, notification
order, message accessors, GLib containers, locks, logging, call maps,
routing, constructor state, pool setup and waits. It supplied service
status at the captured callback and transport loss at the LS2 handler.
It executed the server, connector, LS2 subscription and allocator paths
with those inputs. Actual process death, bus delivery, timing and other
possible cleanup after the snapshots remain unknown. No TV access,
display connection, firmware change or playback. Do not rely on killing
a client to release SUB. [Require evidence of a matching subscription
before acquisition](../device-tests/current-plan.md#hdmi-1-alone-on-sub0).
Connected-display teardown remains separate.

**Reproduce offline.** Private folder `build/phase-2/c1-sub0-loss-20261219-001/`.
Run `python -B recover.py CASE` with a case above. The runner
(`6e9c063d4b93`) uses the pinned `trial.py` in memory and leaves the
original inputs untouched. `python -B verify.py` checks the saved nine
cases, prior evidence and rebuilt binaries against `verified.json` (SHA-256
`86bad750a3a89029c4c4f86dad809421f4bf1f6963a719bcbb91196344674491`).
See `server-summary.json` for the REA server identity and
`python -B inspectpath.py i:8cf8:40 ls:1596c:10 m:20264:28` for the
two dispatch sites and removal calls.

### Subscription confirmation before acquisition

**Implemented and tested offline, 2026-12-19, OLED55C14LB 03.53.45
reference providers.** The former observer controller
gates its only acquisition on the current registration. A failed check
calls finish once, skips acquisition and display changes and returns
`SubscriptionUnconfirmed`. The original lab returns 76
through normal teardown. An unregister attempt alone cannot establish
removal.

**What the adapter can observe.** The [SDK C interface](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/include/public/ResourceManagerClient_c.h#L34-L59)
offers the ID getter and a policy handler. The C1 wrapper export inventory
(`c1-sub0-resource-20261219-001/rea-exports.json`) exposes no subscription
receipt. The C++ provider calls subscribe at `0x8b9c` and processes replies
internally at `0x11ae0`. The earlier false-send control still returned
successful registration. A second handle's subscription cannot protect
the original sender's [disconnect path](#client-loss-before-grant-delivery).

**Historical observer.** The [archived adapter](../build.md#direct-picture-lab)
keeps the existing library-generated name and handle. Its `subscription-monitor.h`
uses a fresh private pipe and fixed `/usr/bin/ls-monitor --filter=com.webos.media --json`
under the app credentials. It rejects root, sets no-new-privileges, discards
pre-registration input, and stops and reaps its child before acquisition.
The observation window is two seconds, with a three-second child alarm.
The filter may include other media traffic. The app keeps the bounded
trace in memory only, with no external input or raw logging. It rejects
over 64 KiB, over 64 rows, incomplete lines and malformed evidence.
The [earlier monitor](../device-tests/c1-journal.md#sub0-readiness-012-launch)
ran from the development connection. The [in-app check](#registration-only-client)
stopped before resource creation. Visibility, buffering and actual C1
envelope shape remain **unknown**.

The historical matcher requires
a media registration call from the generated client, its returned
connection ID matching the C getter, then a different request token for
subscribe with that media ID. Both replies must match the subscribe token
and reverse the same unique endpoints. Require `subscription:true` first,
then `returnValue:true`, `errorCode:0`, `errorText:"No Error"` and the
same media ID. A single TX/RX pair can represent one message. Conflicts,
repeated directions and duplicate keys in the expected flat messages fail.
The check establishes evidence at that point only. It cannot guarantee
future delivery or that the subscription remains active.

| Saved case | Observed requests after registration |
|---|---|
| `good` | One TryAcquire, SUB indices 2, 1, 0, release and unregister. |
| `missing`, `sendFailed`, `partial`, `negative`, `error` | Zero acquisition calls. Unregister requested once. |
| `wrongID`, `priorToken`, `wrongSender`, `beforeRegistration`, `otherApp` | Zero acquisition calls. Unregister requested once. |

**Replay boundary.** We combined saved request and reply bodies with
synthetic LS2 envelopes. The compiled host controller's decision drove
the saved ARM C client and server replay. The guest delivered unregister,
verified the old ID absent, all three SUB units free, MAIN held by the
prior client and an empty queue in all eleven cases. The negative cases
vary what the observer sees, except `sendFailed` which also models a
failed subscription send. We modeled transport, timing, routes and
watcher removal. The monitor pipe used a local stand-in. No real bus
monitor, TV, display or HDMI was used. [Build and receipts](../build.md#sub0-subscription-confirmation).

**Still unsafe to run the picture lab.** The observation deadline rejects
late evidence after the synchronous call returns. It cannot interrupt a
blocked C call. The outer alarm cannot confirm cleanup. [Qualify observation
and bounded exit without acquisition](../device-tests/current-plan.md#hdmi-1-alone-on-sub0)
before attempting a live grant.

### Registration-only client

**Historical observer build.** See [direct registration](#direct-registration-package)
for the current implementation.

**Verified offline, 2026-12-19, OLED55C14LB 03.53.45 reference firmware.**
[Registration 0.1.3](../build.md#sub0-registration-013) uses the same
app ID, C library, generated client name convention, subscription matcher
and private observer as the picture experiment. The registration target
excludes the display request code,
exported window, acquisition and release. Its five resource imports are
Create, RegisterPipeline, GetConnectionID, UnregisterPipeline and Destroy.

**Why keep observing through cleanup?** The [lost-send case](#native-sub-scaler-reservation)
returned local success without removing the registration. In the retained
`c1-sub0-confirm-20261219-002/linked.py missing` replay, the C wrapper at
`0x1f74` sent `unregisterPipeline` with `connectionId`. The saved server
handler at `0x55dfc` returned the matching `mediaId`, `returnValue:true`,
`errorCode:0` and `errorText:"No Error"`. The record was absent afterwards.
This replay modeled delivery and used no acquisition. The
historical matcher requires the
original subscription evidence before unregister, then a distinct request
token and this successful reply across the reversed unique endpoints.
It rejects a stale ID, wrong token, rejection, missing or duplicate message.
When subscription evidence is incomplete, local cleanup still runs for a
registered handle. The probe cannot certify removal in that case.

**Original bounds and outcomes.**
After focus and fresh OK, observation runs for up to two seconds plus
450 ms for cleanup evidence. The monitor has a three-second alarm. The
app starts with a 22-second alarm, limits progression to 12 seconds and
arms four seconds over the whole client operation including destruction.
It then arms four seconds for result and local teardown. Cancellation
is checked between synchronous calls. An alarm can interrupt cleanup.
The [exclusive file](../../native/phase2-hdmi-sub0/progress.h) holds at most
2 KiB of elapsed times, stage names and numeric codes. No raw messages or
client IDs are recorded by the probe.

| Simulated lifecycle | Expected and observed |
|---|---|
| Matched subscription, removal and local cleanup | 0 |
| Back or no OK | 26, no resource registration |
| Observer denied before creation | 77, no client. This code also covers failed creation. |
| Registration refused | 78, destroy only |
| Silent observer after registration | 76, attempted unregister and destroy |
| Lost removal reply despite local success, or failed destroy | 79, cleanup unconfirmed |
| Registration stuck inside the SDK stub | SIGALRM, last stage `rm-register`, no success claim |

**[Verified on C1, one launch](../device-tests/c1-journal.md#sub0-registration-013-launch).**
The loader reached the UI and OK triggered the observer. The 104 ms
from `observer` to result 77, with no `rm-create`, places the stop before
`ResourceManagerClientCreate`.
The earlier `register` and final `unregister` refer to the app's own LS2
handle. The zero resource flags describe skipped operations. There was
no media-service rejection, grant or outstanding resource client from
this attempt.

**Candidate explanation.** The timing fits the initial 100 ms wait and
an unsuccessful first pipe read (`subscription-monitor.h:40–50`).
The probe did not retain the child exit status, startup error or read
failure category. It cannot distinguish an unavailable executable,
permission failure, early child exit or another observer setup error.
The two-second subscription window never ran to expiry. A longer wait
has no supporting evidence. Runtime registration, subscription replies
and removal remain unknown. [C++ callback results](#can-the-native-client-confirm-its-own-subscription).

### Can the native client confirm its own subscription?

**No supported confirmation path found in the SDK or saved C1 client.**
Offline, OLED55C14LB firmware 03.53.45, 2026-12-19. Registration succeeded
and the ID stayed available even when the subscribe send failed. With both
replies delivered the application saw exactly the same result. Neither
the public policy handler nor the extra status notifications exposed a
subscription receipt. Keep the acquisition guard closed.

**Public interface.** In the installed SDK's `ResourceManagerClient.h`
(SHA-256 prefix `4112d1c30c17`, lines 57–90, 151–166), the getter returns
the connection ID and the handler is for policy actions. The subscription
callback is private and nonvirtual. Compare the pinned OSE
[public declarations](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/include/public/ResourceManagerClient.h#L57-L90)
and [private response handlers](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/include/public/ResourceManagerClient.h#L151-L166).
The [OSE handler](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/resource_manager/ResourceManagerClient.cpp#L159-L183)
simply returns true. The retail implementation parses messages.

**Retail ARM path.** In `resource-client.elf` (`5f731199a4af`), registration
calls subscribe at `0x901c`. The send at `0x8b9c` installs the client's
own callback at `0x14274`, then overwrites the send result at `0x8ba0`.
The replay captured that callback at the send and delivered each message
through it to `subscribeResponse` at `0x11ae0`. The first two key checks
at `0x11be0` and `0x11fd6` look for **subscribed** and **returnValue**.
The [saved server](#client-loss-before-grant-delivery) first sends
`{"subscription":true}`. That different key takes the state parser
at `0x12024` → `getStateData` at `0x11698`. This helper parses the message
supplied to it. It is not a public query for subscription state.
The second reply contains `returnValue`, so the handler reads the absent
`subscribed` at `0x11c00–0x11c18` and exits that branch. No app callback
reports the ID or success. The callback's own return goes to the connector.
Its effect on subsequent real bus delivery is unknown.

| Offline messages supplied after registration | Internal callback returns | App or resource status callbacks |
|---|---|---|
| Both server replies | 1, 0 | 0 |
| First alone, second alone | 1 or 0 respectively | 0 |
| No replies, or subscribe send failed | No callback entry | 0 |
| First plus synthetic rejection, or first plus wrong media ID | 1, 0 in each case | 0 |
| Synthetic `subscribed:true` with `returnValue:true` | 1 | 0 |
| Separate `updateStatus` and `updateResourcesStatus` controls | 1 each | One each at `0x12166` and `0x12214` respectively |

Across all ten cases, no additional waiter woke or resource request was
sent before cleanup. The guest retained the prior MAIN allocation and all
three SUB units stayed free. Delivered unregister removed the empty
registration. The fixture modeled construction, event recipients, transport,
scheduling, logging, service watches and pool setup. It used the real saved
handler and controlled delivery, without running a monitor. This does not
establish which replies a live connector forwards or prove removal after
a lost unregister. [Replay, source objects and hashes](../build.md#native-client-subscription-replay).

**ABI limits.** REA examined 263 dynamic entries and found 121 exports,
also checked against the ELF table. The SDK object needs
`registerPipeline(string)`, while the C1 exports
`registerPipeline(string, const string&, bool)` at `0x8d1c`. The probe's
`unregisterPipeline()` matched. The lower-level SDK `UMSConnector` object
matched five of seven referenced C++ symbols against `ums-connector.elf`
(`1ca5aa376e8d`). Its constructor with an extra app ID and its unsubscribe
symbol were missing. Switching headers or calling private methods would
leave confirmation and compatibility unresolved.

**Alternative tested offline.** Use a single resource client at the LS2 boundary.
The pinned [connector calls](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/ums_connector/UMSConnector_impl.cpp#L370-L462)
use one reply for commands and multiple replies for subscriptions. Nine
LS2 names referenced by an SDK object matched the saved C1 exports. This
is symbol evidence only. The [0.1.2 role comparison](#native-sub-scaler-reservation)
covered the library's generated client. It cannot grant direct media
access to the main app ID or establish admission for a replacement.

### Direct LS2 subscription and removal

**Verified in the ARM replay, OLED55C14LB 03.53.45 reference firmware,
2026-12-19.** One simulated client handle received one registration reply,
two subscription replies and one separate removal reply through the
saved C1 LS2 dispatcher. The server's registration record disappeared.
No observer, C++ resource wrapper, second resource client, acquisition
or TV connection was involved. This tests the callback path after
admission. The [installed 0.1.3 app](../device-tests/c1-journal.md#sub0-registration-013-launch)
does not contain this experiment.

**Message path.** The [ARM fixture](../build.md#direct-ls2-callback-replay)
used one SDK-compiled callback, a separate request context and token
for each operation, and one 500 ms simulated deadline per request.
The media handlers in `media-server.elf` (`1f3a45553139`) ran at
`0x54f64`, `0x3110c` and `0x55dfc`. The client used only the ID from the
first reply. It checked the handle, response token, media service name
and same unique sender, then required the following sequence.

| Request | LS2 call | Evidence in the successful case |
|---|---|---|
| `registerPipeline` | `LSCallOneReply` | Current `connectionId` and a matching new server record |
| `subscribe` | `LSCall` | [Subscription added](#client-loss-before-grant-delivery), then `subscription:true` followed by `returnValue:true`, zero error code, `No Error` and matching `mediaId` on the same token |
| `unregisterPipeline` | `LSCallOneReply` | Successful media reply with the same ID on the removal token. Independent lookup found the record absent. |
| End subscription | `LSCallCancel` | Explicit cancellation after the removal reply. The client call map was empty and a further reply produced no callback. |

**Why two callbacks reach the application.** In `libluna-service2.so.3`
(`e731f7ab993d`), `LSCall` at `0xfe3c` and `LSCallOneReply` at `0xfe5c`
pass different flags to `0xda2c`. The ordinary method path creates the
call at `0xde62` and stores that flag at `0xe432`. For delivered replies,
`_LSHandleReply` at `0x104d0` finds the token through `0xfc18`, translates
the reply at `0xefb0` and parses the payload at `0x13804`. At `0x105ca`
the single-reply flag selects automatic cancellation at `0x10790` before
callback dispatch at `0x105f2`. Changing only subscribe to the single-reply
call gave callback counts **1, 1, 1** instead of **1, 2, 1** despite
delivering exactly the same server replies. The first acknowledgment
alone never passed the check.

**Failure controls.** Exactly one of 29 cases confirmed the full exchange.
The other 28 stopped short of success. All ended with zero local calls
pending. MAIN began and ended free and all three SUB units stayed free.

| Variation | Observed boundary |
|---|---|
| Registration send failed or its reply was lost | No usable ID, so no subscription or unregister. Only the lost reply left a server registration at the snapshot. |
| Subscription send failed, incomplete, duplicate, reordered, malformed, rejected, late or mismatched responses | No valid subscription confirmation. The known registration could still be removed. Starting removal did not extend the earlier deadline. |
| Unregister send failed or the request was withheld | The registration was still present even with an empty client call map. |
| Removal processed, reply withheld, changed, late or misdirected | Record absent in the guest, removal unconfirmed by the app. A reply on the still-live subscription token reached that callback a third time and left the removal callback count at zero. |
| Early cancellation or failed cancellation transport | Early cancellation suppressed both subscription replies. A simulated cancel transport failure yielded false and removed the local call even after both server operations succeeded. |

**Limits.** The fixture supplied an already-created synthetic handle with
no TV identity. It modeled URI parsing, transport and sender metadata,
GLib storage, locks, scheduling, message lifetimes, JSON decoding, request
serialization and service watchers. It executed the saved LS2 call,
dispatch, message access and cancel paths and the compiled ARM callback.
The server snapshot does not test remote delivery of cancellation,
later disconnect recovery or the lifetime of every watcher. The deadline
is a logical check, not a measured bound on real blocking calls. No
permission, physical picture or cleanup after a grant has been verified.
[Physical picture requirements](../device-tests/current-plan.md#hdmi-1-alone-on-sub0).

### Can the app create its own resource client?

**Candidate under the existing role, OLED55C14LB 03.53.45, 2026-12-19.**
The saved role explicitly assigns the resource-client name pattern to
the SUB0 executable. The examined checks use the process role, requested
name and executable. None requires the call to originate in the C++
wrapper. This supports implementing **one fresh resource client** in
that same app. Keep the existing public [display handle](../../native/phase2-hdmi-sub0/main.cpp#L152)
separate. Never borrow a running client's name, reuse a sample, add a
second resource client or change policy.

**Verified client convention.** The pinned OSE [constructor](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/resource_manager/ResourceManagerClient.cpp#L114-L138)
creates a per-instance name, private connector and two callback handlers.
The [generator](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/utils/GenerateUniqueID.h#L45-L65)
uses an underscore followed by alphanumerics ([15 characters total](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/include/public/Logger.h#L55)).
An [OSE test role](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/files/sysbus/com.webos.rm.client.test.role.json.in#L1-L10)
also assigns that family to a regular executable. The [retail constructor
and connector](#native-sub-scaler-reservation) establish the C1 prefix and
private LS2 call. Only the C1 app's own role supplies evidence of permission.

**Verified by static inspection.** Addresses below refer to the saved
[binaries and checks](../build.md#direct-client-identity-check).

1. C1 LS2 `e731f7ab993d` at `0xb88c–0xb89c` passes the service name,
   a null application-ID argument and the bus flag into `_LSRegisterCommon`.
   The local lookup uses the name (`0xb360–0xb390`). A new name takes the
   transport initialization and connect path (`0xb4b8–0xb4bc`,
   `0xb7de–0xb7e2`, `0xb56a–0xb5c4`). Connect requests a name at
   `0x20720` and includes a blocking receive at `0x20746`. Callback
   deadlines alone cannot bound startup.
2. In `ls-hubd` `fe05e830674f`, the no-application-ID path of
   `LSHubIsClientAllowedToRequestName` looks up the active role by PID
   (`0x321b6–0x321be`, `0x3228c–0x3229c`) or resolves the executable on
   a miss (`0x32378–0x323ea`). An existing role still gets a fresh name
   check at `0x322fe`. Allowed names use GLib patterns (`0x23d24–0x23d40`,
   `0x1b8de`). The separate private flag check at `0x3231c` includes
   wildcard handling (`0x245e4–0x245fa`, `0x2454e–0x24556`).
3. Active permissions resolve the service name and executable
   (`0x2b32c–0x2b342`, `0x2b702–0x2b710`). The service lookup includes
   prefix matching and a separate executable comparison (`0x2a728–0x2a830`,
   `0x29adc–0x29b04`). The type parser maps `regular` to 1 and
   `devmode` to 8 (`0x24002–0x24028`). If the active type is the saved
   regular type, required groups follow `0x2b830–0x2b840`. The filter
   at `0x2b4c8` is on the type-8 branch (`0x2b428–0x2b460`). A volatile
   manifest directory alone does not establish the active type.

**Verified against saved files.** The [0.1.2 receipt](../device-tests/c1-journal.md#sub0-resource-client-permissions)
binds the installed reader to its regular private role. In host GLib,
two synthetic instance names each matched only `com.webos.rm.client.*`
in that role and also matched the narrower callback pattern. The display
name matched only its own entry. An unassigned app suffix matched none.
The role allows both directions with `com.webos.media`. Exact group
intersections from the saved concrete and underscore-pattern replies were
`private` for register, subscribe, unregister and both reverse callbacks.
The main app's public client file intersects only subscribe among those
three outbound methods. The resource-client metadata also intersects
the media cancel API on `luna.internal.public`. This cannot confirm
delivery of cancellation or removal of a registration.

**Unknown on TV.** The two IPKs matched their respective saved installed
file hashes. Only title and version differed in `appinfo.json`. Both
use the same ID, executable path and empty `requiredACG`, but the
executables differ. No regenerated 0.1.3 role was captured. Host pattern
tests and disassembly do not exercise live role merging, name admission,
effective groups, trust checks, callbacks or teardown. No LS2 call,
acquisition or TV access occurred. [Physical picture requirements](../device-tests/current-plan.md#hdmi-1-alone-on-sub0).

### Direct registration package

**Verified offline, 2026-12-19, OLED55C14LB 03.53.45 reference firmware.**
[Registration 0.1.4](../build.md#sub0-registration-014) implements the
[single-client exchange](#direct-ls2-subscription-and-removal) in the app.
It preserves the public handle for startup. Only a fresh OK on blue
allows the [private client](../../native/phase2-hdmi-sub0/ls2.h#L46-L73)
to generate a new instance name in the [assigned family](#can-the-app-create-its-own-resource-client).
It checks the returned name and attaches to a separate GLib context
iterated on the SDL thread. There is one attempt and no inbound API,
observer or resource wrapper. No resources are requested.

The [callback](../../native/phase2-hdmi-sub0/ls2.h#L74-L125) checks the
handle, token, deadline, media service name, unique peer and
[payload](../../native/phase2-hdmi-sub0/session.cpp#L204-L220). Only the
validated registration reply supplies the ID. Back during registration
still allows the pending ID reply to arrive for cleanup. A known ID
triggers one removal attempt even after subscription failure if transport
remains available. Keep the subscription until the removal attempt
finishes, then cancel pending calls and close the private handle.
An extra subscription reply during removal invalidates success.

**Trace criteria.** The private exclusive `registration-0.1.4.log`
contains only elapsed milliseconds, stages and numbers. Require in order
`rm-ready 1`, `rm-registered 1`, `rm-replies 2`, `removal 1`,
`subscription 2`, `rm-cancelled 1`, `rm-closed 1`, `result 0`,
`exit-intent 0`, then normal SDL shutdown, join, unregister and
`closed 0`. Verify process exit independently. The final subscription
status includes any errors seen during removal. A zero reply count does
not confirm that the server received nothing.

| Trace value | Meaning |
|---|---|
| Negative call status | −1 send, −2 token, −3 timeout, −4 invalid envelope, −5 sender, −6 payload, −7 interrupted, −8 extra reply, −9 hub error |
| Nonzero result | 26 cancelled, 73 trace, 76 subscription, 77 private startup, 78 registration, 79 unresolved removal, cancellation or disconnect |
| Incomplete exit | 74 failed join, 75 failed handle close. A watchdog termination can leave only the last stage. |

**Bounds and limits.** The [application](../../native/phase2-hdmi-sub0/main.cpp#L290-L300)
starts with a 22 s alarm, a 12 s progression deadline and five seconds
for OK. A four-second alarm covers private startup through close. An
open taking 1 s or more cannot proceed to media registration. Each call
has a 500 ms reply budget. The second four-second alarm covers result
display and public teardown. An alarm can interrupt cleanup. Unknown ID,
lost removal reply or missing close evidence leaves state unresolved.
The [host tests](../../tests/host/hdmi_sub0_registration_test.cpp) used
real GLib dispatch and simulated LS2. The earlier saved-server replay
used a separate callback fixture.

**Verified on the stopped installation.** The [0.1.4 C1 check](../device-tests/c1-journal.md#sub0-registration-014-installation)
matched the executable to its generated regular role. The private role
and app client file are byte-identical to the 0.1.2 baseline. The
manifest points to the same files with version 0.1.4. This verifies
the app's assigned client pattern and peer permissions. The method
intersections above still rely on the earlier bus metadata.

**Verified on C1 in the [single 0.1.4 launch](../device-tests/c1-journal.md#sub0-registration-014-launch).**
The installed app opened its own private handle alongside the public
one, validated a fresh registration ID and received both subscription
replies. The distinct unregister reply matched that ID and peer.
The subscription still had exactly two accepted replies after removal.
Local cancellation and both handle closes succeeded. The app closed at
3,056 ms and the timestamped SAM close reported status 0. When combining
current and rotated logs, check the new events' timestamps and uniqueness
before interpreting their order. The original runner assumed file order.

**Limits.** The TV test establishes the service's removal confirmation
and local cleanup. There was no separate server inventory or remote
cancel acknowledgment. The app neither requested a grant nor received
an inbound `acquireComplete` call. That reverse call is distinct from
the replies already demonstrated. Scaler ownership, release and physical
HDMI presentation remain unknown on TV for this client.

### Direct SUB grant and independent release check

**Verified offline, saved OLED55C14LB 03.53.45 code, 2026-12-19.**
One direct ARM client received all three SUB units and released them
while a separate simulated client held MAIN[0]. The [two replay passes](../build.md#direct-sub-grant-replay)
used 26 cases each. Only the two valid delivery orders passed the entire
exchange. All 127 reads in the second pass agreed with the underlying
records and free masks. There were zero writes to the watched MAIN
mask, allocation list and unit fields. Its owner, record, node and index
were unchanged, the queue stayed empty at checkpoints and there were
no policy requests. This measures allocator isolation. No HDMI receiver,
display connection, media frames or TV were involved.

**What reached the client.** The fixture reused the [direct LS2 exchange](#direct-ls2-subscription-and-removal)
and waited for both subscription replies. It issued one non-evicting
`tryAcquire` for three `SUB_SCALER` units. Two messages matter.

1. In `media-server.elf` (`1f3a45553139`), `0x576c0` enqueues at
   `0x57d12` and sends a simple positive reply at `0x57d18–0x57d1e`.
   The same reply arrived when another holder occupied SUB[2]. That
   case granted nothing and preserved the other holder.
2. The server separately addressed `/acquireComplete` to the registered
   sender. In `libluna-service2.so.3` (`e731f7ab993d`), method dispatch
   at `0xb9e8` parsed the payload, looked up category and method
   (`0xba46–0xba5a`, `0xbb00–0xbb0c`), compared synthetic group masks
   (`0xbb92`) and called the ARM handler at `0xbe18`. Disjoint masks
   prevented callback entry even with all three units already allocated.
   The fixture checked the handle, path, service, unique peer, current ID,
   500 ms logical deadline, true state and exactly one unit at each of
   indices 0, 1 and 2. Completion could arrive before or after the simple
   reply. Neither message alone authorized use of the grant.

**Why release needs an independent read.** Earlier queue replays stubbed
`sendSimpleResponse`. This experiment ran the saved connector formatter
(`ums-connector-impl.elf` `ade285c32b1e`, `0xa604–0xa654`). The release
handler at `0x584a8` calls the manager at `0x5882a`, then loads true at
`0x5882e` and sends the reply at `0x58836`. It returns no unit list.
The [saved inventory handler](#can-an-existing-hdmi-video-child-be-identified-while-it-holds-the-scaler)
at `0x5304c–0x53696` supplied an independent view before unregister
could reclaim remaining units. The fixture matched the exact current
`id` even though the row lacked `currentAppId`.

| Case | Release reply at client | Own SUB indices just before unregister |
|---|---|---|
| All three validated units returned | True | Empty array, row still present |
| Only index 2 returned in the test payload | True | 0 and 1 still held |
| Empty list in the test payload | True | 0, 1 and 2 still held |
| Release processed, reply withheld or misdirected | Unconfirmed | Empty array, row still present |
| Send failed, request lost or modeled rejection | Missing or false | 0, 1 and 2 still held |

Partial and empty lists were offline controls. The rejection injected a
negative reply without running release. In the successful path the
free mask changed from 7 to 0 to 7, and only then did unregister remove
the row. An absent row cannot distinguish explicit release from cleanup
during unregister. A missing or mismatched removal reply still failed
the exchange even when the row was gone.

**Recovery boundaries.** Incomplete subscription prevented the request.
Late, missing, duplicate or wrong-peer completions, mismatched IDs,
duplicate indices and a missing request reply withheld acceptance.
The server could still hold all three units. One delivered unregister
for this registration cleared outstanding units, including after a
failed release. When unregister was lost or omitted, a matched transport
disconnect invoked subscription cancellation at `0x15978`, the server
closure at `0x20244` and manager cleanup at `0x1c86c` and `0x12680`
(`libresource_mgr.so.1.0.0`, `241500b9b1ad`). An unrelated disconnect
left the grant intact. With neither unregister nor server-side loss
delivery, all three remained allocated despite an empty local call map.
Local cancellation transport was modeled and did not itself deliver
a remote cancellation. These results apply before connecting a display.

**Candidate and limits.** The [saved permission replies](../device-tests/c1-journal.md#sub0-resource-client-permissions)
(`media.json`, `example.json`, `callbackPattern.json`, line 1) share
`private` for the exact `/getActivePipelines` method and the client,
and for the reverse `/acquireComplete` call. Actual access is unknown.
The guest supplied pre-bound method tables, transport and identities,
group masks, message storage, JSON extraction and serialization, timing,
pool setup and a missing managed-pipeline lookup. Inventory ran directly
on the saved server. The ARM callback is a separate offline fixture.
The [earlier 0.1.4 app](../device-tests/c1-journal.md#sub0-registration-014-launch)
contains no acquisition or inbound handler. No live scaler grant,
failure recovery, MAIN picture continuity or simultaneous HDMI playback
has been demonstrated by this work.

### SUB0 Resource client verification

**Verified offline, 2026-12-19, OLED55C14LB 03.53.45 reference.**
The [0.1.5 controller](../../native/phase2-hdmi-sub0/ls2.h#L215)
uses the registration exchange proven on the C1 in 0.1.4. One private
client binds only [`/acquireComplete`](../../native/phase2-hdmi-sub0/ls2.h#L45)
and accepts it once, during the request, from the media service and the
same unique sender that registered the current ID. It performs no
operations on behalf of the caller. The callback validates the payload
and records the result for the foreground thread.

The [resource checks](../../native/phase2-hdmi-sub0/session.cpp#L108)
compare each MAIN index and owner against the initial sample. A second
sample must agree before one non-evicting `tryAcquire`. Both require
one empty row for this registration and no other SUB holder. The two
responses can arrive in either order. The completion needs three unique
SUB indices 0, 1, 2 with quantity one each. The inventory independently
needs the same three indices on that ID. A fixed full release then needs
a positive reply and an empty row **before** unregister. A matching
removal reply and subsequent absence are separate checks. No request
can select another resource, ID or quantity from a notification.

**Saved firmware check.** The private `wire.py` used both command bodies
asserted by the [host test](../../tests/host/hdmi_sub0_resource_test.cpp)
with the replay's fresh ID. The [saved media and allocator handlers](#direct-sub-grant-and-independent-release-check)
accepted the encoded arrays, including ascending release order after a
descending grant. Five inventory replies showed empty, empty, held,
empty and absent. The other client's MAIN[0] remained allocated with
zero writes to the watched fields. The host entry path consumed those
re-serialized replies and the grant with a substituted fixture ID. This
tested the new parser against saved service output. The transport,
identity, timing and SDL were modeled. The packaged ARM executable
was ABI-checked in this offline phase. [Build and receipts](../build.md#sub0-resource-015)

**[C1 installation check, 2026-12-20](../device-tests/c1-journal.md#sub0-resource-015-installation).**
The generated role allows the resource name. Both the underscore
pattern and matching example shared `private` on all six exact outbound
paths including inventory, and on the reverse completion path. The app
was stopped throughout the check.

**[Verified on C1 during one 0.1.5 launch](../device-tests/c1-journal.md#sub0-resource-015-launch).**
The fresh direct client received both subscription replies, the request
reply and a matching inbound completion. The [transaction](../../native/phase2-hdmi-sub0/ls2.h#L215)
and [inventory parser](../../native/phase2-hdmi-sub0/session.cpp#L139)
validated empty, empty, all three SUB indices, empty and absent on the
current ID. The fourth sample preceded unregister. This independently
distinguishes explicit release from reclamation during unregister.
The MAIN index-to-owner map compared equal at all five reads. The
receipt omits the map and delivery order of the two grant messages.
It cannot establish that MAIN was free, that HDMI 4 held MAIN, or that
ownership remained continuous between reads.

**Recovery limits.** After a known registration the client attempts
one unregister while connected, even after cancellation, missing
completion, failed inventory or rejected release. It keeps the
subscription until the removal checks finish. Missing release evidence
still fails if unregister later reclaims the units. Disconnect or
failed cleanup remains unresolved. A hard timeout can prevent explicit
cleanup. The [earlier loss replay](#client-loss-before-grant-delivery)
depends on server-side delivery. Device failure recovery, a sustained
grant during display use and physical HDMI operation remain unverified.

### Direct ownership through inset teardown

**Verified offline, OLED55C14LB 03.53.45, 2026-12-20.** The
[picture lab](../build.md#direct-picture-lab) now uses the same direct
resource protocol as [0.1.5 on C1](../device-tests/c1-journal.md#sub0-resource-015-launch).
Only the resource-only package has demonstrated acquisition on the TV.

1. The [private resource client](../../native/phase2-hdmi-sub0/ls2.h#L215-L309)
   keeps one subscription. Two agreeing inventories must also show no
   MAIN owner. The [display session](../../native/phase2-hdmi-sub0/session.cpp#L224-L280)
   requires vacant MAIN and SUB0 and uses the new grant ID as context.
   The [public dispatcher](../../native/phase2-hdmi-sub0/main.cpp#L49-L71)
   checks handle, response token, service and stable sender. There is
   no resource wrapper, observer or AV proxy in this path.
2. The normal replay counted 20 media inventories. Two preceded acquisition.
   Sixteen showed SUB indices 0, 1 and 2 under the same ID through display
   unregister. These included checks around both updates, eight 750 ms
   observation steps and teardown. The SUB0 display checks matched this
   app, context, HDMI and selector 3. No monitored MAIN writes. The
   [original inset geometry](#hdmi-1-on-sub0-with-main-free) and unmute
   request recurred. A separate timed host run measured 6,132 ms from
   the first held inventory to the disconnect response. Sampling cannot
   exclude ownership changes between reads.
3. The app issued the first and only explicit disconnect. The saved
   handler returned true and the lower video layer (VAL) cleared its
   SUB flag. The app requires fresh vacant status after that reply and
   again before display unregister. In `videooutput.elf` (`e3f86a398e68`),
   `VideoService::doUnregister` at `0x6805c` reached the scaler handler
   at `0x3e92c` and mute unregister at `0x34c8c`. The inner numeric
   result was zero at `0x3e9ba`. With modeled translation at `0x682d0`,
   the outer handler removed the client at `0x683f8` and produced Boolean
   success at `0x6848c`.
4. Only after another vacant display read and held inventory did normal
   release run. The two remaining reads showed the same empty registration,
   then no pipelines after media unregister. The [parser](../../native/phase2-hdmi-sub0/session.cpp#L139-L155)
   accepts the saved five-field `pipeline empty` success object only at
   final removal with no baseline MAIN owner. It cannot certify release
   of a still-registered client.

| Injected condition | Observed app decision and replay state |
|---|---|
| Back at first interval or missing connect reply with exact ownership visible | One disconnect and verified cleanup. Exit 26 or 86 respectively. |
| Disconnect never delivered / delivered but reply lost | Exit 85 in both. VAL remained set only for non-delivery. A delayed request was not simulated here. |
| Source reset rejected | Error 20, service inactive, context retained, VAL still set. Exit 85. |
| Display unregister reply missing | VAL clear and client removed in the guest. The app withheld release, exit 85. |
| Media release or removal reply lost | Server cleared the allocation. The app still failed with 83 or 79 respectively. |
| Client lost three seconds into the interval | All units reclaimed on media transport loss while VAL was still set. No app disconnect. |

**Unsafe to test on TV.** On unresolved presentation, [exit 85](../../native/phase2-hdmi-sub0/main.cpp#L317-L325)
skips explicit release, media unregister and subscription cancellation.
It terminates the process. This cannot keep the grant alive after
transport loss. We separately exercised the saved display-side loss
callback in both orders relative to media loss. In
`VideoService::onClientIsDisconnected` (`0x6f728`) the registered context
and SUB0 sink were recovered before `doDisconnect` at `0x6f840`. Execution
continues to unregister at `0x6f85e` without testing that reply.

| State before simulated loss | Display loss first | Media loss first |
|---|---|---|
| Active at three seconds or undelivered disconnect | VAL cleared while all three units were held. | A period with zero units and VAL connected preceded display cleanup. |
| Rejected source reset | Error 68, successful unregister, VAL still connected when SUB freed. | SUB freed first. Same final residual connection. |
| Disconnect succeeded but reply lost | Error 68, successful unregister, VAL already clear. | Same final state. |

Thus 68 and successful removal cannot distinguish the two lower states.
The [old wrapper shutdown](#who-owns-the-first-inset-disconnect) is absent.
A service-side loss handler can still attempt another disconnect.
Never use a blind retry or reconnect to clear this ambiguity.

**Limits and evidence.** The [private runners and receipts](../build.md#direct-picture-lab)
combine saved media and display handlers with synthetic transport. Host
request bodies use one ID mapped to `pane1` and the fixture's short app
label. The timed adapter consumes replay inventories and projected sink
status. Both update replies, mute dispatch and processor returns are
modeled. The loss test stepped the callback to its call sites and ran
the two handlers separately with captured fields. It forced delivery
and order. Actual watcher delivery, ordering on process death, HDMI lock
and moving pixels remain unknown. The [lower replay](#sub0-source-and-reset-at-the-processor-mailbox)
below narrows what a successful disconnect proves. No HDMI 4, receiver
open, live bus or device test.

#### SUB reassignment during client loss

**Verified offline, OLED55C14LB 03.53.45, 2026-12-20.** The previous
three-second loss case now includes a second synthetic media client.
Its request for the same three SUB units entered the saved media server
at `0x562b8`. The queue length became one. The original owner held
all three units and the new row was empty. On media peer loss the
[resource queue](#does-the-queue-close-hdmi-1-or-give-it-main-back)
ran `0x2b2a0 → 0x2b2e2 → 0x28590`. The guest emitted a successful
`acquireComplete` for the waiting ID with SUB indices 2, 1, 0. The
new allocation matched and the queue emptied in both orders.

| Simulated order | Old display at the instant of the new grant |
|---|---|
| Media disconnect first | Registered, SUB0 active and VAL connected. The later display callback cleared all three indicators. |
| Display callback first | The original grant remained intact and the second request waited through display disconnect and unregister. All three indicators were clear before the grant changed hands. |

No watched MAIN writes. The [two private reports](../build.md#sub0-buffer-replay)
use the saved service handlers with a synthetic waiting client, transport
and callback order. The new client made no display request. Actual service
ordering, conflicting hardware use and the final buffer read remain
unknown. The [processor replay](#sub0-buffer-use-and-close) is separate.

#### Does SUB0 reject an occupied connection?

**No early rejection in the saved service, OLED55C14LB 03.53.45,
2026-12-20.** Immediately after the [queued grant](#sub-reassignment-during-client-loss)
in each order, the new holder registered a distinct display context
and requested HDMI 1 (port 3) on SUB0 once. Registration succeeded
without changing the original records. The [private replay](../build.md#sub0-admission-replay)
calls the saved service directly to isolate its behavior. MAIN stayed
vacant with no watched writes in both runs.

* **Media loss first.** The previous context still owned SUB0 and VAL
  was connected. In `videooutput.elf` (SHA-256 prefix `e3f86a398e68`),
  `doConnect` found the sink at `0x6fd5c`. Dual video was already on.
  The connected byte at sink offset `0x20` selected the occupied branch
  at `0x6fdc0–0x6fdc6`. The call at `0x702d0` entered
  `doDisconnectVideo` at `0x65314` with that sink. The store at
  `0x65328` wrote zero over zero at offset `0x68`. Execution stopped
  **before** `0x65330` (`strh r5,[r4,#0x20]`). The old halfword was
  1 and the pending value was 0. No watched value changed. No provider
  disconnect (`0x65344`), new selection, mailbox message or connect
  reply followed in this run. The eventual result is unknown.
* **Display loss first.** The old context was gone and VAL was clear.
  The vacant branch reached the provider at `0x6fdea` and sink update
  at `0x6ff30`. The new context owned SUB0, VAL connected and the
  service returned plane 45. The additional simulated mailbox request
  was `0x52 [1,6,1,3,3]`.

**Scope.** The public wrapper at `0x74c34–0x74c5c` passes the request
to `doConnect` at `0x6f930` without a second occupancy check. The
registration wrapper at `0x6a37c` conditionally calls `ClientStatus::add`
then reaches `doRegister` at `0x6a3a2` without checking a watcher result.
The watcher reads `context` at `0x6a1d8` and the sender service name at
`0x6a214`. The status handler matches the service and passes the stored
context to its callback at `0x66cb4–0x66ce2`. The lab uses a public
[display handle](../../native/phase2-hdmi-sub0/main.cpp#L156) and a private
[media handle](../../native/phase2-hdmi-sub0/ls2.h#L107). Registration
alone does not establish delivery or order across those handles.

**MultiView host checks.** [The client](../../native/phase2-hdmi-sub0/session.cpp#L224)
checks vacancy after the grant and again after display registration.
In [two tests](../../tests/host/hdmi_sub0_test.cpp), seeing another
owner at the first check caused no display writes and normal lease
cleanup (86). Persistent occupancy at the second check left registration
as the only display write and cleanup unresolved (85). Neither attempted
connect. A different owner can still appear between status and connect.
Actual callback order, physical release and moving pixels remain unknown.

#### Does reassignment wait for display cleanup?

**No dependency in the saved media loss path, OLED55C14LB 03.53.45,
2026-12-20.** The [instrumented grant replay](../build.md#sub0-loss-callback-order)
stopped at the new grant with the old display client registered, SUB0
active and VAL connected. No display instruction ran during media loss.
There were no watched MAIN writes. The guest supplies private peer loss.
Whether that event arrives first on the C1 remains unknown.

* **Display.** The [public app name](../../native/phase2-hdmi-sub0/main.cpp#L156)
  and [private media name](../../native/phase2-hdmi-sub0/ls2.h#L94)
  have separate [name-based transport lookups](#can-the-app-create-its-own-resource-client).
  In `videooutput.elf` (`e3f86a398e68`), initialization binds the loss
  callback at `0x6acbc–0x6ad1a`. The [registration watcher](#does-sub0-reject-an-occupied-connection)
  passes the sender service name to `LSRegisterServerStatusEx` at
  `0x69db2`. LS2 (`e731f7ab993d`) calls the bus's
  `signal/registerServerStatus` at `0x1084a`. The reply handler reads
  `serviceName` and `connected` at `0xcff4–0xd088`. Connected skips
  cleanup at `0x66c8a` in videooutput. A matching down event can reach
  disconnect and unregister at `0x6f840/0x6f85e`. This leg was traced
  statically. Actual registration and delivery remain unverified.
* **Media.** With the initial connected notification already consumed,
  [private subscription loss](#client-loss-before-grant-delivery) ran
  LS2 `0xfb74 → 0xfbce → 0x15d7c → 0x15978`, connector `ade285c32b1e`
  at `0x8ef4 → 0x8f46` and server `1f3a45553139` at `0x2026e`.
  Manager `241500b9b1ad` ran unregister, reset and pool release at
  `0x1c86c → 0x1c290 → 0x12680`. The server's release callback at
  `0x298c4 → 0x291b4 → 0x294c4` woke the queue at `0x2b2a0`.
  The waiter reentered `0x28590`. The server sent its successful
  three-unit completion at `0x2099e` **before** unregister returned
  to `0x20270` and before app-life removal at `0x2027a`. This captures
  the send to modeled transport. Delivery to a real client is unknown.

**Alternative owners checked.** The display service's own resource
client acquires and releases one `VT_CAPTURE` unit at `0x44af6–0x44b1a`
and `0x43010–0x4302a` (literal `0x7d37c`). The separate
`doOccupySubScaler` skips nonzero window IDs at `0x64a34–0x64a3e`.
Starfish (`344afde92a52`, slots `0x40ec8/0x40ecc`) routes that setting
through V4L2 control `0x982910` at `0x15476–0x1548e/0x1550c–0x15530`.
Kernel `10adace3603b` reads a cached word at `0x66b830–0x66b850`.
The setter can request a window 1 reset at `0x66b884–0x66b8bc`.
Neither path establishes ownership of the three media units. Never
use the setter as a probe. The [AV wrapper](#cleanup-controls) released
its units even after failed display cleanup. Neither candidate protects
the inset on loss. Keep the direct route **unsafe_to_test**.

### Video child ownership on parent loss

**Verified offline, OLED55C14LB 03.53.45, 2026-12-20.** A separate
media peer retained all three units when its parent disappeared.
Losing the child itself freed them with the old SUB0 still connected.
The [two private runs](../build.md#sub0-child-ownership) used the
registration and grant from the wrapper's `parent` control above on a
fresh server with MAIN free. The media server associated child `inset`
with parent `pane1` (owner reply and record +332). Both had separate
synthetic senders and subscriptions. The saved display service registered
`pane1` and connected HDMI selector 3 to SUB0. A third media client
queued for the same three units at server `0x562b8`. It never connected
a display. Neither run wrote the watched MAIN state.

| Branch and observation | SUB units 2, 1, 0 | Display service and VAL |
|---|---|---|
| Both runs before teardown | Child holds all three, waiter queued | Active for pane1 |
| Ordered disconnect replied true | Child still holds all three, waiter queued | Inactive, owner cleared |
| Explicit release then display unregister | Waiter granted all three at release | Remained inactive |
| Parent lost instead | Child's owner field emptied, grant unchanged, waiter queued | Active for pane1 |
| Child then lost | Waiter granted all three during child removal | Still active for pane1 |

The ordered control supplied the [recorded connector requests](#cleanup-controls)
including the original six-entry release at server `0x584a8`. The loss
branch ran the [media loss handler](#does-reassignment-wait-for-display-cleanup)
once per peer. Only child removal reached pool release `0x12680`.
We stopped at the outgoing completion for the waiter. There was no
display-loss dispatch, independent process, app exit, receiver or pixel
data in this fixture. A peer can outlive its parent in the server's
records. The real lifetime of the video child remains **unknown**.

#### Can a stock HDMI close reach the video stop?

**Candidate, static trace only.** These are conditional paths in saved
images (SHA-256 prefixes). The replay above did not join the two services.

1. In DVB `utp-dvb.elf` (`745ff06f5eef`), external open can add a
   service monitor at `0x5628f6`. On service disconnect the monitor looks
   up broadcast IDs at `0x4ff25c` and calls `closeBroadcast` at
   `0x4ff31a`. The `external.` test leads to `TVExternalManager::close`
   at `0x4ff3ec–0x4ff408`. Its nonvirtual path builds a call with
   `pipelineId`, `extinputs` and `close` at `0x5c4e1c/0x5c4e8c/0x5c4ed4`,
   queues it at `0x5c4f5c` and runs the chain at `0x5c5076`.
   Subscription cancellation at `0x564b86` is a different entry point.
2. On the receiving side, `extinput-integration.elf` (`4caec3536b68`)
   calls `HdmiService::_close` at `0x5a46a`. After service lookup and
   the watcher cast (`0x59bf0/0x59c10`), the valid path calls slot
   +0x28 at `0x59f3e` before removing the service at `0x59f4a`.
   In `libextinput-service.so.1.0.0` (`7e497c76c377`) the HDMI watcher
   table at `0xc9a70` resolves this to `Watcher::release`. It can call
   `PipelineBase::unload` on its pipeline at `0x966d2–0x966d6`.
3. In `libgibb-pipeline.so.1.0.0` (`98c22261bab5`), unload enters
   `0x18144` at `0x1898c`. Slot +0x1c at `0x183cc` precedes manager
   unload at `0x18452` on success. For a WatchPipeline the external
   library's entry `0xc8f40` selects `0x692c0`. After element lookup,
   controller slot +0xc at `0x6966e` resolves for HDMI at `0xc8d94`
   to `ElementController::unload`. Its loop and the targeted
   `stopVideoSink` path both call `doStop` with false (`0x60612` and
   `0x61d72`). The started check is at `0x6039c`, base stop at `0x60250`.
4. In `libelement-base.so.1.0.0` (`951ffed42164`), a shared element
   with a false status update skips plug-in stop (`0x18b40–0x18b56`).
   Otherwise slot +0x1c at `0x18b7e` selects `VideoSink::_stop` for
   `video-sink.elf` (`61fcee10303e`, table entry `0x23b34`).
   With a proxy present, `0x911e–0x9126` requests render-ready false.
   The caller discards the result and sets return value zero at `0x913a`.
   This reaches the same AV proxy method as wrapper `0x3abe`, which
   forwards to the connector at proxy `0x5f68`. The ordered control
   explicitly drained the queued disconnect. Stop success alone proves
   neither that drain nor physical buffer retirement.

The direct lab has no UTP open. No evidence connects its app loss to this
monitor. Stock HDMI also lacks a [verified early SUB selector](#can-the-app-select-sub0-directly-on-the-video-child).
Keep the picture route **unsafe_to_test**.

#### Which HDMI pipeline does the service monitor close?

**Verified offline through the unload request, OLED55C14LB 03.53.45,
2026-12-20.** The [monitor replay](../build.md#hdmi-service-monitor-replay)
matched the caller to the correct HDMI watcher and its pipeline.
**Unknown** whether that pipeline's video sink completes display
disconnect before scaler release. `Watcher::release` starts teardown.
Its name does not signify a media grant being returned.

The fixture contained two synthetic external HDMI sessions. The target
was second in session order. The other caller had a distinct session,
pipeline and watcher, with both watchers in the same lookup bucket.
The guest verified both mappings before the close.

| Observation | Result |
|---|---|
| Successful provider replies | The saved open callbacks stored pipeA for sessionZ and pipeB for sessionB. Both session locks cleared at open completion. |
| Monitor for callerA | The connected event produced no close. The disconnected event matched exactly one session, sessionZ. |
| Outgoing player call | HDMI, close, `{"pipelineId":"pipeA"}`. The host transferred the observed payload to the saved HDMI parser. |
| Backend dispatch | The parser and service lookup selected pipeA. Only watcher A entered release before the stop point. |
| Call into pipeline unload | Watcher A supplied its own pipeline pointer, reason `release`, video purpose 32 and pipeA in both the parameter record and JSON. |

**Identity checks.** In DVB `utp-dvb.elf` (`745ff06f5eef`), static
inspection links the open sender at `0x562584–0x56258a` to the manager
argument at `0x56272a–0x562760` and monitor at `0x5628e0–0x5628f6`.
The fresh path stores it at resource +0x40 (`0x5c4122–0x5c4130`).
The replay started with modeled session rows and provider responses.
It ran `onOpen` through the pipeline ID assignment at `0x5c7476–0x5c750e`
and `onOpenDone` through unlock at `0x5c7822`. Monitor add at
`0x4fef4c` requested status for callerA at `0x4fec38`. Both modeled
events entered the registered callback at `0x4fedfc`. On disconnect
`getServiceBroadcastIds` compared +0x40 and appended matching keys
(`0x61b8a6–0x61b8f2`). The caller supplied an empty source filter.
Multiple matching sessions could therefore be considered. The monitor
does not identify a single pane among sessions belonging to one caller.

The [close path above](#can-a-stock-hdmi-close-reach-the-video-stop)
resolved sessionZ through `toTVPlayerId` at `0x5c4dfc`, looking up the
session and its `extinputs` resource at `0x638264/0x63826e`. We observed
the constructed request at `TVPlayer::call` (`0x5d081c`). After modeled
transport, `extinput-integration.elf` (`4caec3536b68`) parsed the ID
at `0x5a320–0x5a334` and passed it to `_close` at `0x5a46a`.
`libextinput-service.so.1.0.0` (`7e497c76c377`) ran the service lookup
at `0x7b05c` and watcher release at `0x96424`. The watcher built the
ID from its own +8 field at `0x96602–0x9661a` and dispatched unload
on its +0x28 pipeline at `0x966d2–0x966d6`. The video purpose follows
the saved HDMI configuration at `0x85bbc/0x85bfa`.

**Stop point.** No video element from a matching load was available.
In `libgibb-pipeline.so.1.0.0` (`98c22261bab5`), `PipelineManager::load`
calls `createElementList` at `0x25434`. For a new purpose it assigns
the element/resource vector at `0x254ac–0x254b8 → 0x25bae–0x25bbe`.
The map is at pipeline +0xf4 (`0x15388`). The getter used by unload
looks up that purpose at `0x19416–0x19438`. The replay stopped at
the unload call before executing GIBB. The saved HDMI 1 capture filter
(`c1-stock-hdmi1-monitor-20261121-001/monitor.cjs`, `906a1e4a1a7a`,
lines 26–35) omitted close, disconnect and release. It cannot supply
the missing order. No real service delivery, sink, MAIN idle state,
SUB grant, pixels or TV behavior were tested. The direct lab has no
monitored external session and remains **unsafe_to_test**.

#### Does GIBB stop the sink it loaded?

**Yes in the partial offline replay, OLED55C14LB 03.53.45, 2026-12-20.**
The [two runs](../build.md#gibb-video-sink-replay) each followed one
factory-created object through the video purpose map and back to stop.
Both stopped at a TV resource manager (TVRM) query with a disconnect
pending. Neither reached a display reply or a media scaler release.
The stock normal window requested **MAIN**. This control establishes
object identity only. SUB0 playback with MAIN idle remains **unknown**.

**Creation and lookup.** Offsets are relative to the saved images
[identified above](#can-a-stock-hdmi-close-reach-the-video-stop).

1. The external service constructed a named WatchPipeline and HDMI
   controller (`0x67ebc`, `0x6821c/0x6823a`, controller table `0xc8d88`).
   GIBB ran `PipelineBase::load` at `0x16510 → 0x15f00`. At the manager
   call (`0x1604a`) the fixture ran only the stock creation and open
   segment (`0x253e2–0x255ca`), then returned modeled manager success.
   The loader continued through `0x16104` and `0x163d2`.
2. The fixture supplied the HDMI `video-sink` name from
   `elementList.json` (`a091e7ab53a4`, `partialElementList`) as the
   sole configuration entry. GIBB called the factory at `0x25434`
   through `0x1eb34 → 0x1ecd6 → 0x1e2f2`. With modeled registry and
   symbol lookup, element base `0x2a944/0x2aa2a` invoked the saved
   plug-in's `createPlugin` at `0x976c` and constructor at `0x9200`.
3. The constructor address for the object matched the pointer in the
   factory result (`0x25438`), the open call (`0x255c0`) and the only
   object returned by GIBB's purpose-32 getter (`0x193f0`) after load.
   GIBB populated the map at pipeline +0xf4 via `0x254ac–0x254b8`
   and `0x25bae–0x25bbe`. The sink table was `0x23b18` and its open
   state was `0x11` with ID `pipeA` at +452. No sink pointer was
   inserted into the map by the fixture.

**Start and stop.** The sink created a proxy for a modeled normal
window (`0xa840 → 0xaf20/0xb07e`). Controller `doStart` at `0x5fb4c`
reached base `0x189b0` and sink `0x992c`. The linked control supplied
only `video-hdmi` and `elementPortHw=3` at the upstream lookup.
The sink read the port at `0x9cc6` and selected MAIN at
`0x9b8e–0x9bae`. Neither control supplied a sink role.

| Upstream information | Start return / status | Ready true then false on the same proxy |
|---|---|---|
| Modeled HDMI 1 | 0 / `0x31` | HDMI, MAIN, pipeA, sourcePort 3 |
| No upstream element | −1 / `0x30` | HDMI, MAIN, pipeA, sourcePort 0 |

The [monitor](#which-hdmi-pipeline-does-the-service-monitor-close)
matched sessionZ to pipeA. The modeled backend watcher referenced the
loaded pipeline. GIBB entered unload at `0x1895c`, passed the state
check at `0x182bc` and dispatched at `0x183cc`. WatchPipeline looked
up the purpose at `0x6964e` and called the HDMI controller at `0x6966e`.
The started check (`0x6039c → 0x5e350–0x5e366`) allowed both statuses.
Base stop (`0x18af8`) and sink stop (`0x8f7c`) received the original
object in each run. **A stop can follow a failed start.**

**Completion remains unknown.** At sink `0x9126` the same AV proxy
(`bcbd9740e258`, `0x5f14/0x5f6c`) accepted ready false. The connector
(`c7cffeb1437f`, `0x1705c`) submitted [disconnect](#firmware-references-and-limits)
at `0x1ce48` to a modeled scheduler. No worker was dispatched.
GIBB continued at `0x18452 → 0x238b0` and called
`PipelineTvrmConnector::getResourceToRelease` at `0x23a72 → 0x29688`.
At `0x29774` the arguments included pipeA, input `0x006` and purpose
`0x20`. We stopped before the reply. This lookup establishes no
ordering between a display acknowledgment and media SUB_SCALER release.

Pipeline input metadata, session associations, transport, registration
and ownership replies were modeled. Neither run acquired a receiver or
scaler, established a display connection, or produced pixels. The
direct lab has no monitored HDMI session. This path supplies no safety
guarantee for the lab on client loss. **Unsafe to test on TV.**

### SUB0 source and reset at the processor mailbox

**Verified offline, OLED55C14LB 03.53.45, 2026-12-20.** With MAIN free,
the saved host driver issued the same HDMI 1 selection with or without
receiver lock. On reset it could report success to the video abstraction
layer (VAL) even when the source reset message never reached the mailbox.
The [app's normal teardown](#direct-ownership-through-inset-teardown)
verifies ordering at the service boundary. It cannot certify processor
completion.

#### HDMI 1 with no prior MAIN select

We combined the [receiver loop](#does-hdmi-1-produce-fresh-timing-for-sub0)
and [O20 selector](#display-and-receiver-checks) in one ARM64 guest.
The ARM Starfish provider (`344afde92a52`, `0x1e89c`, `0x1ea7c`) opened
and reset only SUB0. Window and mode returns were simulated. Source
calls continued through the kernel's own dispatch, queue, mailbox copy
and wake routine. No HDMI input plug-in select, MAIN session or scaler
grant was supplied. Both port activation flags stayed zero.

| Port 3 fixture | Width reads in 28 scans | SUB0 timing after selection | Source request and VAL connect |
|---|---:|---|---|
| Powered with lock and clock | 28 | 1920 × 1080 | `0x52 [1,6,1,3,3]`, success |
| Powered without lock and clock | 0 | 0 × 0 | Identical, success |
| No simulated 5 V | 0 | 0 × 0 | Identical, success |

Selection followed scan 26. The poll followed scan 28. No monitored
receiver-row reads occurred during either source operation. The periodic
poll reads those rows separately. No writes reached the watched MAIN
descriptor, port or type records. The MAIN selector bits stayed at their
initial sentinel. This guest supplies link state. The later
[Home observation](#passive-hdmi-1-timing-on-home) verified fresh timing
with a receiver already allocated. Cold startup remains unknown.

#### Why a successful reset is insufficient

The source-reset portion sent `0x52 [1,0,1,0,0]` and then `0x68 [1,0,0,0,0,0,0,0]`.
The [extended replay](#o20-inset-processing) also covers the preceding mode calls.
The second return overwrites the first. These are processor messages
inside one request. The app issued no retry. Each powered fixture gave
the same results. Faults below were induced in the saved transport,
without substituting the return of `vsc_set_input`.

| Reset condition | 0x52 / 0x68 return | VAL evidence |
|---|---|---|
| Both mailbox waits signaled | 0 / 0 | Success, connected flag clear |
| First message allocation failed | −5 / 0 | Success, flag clear. Only 0x68 reached the mailbox. |
| Second allocation failed | 0 / −5 | Failure, flag set. Only 0x52 reached the mailbox. |
| Both allocations failed or queue full | −5 / −5 | Failure, flag set. Neither reached the mailbox. |
| Deferred dispatch | 0 / 0 | Success, flag clear. Both queued locally. Later delivery untested. |
| First wait expired, next wait signaled | 0 / 0 | Success, flag clear. The second send waited for the occupied mailbox. |
| Final wait expired | 0 / 0 | Success, flag clear while the guest still had 36 bytes pending. |

In every reset case the host descriptor, type and port cleared while
the O20 selector still held 3. Conversely, failing the initial select
allocation returned −5 and VAL stayed disconnected, yet the descriptor
was `[3,3,1]`, the selector was 3 and the locked fixture still returned
1920 × 1080. The caches and timing are insufficient to establish delivery.
Whether 0x68 independently disables the physical output is **unknown**.
The reset tests do not demonstrate a residual picture on hardware.

**Saved `kernel.Image` offsets** (SHA-256 prefix `10adace3603b`)

| Path | Evidence |
|---|---|
| Source | `0x66a0c0 → 0x6407a0 → 0x63f9d0`. Failure logs at `0x66a1c4` then rejoins the descriptor copy at `0x66a0cc`. O20 mapping and type/port stores at `0x681610–0x681640` precede submission. |
| SUB0 reset | `DE_IO_SetWinPortSrc` calls the HAL at `0x64908c`, sends 0x52 at `0x6490b0`, saves its result in w20, branches on source type zero and window 1 at `0x6490b8–0x6490c8`, then sends 0x68 and replaces w20 at `0x64927c–0x649280`. |
| Transport | O20 binding `0x64e64c–0x64e684`. `ipc_hal_write` checks the dispatch flag at `0x64e254`. The deferred path queues at `0x64e384–0x64e3a8`. Immediate `DE_KIPC_SetData` at `0x650358` handles a null allocation at `0x6503c4 → 0x650514`. The full queue branch is `0x64f61c → 0x64f6c4`. |
| Hardware boundary | `VIDEO_CPU_Send2MCU` at `0x64fd60` copies via `0x650024`, wakes via `0x6500a4 → 0x64efa8` and O20 writes at `0x67fe30–0x67fe34`. After a single modeled wait expired, the queue-empty path at `0x64fdcc → 0x64feec → 0x64ff00` returned zero. No real processor response was available. |

**Original candidate, [rejected after tracing the read](#passive-hdmi-1-timing-on-home).** The `hdmi_status` table at
`0xe533a8/0xe533b8` associates `hdmi.p3` with file operations
`0xe57e48`. Open at `0x6fae48` selects `0x6fbca0`, which passes
hardware port 3 through `0x6f7b80`. Above revision 0x249f,
`HDMI21_HAL_Rx_PROC_ExternalInputStatus` calls the same stable timing
getter at `0x752bb4 → 0x741590` and prints `timing_active_w` and
`timing_active_h` at `0x752c28–0x752c4c`. The getter can change receiver
state even when the caller requests only a report.

**Reproduction.** Private folder `build/phase-2/c1-sub0-processor-20261220-001/`.
From that folder `python -B matrix.py --record` created the exclusive
receipt. `python -B matrix.py` reproduced all 19 cases exactly.
`python -B probe.py unlocked first` isolates the masked failure.
SHA-256 prefixes for `probe.py`, `matrix.py`, `results.json`, `slice.py`
and REA `timing-fields.json` are `5d1be7334124`, `680db4f67e3b`,
`3e268c5d67de`, `3c6120577a64` and `0edff75b17e4`. The guest reuses
`rx.py`, `stable.py` and `route.py`. Revision 0x24b0, initialized tables,
RAM-backed registers, lock, clock, allocation, synchronization and wake
completion are modeled. No TV access, app, package or firmware change.

**Regression checks passed.** With
`$lab = 'build/phase-2/c1-sub0-picture-direct-20261220-001'`,
`wsl -d Ubuntu --exec cmake --build "$lab/arm"` and
`wsl -d Ubuntu --exec cmake --build "$lab/host"` succeeded.
`wsl -d Ubuntu --exec ctest --test-dir "$lab/host" --output-on-failure`
passed all four groups. `python -B "$lab/verify.py"` matched the original
44-file manifest. `npm.cmd --offline run test:controls`,
`npm.cmd --offline test`, `npm.cmd --offline run lint` and
`git diff --check` passed.

### Passive HDMI 1 timing on Home

**OLED55C14LB 03.53.45, 2026-12-20. Verified offline** in the saved
`kernel.Image` (SHA-256 prefix `10adace3603b`). [HDMI 1 maps to hardware
port 3](#what-does-the-native-callers-fixed-port-5-select). The two status
files have different handlers. Only the second is suitable for this test.

**Unsafe to test as a passive read — `/proc/lgtv-driver/hdmi_status/hdmi.p3`.**
The first reader above uses `single_open`, `seq_read` and `single_release`.
Filtering stdout cannot prevent code inside its show callback from running.

| Branch | Evidence from the saved code and ARM64 guest |
|---|---|
| PHY | At `0x752b38–48` the arguments include size 0x3fc, zero and one. The pointer at `0x230bb40` dispatches via `0x758ffc` to `0x779478` for the O20B0 fixture (`0x758d9c–a8`, `0x758e98–f58`, `0x758d68`). Zero in w2 skips the optional PHY checks at `0x779560–64`. In the guest five TOP readers sampled 0x10 and 0x90. Port 3 uses +0xa0 → `0x758410 → 0x757c30`, a mapped load at `0x757c6c`. |
| Timing | Operation status and the stable getter run at `0x752b6c/0x752bb4`. Even the ordinary simulated 1080p input wrote the HDR result to receiver +0x72c and advanced +0xe4c (`0x741af0/0x741ccc`). The earlier receiver replay substituted the Dolby check. Here a synthetic matching metadata transition reached `0x741ae4 → 0x73aa90 → 0x73b090 → 0x73a690`. Both this case and ordinary SDR printed 1920 × 1080. Only the transition wrote LINK 0x700 and set the local mute bit at 0x428. |
| Register dispatch | Port 3 +0xa8/+0xb0 bindings at `0x73822c–70` separate the writer (`0x758730 → 0x757f4c`) from the reader (`0x758690 → 0x757eb4`). The mute path calls both at `0x7627b8/0x7627d4`. This is a modeled state transition. There was no physical mute test. |
| Rest of report | Packet getters at `0x752d08/0x752e60/0x752fec/0x753070`, variable refresh at `0x753418` and eight indirect LINK reads at `0x7537cc–848` run beyond the timing fields. The packet getter can also call the HDR setter when +0x103c is nonzero (`0x756d48 → 0x756f38`). The demonstrated stores already disqualify this reader. |

**Qualified for a bounded observation — `/proc/lg/hdmi20/port3/status`
and `isr`.** Directory creation at `0x5ff004–18`, `0x5fede0`,
`0x6fddbc–cc` and `0x6fde2c–44`. Table entries `0xe52de8/0xe52e88`
select `0xe545c0/0xe556a0`. Both use single-open sequence files. Their
write handlers are outside the read path.

- Status open `0x6fb4d8` selects `0x6fd828 → 0x6f8160 → 0x73cb10`.
  This printer directly loads the published dimensions (+0x6dc/+0x6d0,
  `0x73cecc–0x73cf08`, **row 14**) and PHY lock byte (+0xe86,
  `0x73cfa4`). Row 9 uses the pending record. No stable getter or PHY
  status provider. The unlocked control still printed the old size.
- Eight +0xb0 reads at `0x73cbc4–0x73cc44` load SCDC status and
  counters (0x588–0x5a4 on B0). The status check at `0x73d520 → 0x73a428`
  uses the same reader for 0x2f4/0x2b8 when locked. The receiver itself
  samples these banks (`0x74ee38–88`, `0x761880–a4`, `0x7517fc`,
  `0x74fff4–0x750010`). See [LG archive](#what-does-lgs-public-o20-archive-show)
  under `core/hdmi20/hdmi21_engine/`, `hdmi21_rx_snps_scdc.h:75–82,111–204`
  and `hdmi21_rx_snps_hdcp.h:97,142`. No receiver stores, setup or
  write callbacks on this path. The headers do not specify every
  hardware counter's read semantics. No protection fields are exported.
- IRQ open `0x6fb410` selects `0x6fcf90 → 0x6f7ea8 → 0x73d7d0`.
  It prints 177 counters in RAM, starting at +0x89c. The AVI receive
  interrupt increments +0xa50 (#109) and requests packet storage at
  `0x75d3c8–e0`. The change counter (#82) has a separate path at
  `0x75ce68–80`. Increases support receiver activity. A static counter
  may be masked. Neither counts presented frames.

**Verified on C1.** The stable dimensions followed both laptop changes,
lock was set and the AVI receive count increased within each stage.
The [input index mapping](#would-tvrm-displace-the-first-receiver)
is consistent with an existing HDMI 1 allocation during change and
restore. Media input index 0 and receiver hardware port 3 belong to
different numbering schemes. No receiver ownership transfer was tested.

[Reproduction and hashes](../build.md#passive-hdmi-1-timing) ·
[C1 observations](../device-tests/c1-journal.md#hdmi-1-timing-on-home)

### Can window info confirm SUB0 release?

**Insufficient.** Static review of the same C1 kernel identified the
second reset message. The window 1 branch at `0x6490b8–c8` passes ID 1
and 28 zero bytes to command 0x68 at `0x64924c–80`. This matches
`DE_IO_SetWinInfo` at `0x642ed0–f0`. `DE_IO_GetWinInfo` sends 0x69
and requests a 32-byte reply through a second callback
(`0x643104–13c`, copy at `0x64317c/0x6431c8`). The corresponding
[LG O20 header](#what-does-lgs-public-o20-archive-show)
`include/de_kapi.h:289–290,458–459,3060–3069` describes a window ID,
rotation, resize flag and three rectangles. It has no source attachment
field. A cleared rectangle can coexist with a selected source in the
[isolated processor test](#o20-inset-processing). No TV command was issued.

**Candidate for an independent blanking check.** In
`PE_INF_O20_CheckSclInfo`, `0x881330–58` selects `gPE_VCP_DISP_O20`.
At `0x881388–9c` the driver samples +0x204 and stores bits 3 and 7
separately. The same archive's `chip/o20/pe/reg/pe_vcp_reg_o20a0.h:936–944,2115,2198`
labels these W0 and W1 dark enables next to input selectors. The display
block starts at 0x400 and the field is at 0x604. The embedded code below
can swap the two windows. A dark window alone
cannot justify returning the scaler. `PE_INF_O20_GetPathMonitor` at
`0x8806f8` simply returns zero on this build.

### O20 inset processing

**Verified offline on saved OLED55C14LB 03.53.45 artifacts, 2026-12-20.**
The embedded code has a path from the HDMI 1 request to the SUB scaler
decision with MAIN idle. Even a record with no video frames can take
that branch. A separate local mute can still suppress the window.
[Private reproduction and limitations](../build.md#o20-display-processor).

**Image identity is unknown on the running TV.** In kernel `10adace3603b`,
`DE_FW_O20_DownloadFromHead` at `0x6847e0` checks boot options at
`0x68487c–0x684938` for index 0. The table at `0x1883748` and the
alternate symbol give two Xtensa candidates. The VSC loader also has
a file route at `0x66748c → 0x663b70/0x663bbc` for
`/var/firmware/pqefw%d.bin`. Offsets below are relative to each embedded
image unless marked host. All addresses are offline evidence only.

| Embedded image | Kernel offset / length | SHA-256 prefix | Dispatcher / row initialization |
|---|---|---|---|
| A, `gDeFirmwareInDDR_PAK_O20A0` | `0x1b71188 / 0x17d5d8` | `87f5f0cf1733` | `0xb9b1c / 0xbd530–0xbd6e6` |
| B, `gDeFirmwareInDDR_PAK_O20A0_y20` | `0x19ffbc0 / 0x1715c4` | `4a7372e88c52` | `0xacc68 / 0xb4e39–0xb4f92` |

#### From source selection to the scaler

The [host replay](#sub0-source-and-reset-at-the-processor-mailbox) now
includes the mode calls at kernel `0x66a6dc/0x66a6f0`. Sub mode
(`0x63de14 → 0x64a194–1ac`) and multi-window
(`0x63ece8 → 0x6433ec–3f8`) sent 0x5a and 0x0c with value 1 before
0x52 selected `[1,6,1,3,3]`. Both images initialized five rows. Mode-on
encountered a close on the initial unused path. The model stopped after
the tag changes and dispatched the next command separately.

In A/B, `MCU_DE_IO_SetWinPortSrc` at `0xb75c4/0xaad34` reached
`PQE_TOP_Open` at `0xbcf5c/0xb493c`. After header validation and before
hardware setup, the pending SUB row contained `0x01262010`, `0x00111112`
and `0x00020001` at offsets 0, 4 and 0x10. The selected tag is 0x12,
path 1. MAIN stayed disabled. The open slices stopped at
`0xbcfcf/0xb49b1`. No physical open or successful completion is inferred.

**Image A only.** These are separate instruction slices. The test
supplied task entry and event posting, with no scheduler or pixel input.

| Step | Evidence and control |
|---|---|
| Apply pending SUB | `IPP1_TASK` registration at `0x739b2–ca`, manager call at `0x7946c–6f`. From `0x988c`, the pending row at `0x3fffda78` passed through `0x993a → 0x1df1c` into current SUB at `0x3fffcd30`. Both a modeled PIC_END success and three misses at `0xbcae7` reached the header check at `0x99be`. Stop at `0x99c8`. Timing and waits were simulated. |
| Select scaler branch | Resumed at `0x9b78` with that row. Path 1 called `0x91d8` at `0x9b9d`. The store at `0x9203` sets bit 18 at +0x30. Final word `0x41040`. Invoking `TASK_IPP1_PostEvent` directly (`0xa024 → 0x97cc → 0x1ae04`) posted the row to slot 3. The consumer at `0xaa38–67` checked the event, enabled bit, mask `0x1c0000` and header, reaching `0xaa6c`. Omitting configuration, suppressing the post, clearing slot 3 through `0xaf878` or disabling the row led to `0xaa61`. Reading the slot with `0x1af14(3,0)` retained it. A repeated pointer cannot count frames. |
| Clear local mute | `0x794e5 → 0xbdb3c` compares +0x27c and +0x1c bits 16–21 at `0xbdc50–60` before clearing local mute at `0xbdc71`. With only the height field +0x9a set to 1080, the first passing synthetic pair was **16 and 11**. At 15/11 or 16/10 mute stayed 5. With height zero it took 16/41. Calling the actual increment helper `0xa080 → 0x16bbc` 16 times left the other field zero and mute set. These values depend on the fixture. They are neither frame counts observed on TV nor app thresholds. |

The early hand-assembled 0x68 request returned −1 with unset panel limits
at `0xb692d–56`. The follow-up below initializes the limits and uses the
driver's region payload.

#### What clears SUB0 mute with MAIN idle?

**Verified offline, OLED55C14LB 03.53.45, image A, 2026-12-20.**
There are two gates. The last AV mute owner must release the targeted
window in the modeled service. Inside the processor, valid input checks
and repeated IPP1 work then clear a separate local mute. The result is a
candidate display path. It can pass without fresh pixels.
[Reproduction and assumptions](../build.md#sub0-unmute-replay).

**From the app to SUB unblank.** The following stages were replayed
separately. The app replay captured only 0x52 on its original mailbox
path through the two updates. It did not deliver the service call to
the real mute manager.

| Saved stage | Evidence |
|---|---|
| App and display service | [Window requests](../../native/phase2-hdmi-sub0/session.cpp#L261) set 1920 × 1080 progressive 60 Hz and (480, 270, 960, 540). The recorded mask pair went from 16/1 to 0/0. In `videooutput` (`e3f86a398e68`), see `0x34a20` for scaler port 1 registration and `0x34ef2` for the context's `setAvMute` videoMute off request. |
| [AV manager](../device-tests/c1-journal.md#saved-av-mute-manager) | Target parsing at `0x22db4–0x22e04` accepts scaler ports 0/1, copied at `0x26088–8c`. `setAvMute` parses at `0x17162`, checks registration at `0x171c0` and calls `0x21400` at `0x1729c`. Replay starts at `0x21400` with modeled context, target and owners. Actual resource binding and other owners are unknown. |
| Last owner | `0x214be → 0x26248 → 0x263ac → 0x259f4` removed the owner. The port at `0x25a94–9e → 0x2596c` selected SUB at `0x259ac`. At `0x2599e` ioctl `0xc008561c` carried `[0x980923,0]`. Another owner, missing context, absent target or already unmuted state each suppressed the call. A separate port 0 control targeted MAIN only. |
| Host kernel | Passing the SUB control into `0x666788 → 0x666914 → 0x66aea0 → 0x63d99c → 0x6425e0` produced 0x1f `[1,0,8388736,0]`. No watched MAIN writes in the app replay. |

**Timing and region.** The locked receiver fixture reached the periodic
host path at `0x668f3c` and `0x669008–18 → 0x63fdfc → 0x643830 → 0x64397c–88`.
The 100-byte 0x0d payload came from that simulated receiver. In A,
`0xb9e42 → 0xb4bb8 → 0xb4c7a → 0xb43e4` wrote pending dimensions at
`0xb445a/0xb446e`. Separately, host `0x661e18` used full-frame input
and crop, zero rotation and the app rectangle. At `0x661fbc–d0 →
0x6583b0 → 0x65b568` the 32-byte region for `0x40206139` was captured
and supplied as 0x68 per `0x642ee4–f0`. After panel defaults at
`0xbd230–300` supplied 3840 × 2160 bounds, both handlers returned zero.

**The second field is sourceValid.** The diagnostic string at `0x164e2`
names both fields. The following path ran without seeding either count,
directly posting an event or setting the output dark bit in the harness.

| Image A step | Observed branch |
|---|---|
| Wake | Interrupt status bit 1 unmasked at `0x20094–cd`. Pending SUB and rate checks at `0x202a9–0x20312 → 0x1f938` skipped the first pulse. Later 60 Hz pulses posted flag 0x10 to IPP1 at `0x79420`. Completion status bit 12 can post 0x20 at `0x20459–0x204e2`. The wait also checks PIC_END at `0x79334–46 → 0x8a160`. |
| Measure | `0x99da → 0x16040 → 0x14fe8 → 0x14e98` used CVI index 2 from row bits 12–15. Modeled +0xc4 = 3255 yielded 60.00 Hz. At `0x151cd–fb` +0xc8 bits 14/13/12 supplied sync and data enable. Bit 15 was clear. At `0x14d42–60` the measured 480 × 1080 became 1920 × 1080, compared with +8 at `0x14dd9–0x14e95`. See [LG O20 archive](#what-does-lgs-public-o20-archive-show) `chip/o20/pe/reg/pe_cvi_reg_o20a0.h:321–329,580–609` for field names. |
| Validate | After geometry checks at `0x16374–80`, failure clears validity at `0x1645b–69`. HDMI type 6 skips the type 7 timestamp comparison at `0x16479–0x164a1`. Success increments +0x1c bits 16–21 up to 63 at `0x164a1–bd`. Global blank can reset validity through `0x1e4f8–533 → 0x1d3d8 → 0x1d436–457`. |
| Post | Buffer allocation at `0x9e30 → 0x1b8b0 → 0x1bfdd → 0x1b3e8` checks size at `0x1b5b8`. Slot 3 receives the row via `0xa024 → 0x97cc → 0x9821` before `0xa080 → 0x16bbc` increments picCnt at +0x27c. Twelve distinct records had counts 0–11, size 960 × 540 and origin (480, 270) at +0x224/+0x228. |
| Display | At `0x794e5 → 0xbdb3c`, +0x24 bit 13 changes the thresholds (`0xbdbd4–ec`). This fixture required picCnt > 7 and sourceValid > 5 at `0xbdc58–60`. Both reached 8 on pulse 9. Local mute cleared at `0xbdc71`. The display slice `0xa82c → 0xaa38–6c → 0xaac2 → 0x19548` changed modeled W1 at `0xc900c604` from 0x98 to 0x18. SUB reason fell from 13 to zero. MAIN stayed disabled with slot 2 empty and reason 0x309 during display. |

**Controls, 13 pulses each.** All input measurements, interrupts and
buffer space are synthetic. Counts below describe processor work.

| Change | Result |
|---|---|
| Vary the line count or hold measurements fixed | Both cleared on update 8 and ended at 12/12. The line count need not change. |
| Withhold completion interrupt and clear PIC_END | First update reported −54. Mute still cleared on update 8. This rejects unmute as a completion test. |
| Remove sync flags or supply 1280 × 720 against 1080p | Both reached picCnt 12 with validity zero. Stayed dark with reasons 0x8c and 0x76 respectively. |
| Keep global blank or delay unblank until pulse 5 | Persistent blank held local reason 6 and W1 dark. Delayed unblank recovered and ended at 12/11. |
| Omit the buffer pool | Allocation failed with −50. Local mute stayed set despite picCnt 12. |
| Remove sync after pulse 9 | The next update reset validity and restored dark, reason 0x8c. |
| Stop starts after pulse 9 or mask starts throughout | Stopping left the last 8/8 state untouched because neither task nor display slice ran again. Masking prevented any post. Actual hardware timeout behavior remains unknown. |

**Observer screen.** Host `0x668e1c → 0x65a2d0` checks SUB active
geometry. Revision 0x24b0 selects `0xc9014634` at `0x65a484–9c`,
extracts two 13-bit dimensions at `0x65a378–88` and can use stored
values at `0x65a390–b4`. `vsc_notifyactivevideowindow` at
`0x6688d8–0x668998` logs a window ID and two rectangles (format
`0x1377610`). No completion sequence or release acknowledgement there.
The source status cases at `0x683190–0x6833bc` read stored fields or
per-input measurements. None establishes SUB buffer retirement.

#### What distinguishes blanking from removal?

**Two conditional opportunities to close.** In the expanded host trace,
disconnect sent 0x5a and 0x0c with value 0 *before* the 0x52/0x68 pair.
Dropping only the reset 0x52 still produced success. Both earlier
messages reached the simulated mailbox. In A/B the mode-off handlers
at `0xb653c/0xaa038` tested pending +4 bits 12–15 at
`0xb66ac/0xaa18c`. Path 1 called `PQE_TOP_Close(1)` at
`0xb66a6/0xaa183`. Path 0 skipped it. The separate source reset called
close at `0xb7743/0xaae7c`. Each positive slice changed both tags to
0xfe and cleared both enabled bits in a fixture with matching current
and pending headers. Stops at `0xbcc45/0xb4637` precede completion.
The earlier masked error alone cannot establish that SUB remained attached.

| Candidate observation | Why it cannot establish removal |
|---|---|
| Geometry | Isolating 0x68 (`0xb6704/0xaa1e8`) from both closes cleared pending +0x138 while tag 0x12 and enable remained. 0x69 (`0xb6e0c/0xaa57c`) returned identical seeded rectangles before and after the close slices with no intervening display update. |
| Input mux | In `0xe640/0xd994`, tags 0x12 and 0xfe produced 0x20 and 0x43 at modeled `0xc901402c`. With option bit 15 at global +0x34 set, both gave 0x43. |
| Physical dark bits, A | `0x19548` can swap W0/W1 using bit 25 at record +0x10 (`0x197b4–e2`). Selectors and dark bits share `0xc900c604` (`0x13ce4`, `0x94ca4`). SUB alone yielded 0x18 or 0x81 swapped. MAIN alone yielded 0x90. Blank, invalid geometry and null SUB all yielded 0x98 with MAIN absent. |
| Logical SUB mute reason, A | `0x19426–6d` tests blank and geometry before pointer presence. In isolated clear-state fixtures, the upper half of `0xc900d8fc` (`0x19808–1e`) was 0 for enabled SUB, 0x309 for blank even with null SUB, 0x2bc after zero geometry and 0x378 for null SUB alone. A missing event can also leave the consumer without a row. |

Host `0x67f71c–30` and `0x680178–19c` read the reason word. The VSC
thread at `0x666d74/0x666dec–e20` tests for zero. The reviewed status
path (`0x6358c8 → 0x66c460–c7d4`) reads host records at `0x215fba8`.
No qualified passive interface for independent removal was identified.
The picture trial remains **unsafe_to_test**. No TV access in this work.

#### Can window 1 status confirm SUB0 removal?

**No, saved OLED55C14LB 03.53.45 kernel, 2026-12-20.** The
`g_de_win1_status` proc open handler at `0x635828` uses `single_open`
with `print__g_de_win1_status_proc_fops` at `0x636058`. That printer
passes window ID 1 to `_DE_WIN_PrintStatus` at `0x635f30`. Its three
fields are input rectangle, output rectangle and low delay state.
The format strings at `0x1367b28`, `0x1367b70` and `0x1367bb8`
contain no source, attachment or final buffer read. The getters at
`0x642700`, `0x642940` and `0x6463a0` dispatch through the driver's
getter table. The output window can be zero while SUB remains attached
in the [processor control](#what-distinguishes-blanking-from-removal).

**Unsafe as a passive TV read.** Before each getter, the printer calls
`DE_IO_Resume(1)` at `0x635f50`, `0x635f8c` and `0x635fd0`.
The function writes 1 to the driver's resume flag at `0x214c278`
(`0x641e90–0x641ea4`). This disqualifies the proc path under the
[read-only rule](../safety.md#standing-read-only-permission). No TV read
or hardware operation occurred. This printer cannot close the physical
release gap. The source-status debug helper at `0x6395f8–0x639644`
also calls `DE_IO_Resume(1)`. Its lower O20 getter at
`0x683190` reads cached types and ports at `0x18831a8` and `0x2161d30`
for selector 1 (`0x683260–0x68328c`). Selector 4 reads measurements
through the pointer table at `0x2161cf0` (`0x6831c4–0x683248`). This path does not
provide an independent attachment indicator.

#### Can cached VSC status confirm attachment?

**No, saved OLED55C14LB 03.53.45 kernel, 2026-12-20.**
The VSC status printer at `0x6358c8` formats `connect_src` and
`connect_index` at `0x6359a0–0x6359e0` from
`vsc_get_dev_info` at `0x66c460`. Selector 1 reads the source word
at +4 (`0x66c4e0–0x66c4f4`) and selector 2 reads the index byte at
+8 (`0x66c4fc–0x66c510`). Both read fields from the host window record based at
`0x215fba8`. The earlier [source submission replay](#does-sub0-still-query-hdmi-1-after-main-takeover)
found that `vsc_set_input` copies the descriptor at
`0x66a0cc–0x66a0e4` even after failed submission. These fields
describe stored state and cannot certify attachment or final buffer
retirement. The [window status](#can-window-1-status-confirm-sub0-removal)
and [processor dark state](#what-distinguishes-blanking-from-removal)
also failed that criterion. No qualified independent passive
attachment indicator surfaced in this bounded saved-driver review.
No TV read occurred.

#### SUB0 buffer use and close

**Verified offline on OLED55C14LB 03.53.45 image A, 2026-12-20.**
The processor stopped posting SUB events and reset the buffer descriptors
on close. With blanking alone it kept cycling through three addresses
behind a dark window. The [private matrix](../build.md#sub0-buffer-replay)
ran past the previous open, close and display stops. MAIN remained
disabled with no slot 2 event or slot 9 input to the display task.
The running image, actual interrupt timing and physical buffer use are
unknown. No TV access.

**How the inset reaches the display reader.** The same host payloads
now returned through open at `0xbd1fa`. The start interrupt mask was
set on the initial mode change, then cleared by the open path at
`0xbd181 → 0x18f60 → 0x894ed–0x89515`. With modeled input, record
11, bank 1 at `0x3fff2564` received a pool base at `0x1b778`.
IPP1 published slot 3 at `0x1ae3c`.

The display interrupt is separate. At `0x21060–0x210be`, unmasked
status bit 16 and VCP bit 0 led to flag 4 at `0x21141–51`.
`VSD_TASK` took it at `0xac29–69` and with slot 9 empty called
`0xaeb5 → 0xa82c`. With MAIN idle, `0xaa38–0xaa6c` checked slot 3.
`PQE_GSC1_SetAddr` at `0xaa90 → 0x49f8 → 0x473c` selected a read
index and `0x49d5 → 0x12090` wrote the address pair at
`0x12d7e/0x12d8e` and repeated the second address at `0x12d9b`.

| Simulated schedule for twelve input updates | Result |
|---|---|
| Saved field 120, one display pass per update | Mute cleared. Descriptor +0xc/+0x10 ended at 12/1. The three monitored display address words remained zero. |
| Saved field 120, two passes per update | Ended at 12/12. Starting at update 3, the display selected the three pairs in order and repeated. The selected bases matched the descriptor entries at +0x3c/+0x40 with stride 0x28. |
| Field set to 60 in guest memory only, one pass per update | Same address sequence and 12/12. The laptop input stayed at simulated 1080p60 in all cases. |

At `0x488b–0x48aa`, a changed index with a nonzero previous count and
a value above 60 at `0x3ffe2548` can update the remembered index and
skip the read selection at `0x48ca–e5`. The second pass sees the same
index. This explains the different results. Neither the panel schedule
on the C1 nor moving pixel data was measured.

**What close does.** From the two-pass case, the host reset sequence was
mode off (0x5a), multi-window off (0x0c), source reset (0x52), zero
region (0x68). Either close call reached `PQE_TOP_Close(1)` and
returned at `0xbcf5a` in this fixture.

1. `0xbcb83 → 0x18f60 → 0x894ed–0x89515` masked the input start.
   The current and pending tags became 0xfe and both enables cleared.
2. `0xbce24–53` initialized both banks of 11 and bank 1 of 8, 9 and 10.
   `0xba090` cleared counters and allocation fields at `0xba0e9–10a`
   and reset all 13 address pairs to the default `0x60000000` at
   `0xba188–1e4`. The pool base and size remained configured.
3. `0xbce58/5d/62 → 0xaf878` cleared slots 1, 3 and 5, including
   the pointer at `0x3fffb9b4` via `0xaf89d`. The old row still had
   its enable bit. A separately queued start survived the close. Its
   task advanced picCnt to 13 but skipped the post at `0x97e6`.
4. On the next display interrupt the empty slot selected `0xaa61`.
   The dark bit changed at `0x94d01`. With mode off at `0xb6566`,
   `0xaad1 → 0xac828 → 0x80fac` also set OSC1 clock gating bits
   4 and 5 at `0x80ffe/0x81016`. The last programmed address words
   persisted without new writes through three further input pulses.
   No transfer or completion can be inferred from retained addresses.

| Control from the active inset | Observed outcome |
|---|---|
| Blank alone versus blank then close | Both dark with SUB reason 0x309. Only the attached case continued rotating addresses. |
| Omit both close messages but retain 0x0c and 0x68 | Same dark state and reason 0x2bc as full teardown. Allocation, posts and address rotation continued. This models omitted delivery and establishes no rate of occurrence. |
| Omit only 0x52 or only 0x5a | Either remaining close reset the descriptor and stopped posts. Without mode off, OSC1 gating stayed clear. |
| Clear slot 3 alone | The next display went dark, then input processing repopulated it and restored output. |
| Mask the next display interrupt | Descriptor and event cleared while the old display state remained. |
| Clear PIC_END just before close | Both close calls still returned. Neither read the tested PIC_END word at `0xc90141f4`. |

**Host observation limit.** The display CPU interrupt write at
`0xaad4 → 0x1ecb0` occurred for active, blank and closed states.
The conditional `Close srcPath` log at `0xbcf34–55` precedes any
subsequent display work. In kernel `10adace3603b`,
`DE_REG_O20_GetMEMInfo` at `0x6844e8–0x684514` copies 176 bytes
from host storage. The trace writers at `0x6451f8` and `0x67e1f0`
store timestamped strings. Direct calls in `0x630000–0x68ffff`
come from probe, firmware, suspend and resume code, including
`0x663bac` and `0x67f348`. None of these observations confirms
the last physical read for this SUB context. Stop at this boundary.
The [client-loss ordering problem](#direct-ownership-through-inset-teardown)
remains separate. **Unsafe to test on TV.**

### HDMI 1 on SUB0 with MAIN free

**Verified offline on saved OLED55C14LB 03.53.45 code, 2026-12-17.**
We used the [native session](../../native/phase2-hdmi-sub0/session.cpp)
request sequence with the corrected Starfish fixture below. MAIN started
disconnected. The service populated the registered client from the two
update handlers. This time the replay did not write the client dimensions
or window flag directly or call the two scaler callbacks itself.

| Request | Observed result |
|---|---|
| Register, then connect HDMI selector 3 to SUB0 | Plane 45 in the fixture, startup mask `0x12`. |
| `doSetVideoData` at `0x6cce4` | 1920 × 1080 at client +0x88, mask `0x10`. The request uses HDMI, 60 and progressive. |
| `doSetDisplayWindow` at `0x708e0` | Output at client +0x9c became (480, 270, 960, 540). Mask zero. The scaler requested `setAvMute` with video mute off for the inset. |
| Direct disconnect | True in the success fixture. SUB0 disconnected with context `unknown`. No MAIN sink writes across these steps. |

The window uses `fullScreen=false` and `displayOutput` alone.
`VideoRect::parseFromJson` reads `x`, `y`, `width` and `height`
at `0x74f04/2e/4e/70`. The log format abbreviates the last two fields.
The [status builder](#move-hdmi-1-to-sub0-before-opening-hdmi-4)
uses a Boolean connected flag, context and integer source port
(`0x6b7b6–0x6b7d6`, `0x6b912–0x6b92a`). The controller checks both
sinks and the exact app, context, HDMI source and port before updates
and rechecks ownership before its one direct disconnect.

**Limits.** Host-generated messages used synthetic context `pane1` and
the existing fixture's short app name for registration. JSON conversions,
including frame rate and rectangle extraction, were modeled. Region
checks ran with fixture limits. The replay stopped at `0x4dbb4` and
`0x4d30c` inside the callbacks. It did not verify final update replies,
physical geometry, applied mute, unregister or resource release. A separate
host test supplies grants and responses. No live receiver, TV bus, HDMI 4,
access policy change or physical motion was involved.

**SDK only.** In the build SDK's `libresource_mgr_client_c.so.1`,
create handles an absent connection ID at `0x17e8–0x1804`. The ID
getter returns client storage at `0x2330–0x2338`. TryAcquire allocates
the response with malloc at `0x20a0` and copies it at `0x20b8`. The
adapter copies the ID and frees only the returned response.

**Superseded by the [direct client](#direct-ownership-through-inset-teardown).** The original ARM lab
uses the SDK C resource client to register a media pipeline and try for
three SUB units without eviction. No AV proxy wrapper or MAIN switch.
The [earlier manager replay](#can-multiview-hold-a-secondary-scaler-for-an-hdmi-1-inset)
supplied the grant format used by the host test. The [C wrapper is
present](#sub0-client-compatibility). A powered HDMI 1 source may still
need explicit receiver setup. A disconnected MAIN sink does not establish
an unallocated MAIN scaler. On uncertain teardown the controller withholds
explicit release, but process exit can release resources. Recovery remains
unqualified. Only the [readiness package](../build.md#hdmi-1-on-sub0)
was produced.

Local evidence under `build/phase-2/hdmi-sub0-0.1.0/` (SHA-256 prefixes)
includes `trace.txt` (dfa0e3dc33e5), `inset.py` (5d0015346974) and
`inset.json` (a1122c070e30). The runner extends the previous
`visibility.py` (d945489747b5) in memory. Run `python -B inset.py`
in a fresh sibling directory with a copy of the runner and trace.

### Does releasing MAIN suppress SUB0?

**Verified offline, OLED55C14LB 03.53.45, 2026-12-17.** No new
suppression of the separate inset appeared in the replayed paths.
HDMI 1's MAIN disconnect requested video mute for its old context only.
Neither release nor HDMI 4 startup sent a SUB0 mute, window blank or
freeze. An inset that had requested unmute kept its clear state. An
already suppressed inset stayed suppressed. **Physical visibility is
unknown.** The AV mute manager and display processor did not run.

**Correction to earlier fixtures.** The older service guest returned
zero for the provider query and left the component pointer empty.
The saved Starfish VAL virtual slot +0x10 returns **2**. That branch
skips the VAL dual-video setter and runs an adaptive-mode reset and
a scaler disconnect before VAL disconnect. We restored the two separate
Starfish scaler objects and followed the saved virtual calls. The earlier
[cleanup results](#can-the-wrapper-add-and-remove-hdmi-1-while-hdmi-4-keeps-main)
remain specific to their fixtures. This run checked successful removal
on the corrected branch. It did not requalify any failure recovery.

**One continuous display sequence.** We passed the [displaced child's
saved request](#displaced-child-and-resource-manager) to the service
with HDMI 1 on MAIN and a distinct registered client on SUB0, both
selecting HDMI port 3. Client names below are synthetic. Scaler ports
0 and 1 designate windows. They are separate from physical input indices.

| Step | Saved code's output |
|---|---|
| Register and connect `pane1` | Registration requested video mute. Connection associated `pane1` with scaler 1, requested mute and left the SUB0 mute mask at `0x12`. |
| Supply both inset updates | With nonzero dimensions for video data and the first display-window flag set, the mask reached zero. The client requested `setAvMute` with `muteOn=false` for `pane1`. |
| Release `laptop` on MAIN | Reset adaptive mode on window 0 (processor message `0x57`, word 0). Requested video mute for `laptop`, removed its scaler association and sent source reset `0x52 [0,0,0,0,0]`. VAL flags became 0, 1. |
| Connect `ps5` on MAIN | Assigned scaler 0 and sent `0x52 [0,6,0,0,0]`. The new MAIN client requested mute, then unmute on its own updates. VAL flags became 1, 1. |

During release, takeover and the new MAIN updates, write hooks saw
**zero writes** to the inset client, sink, scaler object, VAL connection
flag, kernel VSC window row or monitored display blank and freeze fields.
The adaptive reset also re-entered the O20 setter with the shared last
CVI format. We tested both window indices in that record. Even with
window 1 there, the setter copied the record without sending another
format, blank or freeze message. The effect inside the processor is unknown.

**The inset has its own startup mute.** With other mute reasons inactive,
the video-data callback cleared bit 1 only when both dimensions were
nonzero. The display-window callback cleared bit 4 when its flag was set.
Supplying the two callbacks in either order produced an unmute request
only after the second. Omitting video data or supplying zero width left
`0x02`. Omitting the window update left `0x10`. Omitting both left
`0x12`. Takeover preserved each mask. We supplied the client fields and
called the scaler routines directly for these controls. The later
[single-input prototype](#hdmi-1-on-sub0-with-main-free) reached the same
callbacks through the service. Access on the TV remains **unknown**.

**Detection controls.** A service blank and a separate VAL freeze sent
`0x1f` and `0x53` respectively, with the selected window and on/off value.
We exercised each window independently. Holding both on SUB0 across
takeover preserved both flags until explicit clearance. Rejecting both
processor calls returned service error 20 for blank and −1 for freeze,
yet both sets of cached flags read on. Separately disconnecting `pane1`
after takeover requested mute for `pane1`, wrote the watched inset records
and sent `0x57 [0x10000]` and `0x52 [1,0,1,0,0]`. MAIN stayed connected.
The explicit control calls do not imply that MultiView can issue them.

**Saved image offsets**

| Image and path | Evidence |
|---|---|
| `val-starfish.elf` (`344afde92a52`) | `val_impl` vtable VA `0x407d0`, slot `0x407e8 → 0x15afc`. Video slots `0x40e7c/0x40e98/0x40eb0` resolve to disconnect, blank and setParam. AdaptiveStream dispatch `0x1fae0–0x1fb78 → 0x13ef8` uses control `0x982908`. Blank `0x1e832 → 0x139ec` uses `0x980923`. Freeze `0x13ca0` uses `0x982901`. |
| `videooutput.elf` (`e3f86a398e68`) | Starfish constructor `0x3de48–0x3de66` and getters `0x3db34/0x3db38` separate scalers at +8 and +0xc58. Provider checks `0x652fa–0x652fe`, `0x6fd9c`, `0x6f1de`. Adaptive request `0x6f1e6–0x6f250`, client lookup and scaler dispatch `0x6f3bc–0x6f3fa` or `0x6f4ce–0x6f4d8`. MAIN disconnect requests reason 0 at `0x4f616`, then updates the association at `0x4f65e`. |
| Same service, mute | Registration `0x3e7ee → 0x35092/0x3519a`. Connect `0x42ce2–0x42d68`. Mask +0x890, requested state +0x892 and context +0x894 at `0x3fdc8–0x3ff1e`. AV client builds `updateAvResource` and `setAvMute` at `0x34a20` and `0x34ef2`. Video dimensions +0x88/+0x8a at `0x3ee6c → 0x4dba2–0x4dd1e`. Window flag +1 at `0x3ef42`, checked at `0x4d304` before `0x4d39a`. Blank provider call `0x6eaea`. |
| `kernel.Image` (`10adace3603b`) | Window lookup `0x6667a4–0x6667d0`. Mute `0x666914 → 0x66aea0 → 0x63d99c → 0x6425e0`. Freeze `0x666a00 → 0x66afb8 → 0x641120 → 0x649448`. Adaptive `0x666974 → 0x66b2c8 → 0x641084 → 0x64979c`, then `0x6497b8 → 0x6828d8 → 0x681700`. Source dispatch as in the [selector check](#display-and-receiver-checks). |

**Reproduction and limits.** In ignored `build/phase-2/c1-pip-visibility-20261217-001`
run `python -B visibility.py`. Eight cases passed twice with matching
receipts. SHA-256 prefixes for runner and JSON are `d945489747b5` and
`5913d99596af`. Inputs include `service.py` (`2b3b0d042668`), `route.py`
(`56887257c2c7`), `ordered.json` (`866b79cfbfd6`) and `loss.json`
(`1e154efd6f67`). We modeled initialization, typed JSON fields and
success replies, callback delivery, picture settings, ancillary scaler
operations, mode/window acknowledgments and IPC. The AV traces record
arguments at message construction. No external service received them.
In particular, the guest did not translate an AV mute request into a
kernel blank. The blank and freeze controls entered separately using
simulated per-window descriptors. The receiver loop, policy queue and
app were separate experiments. No TV access, firmware change, app build
or package change. Host checks passed with `npm.cmd --offline run lint`,
`npm.cmd --offline run test:controls`, `npm.cmd --offline test` (outside
the sandbox for the synthetic shell tests) and `git diff --check`.

The [subsequent single-input replay](#hdmi-1-on-sub0-with-main-free)
reached the callbacks through both handlers. The [compatibility check](#sub0-client-compatibility)
found a routing error outside that replay.

### Where does the separate receiver get its index?

**Verified offline on C1 firmware 03.53.45, 2026-11-22.** The central media resource manager writes the assigned index into the successful `acquireComplete` payload for the registered media connection. For HDMI, look for `state: true` and an entry in `resources` with `resource: "VHDMIRX"` and an explicit nonnegative integer `index`. That number identifies a media resource unit. Attribution to an HDMI jack requires a separate identity match.

| Evidence | What the saved C1 code or trace shows |
|---|---|
| Assignment | In `libresource_mgr.so.1.0.0` (SHA-256 prefix `241500b9b1ad`), `ResourceManager::acquire` writes initial state and connection ID at `0x21a80–0x21aae`, calls the resource pool and checks the result at `0x21d6c–0x21d74`, then sets success at `0x22370–0x22390`. On the indexed path it loads the acquired unit's index at `0x22462`, writes it under `index` at `0x22470–0x22472` and appends the entry at `0x224b8`. The common serializer writes `resources` at `0x2201a–0x2201e`. The shortage path also writes an index at `0x21e80`. A separate `no_index` path emits a quantity without an index at `0x2257c–0x225d8`. Either a failed completion or a missing index leaves the assignment unknown. |
| Delivery | In `resource-client.elf` (`5f731199a4af`), `acquireCompleteResponse` reads `state` as a boolean and `connectionId` as a string at `0x10766–0x107ba`, then passes the ID, state and message to the waiting acquisition at `0x107ea–0x10826`. The saved stock HDMI 1 trace shows registration at 63 → 65, the receiver request at 73, and the **media-server-originated** completion at 80. The receiver caller sent another completion at 83 for the same ID. The browser trace has the same directions at 27 and 32. Both projectors kept the resource names and omitted the state and index. [Stock HDMI 1 receipt](../device-tests/c1-journal.md#hdmi-1-selected-with-the-lg-remote) |
| Physical jack | In `tvrm.elf` (`82b6ef471b79`), the conditional slot dump at `0x45f0e–0x45f68` prints the pipeline text and enabled slot. A second conditional diagnostic in `rmc_getAcquireCondition` reads the slot's current client handle, obtains its connection ID and logs both slot and ID at `0x3a890–0x3a8f6`. The caller passes the same slot to the condition check and can use it for acquisition at `0x45a7e–0x45ab8`. The slot dump runs on a separate branch. Whether both diagnostics appear for one HDMI acquisition at the TV's existing log level is **unknown**. |

**What the recordings can establish.** The stock and browser HDMI 1 completions identify the receiver connection. The [later reconnect](../device-tests/c1-journal.md#hdmi-1-reconnect-under-observation) identifies the backend for port 1. These are separate sessions. An older stock HDMI 2 log mentions the receiver on request line 659 and completion-tagged line 761. That projection reached its cap and retained neither a success state nor an index (`c1-stock-hdmi2-log-20261118-001/projection.json`, SHA-256 prefix `eb9b65445162`). None of these receipts establishes either jack's receiver index or release time.

**Candidate port match.** Within one continuously observed slot lifetime, match the accepted backend switch's full pipeline ID to the enabled-slot diagnostic, the same slot's current connection ID to the receiver registration, and that connection to the media server's successful indexed completion. A reused slot, a copied or moved handle, truncated or conflicting IDs, ambiguous overlapping requests, or missing coverage breaks attribution. An indexed completion can still be reported for the media connection alone. Release needs its own evidence.

The indexed assignment also appears in the [pinned upstream resource manager](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/resource_manager/ResourceManager.cpp#L554-L626). To reproduce the C1-specific branches, inspect the saved provider under `build/phase-2/c1-resource-owner-provider-20261118-003/private/` or the local ARM SDK listing `build/phase-2/c1-receiver-completion-acquire-20261122.asm` (SHA-256 prefix `f3db98effc86`).

### Can existing C1 logs establish a continuous slot lifetime?

**Unknown on C1 firmware 03.53.45.** The two diagnostics use the same PmLog context, `TVRMSRV`, at different levels. The saved evidence does not establish its effective level during any HDMI capture. Even at Debug, the pipeline dump covers only the slots visited on a conditional branch. Leave `tvrmSlotCoverage` unset for these runs.

| Observation | Verified in the saved TVRM executable |
|---|---|
| Pipeline and enabled slot | The level-7 **Debug** call prints slot, pipeline text and enabled flag at `0x45f36–0x45f68`. A non-null context at level 6 or lower skips it. A nonzero acquire condition bypasses the scan at `0x45a84–0x45a98`. Simulation also bypasses it at `0x45ee4–0x45eea` and `0x4621c–0x46220`. |
| Slot and current connection | The level-6 **Info** call in `rmc_getAcquireCondition` reads the slot’s handle, gets its connection ID and emits `RMC_PROXY` at `0x3a890–0x3a8f6`. A non-null context at level 5 or lower bypasses the log and still returns the condition at `0x3a87a–0x3a888`, `0x3a8fa–0x3a912`. |
| Handle copy, move and disconnect | The copy and move messages identify the source and destination slots at Info. Each precedes the actual store. The severity checks can skip the message while the operation proceeds. Copy leaves the source handle in place (`0x3ab12–0x3ab90`). Move stores the destination and clears the source (`0x3abc6–0x3ac80`). A shared disconnect can clear one slot without unregistering the connection (`0x39b3a–0x39b4c`, `0x39d4c–0x39d9a`, `0x39c2e`). |
| Slot reset and reuse | The release path passes the slot to `_RM_InitTvPipeline` at `0x4ef64–0x4ef6a`. Its normal path clears the entire 0x828-byte record at `0x4bc08–0x4bc10`. The clear emits no lifetime marker of its own. A subsequent allocation can select a disabled slot at `0x4b85c–0x4b86c`, `0x4a696–0x4a6aa`. Equal slot numbers before and after a gap can therefore describe different lifetimes. |

**Configuration evidence.** Under `build/phase-2/`, the TVRM binary is `hdmi-tvrm-allocator-evidence-20261116-001/tvrm.elf` (SHA-256 prefix `82b6ef471b79`). Its saved listing is `hdmi-tvrm-receiver-trace-20261116-001/raw/allocator.asm` (`1881603be61a`). `GetPmLogContext` resolves the context name at `0x24734–0x24754` (string `0x733c8`). In `admission-runtime-20261111/libPmLogLib.so.3` (`1b6311667b7c`), `PmLogLevelToString` at `0x2088` uses the table at `0x14c80`, whose entries for 6 and 7 name Info and Debug. File offsets `0x3d04`, `0x3d3c` and `0x3d4c` name `/etc/pmlog.d`, `default.conf` and `/var/preferences/pmloglib/overrides.conf`. The reviewed C1 inventory contains neither the corresponding configuration contents nor an effective-level readout.

**Capture evidence.** The stock HDMI 1 monitor selected Luna calls and replies. The separate reconnect monitor also selected bus traffic. Neither sampled internal TVRM log messages. The stock HDMI 2 projection reached its 384-event cap. Its separate rotated-log reader processed 5,262 in-window lines without overflow, but its selectors omitted slot identities and transfers. An omitted record cannot establish that logging was disabled or that a slot stayed unchanged. The relevant selectors are in `c1-stock-hdmi2-log-20261118-001/capture.cjs:31–59` and `c1-stock-hdmi2-focused-log-20261118-001/read-rotated-switch.cjs:37–90` under the same build directory. [HDMI 1 receipts](../device-tests/c1-journal.md#hdmi-1-selected-with-the-lg-remote) · [HDMI 2 observations](../device-tests/c1-journal.md#stock-hdmi-2-switch--read-only-log-capture)

### Offline receiver decoder

**Bounded capture path, host-tested with synthetic transport.** The monitor now calls the stock decoder after both output streams end and SSH closes. In the shell test, a substitute producer returned 17 after writing a valid callback. AWK still produced its normal end marker and exited 0. The independently reported producer status prevented a receipt. Tests also withhold a plausible grant on early EOF, cancellation, a short window or missing transport closure. A completed synthetic capture saved one connection-level grant with the jack unknown. Actual C1 receiver assignment remains unknown. [Monitor acceptance](../../tests/host/stock-hdmi1-monitor.test.cjs) · [Device procedure](c1-receiver-decoder.md#bounded-stock-hdmi-1-monitor)

**Stock HDMI 1 filter replay, verified offline.** The [replay filter](../../scripts/stock-hdmi1-monitor.awk) reproduces the AWK program in `c1-stock-hdmi1-monitor-20261121-001/monitor.cjs:32–45` (monitor SHA-256 prefix `906a1e4a1a7a`). In the synthetic replay, the registration reply at filtered envelope 3 and server callback at 5 produced one redacted grant with receiver index 2 and `port: null`. The client duplicate carried index 0 and added no grant. Changing the server state to false or removing its index left the index unknown even with the successful client copy. The old stock projector’s resource-name list at lines 60–63 had discarded this distinction. The saved TV receipt still has no measured index. [Replay procedure](c1-receiver-decoder.md#stock-hdmi-1-filter-replay) · [Host acceptance tests](../../tests/host/hdmi-receiver-decoder.test.cjs)

**Verified with synthetic C1 media traffic.** A callback from the media server to the registering client, carrying the returned connection ID, `state: true` and one indexed `VHDMIRX`, establishes a grant for that connection. In the host fixture, index 0 maps to HDMI 1 through the full backend pipeline ID and the current connection in enabled slot 5. With a gap, slot reuse or an ambiguous handle, the same fixture reports index 0 with the jack unknown. The client-originated callback adds no grant. The public report refers to the registration by reply line. [Decoder tests](../../tests/host/hdmi-receiver-decoder.test.cjs) · [Normalized slot evidence](c1-receiver-decoder.md#offline-receiver-decoder)

**HDMI 1 controls checked separately.** The stock server callback at event 80 matches registration reply 65. In the browser run the corresponding events are 27 and 19. Both summaries retained resource names and omitted success state and index. The reconnect receipt retains only the [superseded decoder verdict](#two-hdmi-receivers-in-the-c1-allocator) at lines 17 → 19. Each receipt leaves the actual receiver index and release time unknown. [Capture references and digest prefixes](#what-can-a-passive-trace-attribute-to-an-hdmi-port) · [Reconnect receipt](../device-tests/c1-journal.md#hdmi-1-reconnect-under-observation)

**Host-tested with synthetic traffic.** In the interleaved fixture, HDMI 4 received allocator index 1 and HDMI 1 received index 0. Both callers used token 70. HDMI 1's reply arrived first. Its release acknowledgment at line 12 (1,100 ms on the synthetic clock) points back to its allocation at line 6. The decoder also handles missing or contradictory replies, unrelated sessions, port rebinding, and release calls nested in a close. It emits no pipeline or endpoint IDs. [Acceptance cases](../../tests/host/hdmi-receiver-decoder.test.cjs) · [Input and output](c1-receiver-decoder.md#hdmi-pair-handoff)

**Earlier ownership captures.** The saved browser and stock HDMI 1 ownership monitors each retained 24 calls. The combined stock HDMI 2 monitor retained 21. Among these 69 calls there were zero TVRM request or release exchanges. The saved HDMI 4 + HDMI 1 page log has 14 playback and UI events. It cannot supply receiver indices or release acknowledgments. The actual assignments and their lifetimes remain unknown. [Reconnect receipt](../device-tests/c1-journal.md#hdmi-1-reconnect-under-observation) · [Capture references](#what-can-a-passive-trace-attribute-to-an-hdmi-port) · [Pair receipt](../device-tests/c1-journal.md#browser-hdmi-pair--40-second-retry)

## Can the app wait for HDMI 2 to confirm SUB0?

**Unknown on C1 03.53.45.** Fresh port selection creates and starts the
connector in the same request. Once ready, a connector with its default type
requests `MAIN_SCALER`. Deferred window attachment and cached sink replay
give the app no verified way to hold this HDMI 2 connector until its own
`SUB0` update takes effect.

## Does browser load start HDMI scaler preparation?

**Verified in saved C1 code for a fresh, non-autoplay element.** DOM `load()`
opens a logical input session. DOM `play()` drives physical port selection,
which creates and starts the connector in one request. Holding `play()` delays
creation as well as scaler preparation. The browser exposes no verified
interval to apply `SUB0` to the fresh connector before it starts.

## Can HDMI 2 select SUB0 during setup?

### Saved G4 receiver and scaler comparison

**Offline comparison, 2026-11-28.** On the OLED77G4WUA 03.11.20 image,
`libgibb-pipeline.so.1.0.0` (SHA-256 prefix `8007c9f309dc`) calls the TV
resource manager from pipeline load at `0x1f8ba`. The wrapper passes the
pipeline string to `tvrmclient_request_resource` at `0x23e8a–0x23e98` and
converts the returned resource list at `0x23ea6`. The request schema in
`etc/palm/schemas/tvrm/tvrm.api.requestResource.schema:5–12` names the
pipeline, input and purpose. HDMI 2's assigned receiver and whether HDMI 1
retained its receiver are **unknown** from these static inputs.

The G4's `etc/configd/layers/devicename/o24/extinput-service.json:2–4`
declares two video HDMI receivers. The separate media-server inventory in
`etc/umediaserver/umediaserver_resource_config.txt:92–94,284–298` lists
three `VHDMIRX` units and one each of `MAIN_SCALER`, `SUB_SCALER` and
`SUB_SCALER2`. Our OLED55C14LB 03.53.45 also reported two in the
external-input setting. Neither count identifies a grant to a jack.
[C1 configuration receipt](../device-tests/archive/c1-hdmi-collection-2026-11-15-to-17.md#vhdmirx-configuration--passive-qualified-key-reads)

On the G4, stock HDMI 2 opens with its app/window ID and selects port 2.
The connector separately consumes the controller's **current** participants.
If HDMI 2 occupies the secondary slot in a two-app side-by-side layout, the
handler selects type 4 (`libav-connector.so.1.0.0`, `0x34300–0x34302`).
If that type is in place at first preparation, it requests `SUB_SCALER`
(`0x18e9a`). An empty initial list can release readiness at the default type 2
and permit `MAIN_SCALER` (`0x18eac`). A nonempty list that omits HDMI 2
leaves the fresh connector waiting. The requested launch order alone cannot
distinguish these branches. [G4 comparison](prior-art.md#retail-g4-comparison)

The saved C1 stock port-2 trace joins switch 333 to output 395 on `MAIN`.
It cannot attribute request 343 to that port. Accepted owner 595 and request
623 refer to a different pipeline. The separate capped log's receiver
completion omits its state and index. Re-reading these inputs cannot recover
the missing grant or first request. A new comparison needs a continuous
dual-input trace that joins both ports to overlapping receiver grants and
identifies the second connector's role at its first scaler request.
[C1 capture and identity checks](#does-the-stock-hdmi-2-caller-select-sub0-before-its-first-scaler-request) · [Receiver receipts](#where-does-the-separate-receiver-get-its-index)

### Does the stock HDMI 2 caller select SUB0 before its first scaler request?

**Unknown on the C1 running 03.53.45.** The saved stock switch identifies
physical port 2 and its output on `MAIN`. The reviewed callers and captures
do not establish who could apply the secondary type to that port's fresh
video connector before its first scaler request.

| Saved caller or capture | Where the evidence ends |
|---|---|
| Stock InputCommon app | `DisplayVideoModel.qml` maps HDMI 2 to port 2 and passes it to `switchExternalInput` (lines 1293–1302, 1323–1328). Its guide PiP handler returns immediately unless the input type is `TV` (148–158, 185–188). The stock open supplies the app and window IDs (both paths in `ExternalInputService.qml`, lines 61 and 90). Saved as `hdmi-discovery-20261111/route-5.qml` and `route-1.qml`, SHA-256 prefixes `d61ee398fef6` and `2ecc5608daa2`. |
| Native HDMI video sink | Both element configurations create the same kind of video sink (`libextinput-service.so.1.0.0`, `0x40b76–0x40b92`, `0x41686–0x416a2`). The sink creates a proxy, saves it at offset `0x18c` and initializes it (`video-sink.elf`, `61fcee10303e`, `0xaf20`, `0xaf8a`, `0xb07e`). Its start builds a `MAIN` payload, reloads that proxy and sets render-ready (`0x9b8e–0x9bae`, `0x9c1c–0x9c20`). Load and play occur inside one switch (`0x97c22–0x97c4e` in the service library). If the connector still has its initial type 2 when eligible, it selects `MAIN_SCALER` (`libav-connector.so.1`, `c7cffeb1437f`, `0x12094`, `0x12df6–0x12e00`). This predicts the default request. It does not measure the hardware grant. |
| Stock port-2 Luna capture | Backend switch 333 and output connection 395 share a context. Request 343 asks for `MAIN_SCALER`, but its connection lacks a matching registration and accepted owner. The same capture **does** join child registration 591, accepted ownership 595 and scaler request 623 for a different pipeline. The monitor omitted `setSink` from its method filter. See `c1-hdmi2-luna-join-20261118-001/monitor-result.json` (`b18967d046e7`) and adjacent `monitor.cjs:26–42`. |
| Separate stock file captures | In `c1-stock-hdmi2-log-20261118-001/projection.json` (`eb9b65445162`), lines 56 and 111 contain `SUB0` before the HDMI 2 switch records at 495–499. Each retains only a line number, a video-connection tag and the word `SUB0`. Neither identifies a port, caller or child. This projection reached its cap. The separate rotated projection (`c1-stock-hdmi2-focused-log-20261118-001/rotation-projection.json`, `a9ad1107a8a1`) retains a `MAIN_SCALER` request at 719 but no ownership link from that requester to the port-2 switch. Each capture was evaluated independently. |

The HDMI backend also contains the strings `multiview` and `hdmi2`.
`AdapterApplicationManager` references them during construction at
`0x62378` and `0x62402` in `extinput-integration.elf` (`4caec3536b68`).
The adapter subscribes to foreground app changes at `0x6224a`. Its callback
classifies the app ID by substring and gets an integer back
(`0x629b2`, `0x61fc0–0x61fd4`). Those references identify app names.
They provide no connector handle or secondary type assignment.

**What would reopen the route.** A C1 physical-input caller would need to
carry the port-2 binding to its own fresh video child and apply the
secondary type to that child while scaler preparation is still held.
A continuous trace could establish stock ordering if it records the binding,
child registration and accepted owner, applied type, and first scaler request
for that child. An accepted owner alone does not order the cached sink
update against startup. [Ownership and ordering requirements](../device-tests/archive/c1-dual-hdmi-design.md#hdmi-2-first-scaler-request)

### Which C1 logs can identify the HDMI 2 video child?

**Verified in saved OLED55C14LB firmware 03.53.45.** The AV proxy has a
registration log that can carry the element's first pipeline ID and the
registered child ID in the same record. Its availability for a fresh HDMI 2
open is **unknown**. The following addresses are ELF virtual addresses in the
saved images. The identity and timing checks have different limits.

| Stage | Firmware evidence and interpretation |
|---|---|
| Backend creation | In `libextinput-service.so.1.0.0` (`7e497c76c377`), `createService` logs `pipelineId = %s, pService = %p` after inserting the service under its key (`0x7b8b4–0x7b8f4`). An existing service takes a separate return with `service is alread exist` (`0x7b7de–0x7b82e`). The earlier `create service [MODE ...]` message precedes the lookup. Use the insertion message's pipeline ID and the backend port-2 switch. The ATSC logical open still has fresh and boot-adoption branches that return the same reply shape. [Logical open branches](#does-the-port-1-open-reply-establish-a-fresh-session) |
| Video element open | `libelement-base.so.1.0.0` (`951ffed42164`) logs the element name and incoming context at `0x1a404` before checking sharing. The shared branch logs `(%s)%s is blocked by sharing` and returns at `0x1a53a–0x1a54a`. The other branch calls the plug-in at `0x1a55c`. In `video-sink.elf` (`61fcee10303e`), `VideoSink::_open` copies its first pipeline record and logs `pipeline ID %s` at `0x8c38–0x8c5a`. Matching that value to the incoming port-2 context witnesses the video plug-in open for that parent. |
| Parent and child in one record | In `libav-proxy.so.1` (`bcbd9740e258`), each proxy creates its own `avc.proxy` logger. The builder's pipeline ID supplies both the logger UID and the proposed owner (`0x5824–0x5854`, `0x712e–0x7148`). On successful registration it logs `succeed registerPipeline. %s` with the resource client's connection ID (`0x7114–0x712c`, `0x7164–0x717e`). The Info formatter carries lower-case `uid`, `tid` and `msg`; the UID copy is capped at 39 bytes (`0x7d5a–0x7de2`, `0x7f5c–0x7f70`). Match the complete backend ID and confirm the child in the server registration, accepted owner reply and scaler request. An ambiguous prefix or a sibling audio proxy does not identify the video child. |
| Role change | In `libav-connector.so.1` (`c7cffeb1437f`), the normal-window handler emits `current [%d:%s], new [%d:%s]` at `0x19b4e`, **before** the equality check at `0x19b78` and role write at `0x19bd8`. The same-role branch logs `already set sink type` at `0x19e4c`. Both use the same library-global logger whose UID the implementor constructor sets at `0x18f18` (all three resolve to `0x38274`). Overlapping connectors can overwrite this UID. The proxy's own private-command log at `0x6c68` also precedes dispatch. None of these sites emits a child-specific receipt of the role write. |
| First scaler decision | The video prepare path reads the role at `0x12dd0` and `0x12df6`. Type 2 selects `MAIN_SCALER`, type 4 takes the `SUB_SCALER` branch. The output path separately checks for type 4 before writing `SUB0` (`0x13c46–0x13c6e`). With continuous coverage from registration, the server's first `ACQUIRE_REQUEST` for the identified child establishes which scaler it requested. A first `SUB_SCALER` would establish secondary scaler selection at preparation. The branch tests for type 2, so its resource name alone cannot timestamp a type-4 assignment. |

**Saved-log search, 2026-11-28.** A workspace search for `avc.proxy` and
`succeed registerPipeline` in the C1 evidence, including ignored files and
UTF-16 text, found the firmware strings and collector code. It found no raw
runtime registration row. The rotated-file reader projected each match to
fields and looked for `SESSION_ID` on proxy registrations. Its saved
`rotation-projection.json` (SHA-256 prefix `a9ad1107a8a1`) preserves
connection equality within that file. Its sole registration hint has no
parent UID. The following numbers are original log line numbers.

| Same-capture comparison | Verified result |
|---|---|
| Port-2 switch 199/201 → output 360 | The switch pipeline matches the HDMI output context. |
| Registration hint 3664 → request 719 | The connection IDs differ. The earlier `MAIN_SCALER` request matches response 782. |
| Registration hint 3664 → request 3701 → response 3826 | All three carry the same child ID. The first retained scaler request for **this child** asks for `MAIN_SCALER` and its response reports success. The projection contains no accepted owner reply or proxy UID that ties this child to port 2. |

HDMI 2's first scaler request and the order of its type-4 assignment remain
**unknown**. Further replay of this projection cannot recover the dropped
UID. A separate raw copy from the same capture would allow the parent check.
[Capture receipt](../device-tests/c1-journal.md#stock-hdmi-2-switch--read-only-log-capture)

## HDMI 1 ownership and secondary placement

### Could a native helper prepare HDMI 1 for the browser?

**Candidate mechanism, ordering and ownership unknown on C1 03.53.45.**
The native connector can request `SUB_SCALER` and route video to `SUB0`
when its secondary video type is set before its first scaler decision
(`libav-connector.so.1` at `0x12df6` and `0x13c3e–0x13c6e`). Two
possible helper designs face different constraints.

- **Prepare the browser's session.** Browser `load()` saves the logical
  input ID returned by open (`libcbe.so`, `0x328d5f0–0x328d5f4`). On a
  fresh session the HDMI connector is created inside the later port switch,
  which proceeds from load to play in one backend call
  (`libextinput-service.so.1.0.0`, `0x97c22–0x97c4e`). The media server
  can cache a sink for a resource owner and replay it once a child joins.
  The cached command is sent without a completion callback
  (`media-server.elf`, `0x4b9fa–0x4ba04`). A helper would need both the
  resource owner for this browser session and evidence that its HDMI 1
  child applied the selector before requesting a scaler. Neither follows
  from the logical ID or the owner-association reply. Sending a selector
  to an owner with existing children can also reach multiple children.
- **Open HDMI 1 in the helper and hand it to the browser.** The traced
  browser constructs its own open request using its window and consumes the
  returned ID. The saved ATSC UTP implementation has a boot-session
  handoff (`utp-atsc.elf`, `0x5627f0–0x5627f2`, `0x5c4092–0x5c40ee`,
  `0x5c75e4–0x5c75fc`). The reviewed browser request has no field for
  adopting a chosen helper session. Opening the same port twice therefore
  provides no verified transfer of the helper's sink or resource ownership.

The missing evidence is a C1 caller that binds the intended owner and
applies the secondary type before starting that connector. The browser pair
trial observed sequential pictures. This helper assessment used saved
firmware only. [Device result](../device-tests/c1-journal.md#browser-hdmi-pair--40-second-retry)

### Move HDMI 1 to SUB0 before opening HDMI 4

The [later display replay](#can-a-second-display-connection-keep-hdmi-1-on-sub0)
tests a separate path downstream of the child and its scaler request.

**Paused after offline review, 2026-12-15.** On OLED55C14LB firmware
03.53.45, we found no call available to MultiView that moves its playing
HDMI 1 child to `SUB0` and frees MAIN. The [browser pair](../../apps/phase2-hdmi-pair/pair.js#L84)
opens an external video element. The [native control](../../native/phase2-hdmi-picture/session.cpp#L50-L53)
uses UTP open, switch, stop and close. In the [HDMI 1 receipt](#where-does-the-hdmi-video-connector-get-its-owner)
the same video child that requested MAIN had its proposed owner rejected.
The [stock capture](../device-tests/c1-journal.md#hdmi-1-selected-with-the-lg-remote) also showed rejection.
Neither establishes an app-owned handle to the running video connector.

**Working back from the move.** In `libav-connector.so.1` (`c7cffeb1437f`),
the normal-window branch at `0x1a516` comes from `changeSink`, called by
`_setSink` at `0x1d20c`. Both immediate and queued setters lead there
(`0x1d6e4`, `0x1d7a4`). In `libav-proxy.so.1` (`bcbd9740e258`),
`AVProxy::setSink` calls the connector at `0x5ebc`. Its in-library
caller is the private command callback (`0x6c6c–0x6c92`).

| Possible way to reach the running child | What the saved C1 code showed |
|---|---|
| An additional server sender | In `media-server.elf` (`1f3a45553139`), the two identified PC-relative uses of `/privateCommand` at `0x758f0` were the existing setter (`0x49072–0x4907e`, send `0x49170`) and owner replay (`0x4b9dc–0x4b9e4`, send `0x4ba04`). The [direct child ID](#can-the-app-select-sub0-directly-on-the-video-child) and [managed player](#does-the-managed-pipeline-forward-setsink-to-the-hdmi-video-child) delivery failures still apply. |
| A local proxy setter | Among the scanned imports, only Starfish and `libav-proxy-wrapper.so.1` imported `AVProxy::setSink`. Starfish targets its own proxy. The wrapper (`ff0f304e0a26`) records a locally created proxy by handle (`0x4a52`, `0x4ada–0x4b02`). Its setter looks up the handle at `0x3938` before calling the proxy at `0x3974`. The HDMI `video-sink.elf` (`61fcee10303e`) constructs its own proxy without importing this setter. |
| Render mode | The saved SDL library (`d3358bab53`) names `AVProxySetRenderMode`. The wrapper at `0x38b8` and both C++ proxy overloads at `0x6a84` and `0x6aa4` log and return without changing the sink. |

**Nine offline checks.** An isolated ARM guest used a synthetic registered
`avconnector`, modeled connected flags and no managed player row for
the child. It ran the saved client, server and manager routines with
in-memory message delivery. These checks assume the message reached its
handler. They establish no additional [app permissions](../device-tests/c1-journal.md#hdmi-4-secondary-selector-read-only-check).

| Checks | Outcome |
|---|---|
| Four level commands | `upSubLevel(4)`, `downSubLevel(1)` and `resetSubLevel` succeeded. The resource record's level went 0 → 4 → 3 → 0. Only byte +20 changed in the 428 bytes compared. The video role at +60 stayed 2 (MAIN). The missing-ID control returned false. |
| Two server commands | `setProperty` with the secondary JSON and `setWindowId` reached the pipeline manager for the child ID. Both lookups missed and the server returned false. All six commands together produced zero private messages and zero connector requests. |
| Three wrapper lookups | With one synthetic handle registered in one copy of the wrapper, `getAVProxy` (`0x45e0` → `0x3674`) resolved it locally. A second isolated copy missed the same handle. Supplying the child ID as text also missed. |

The level writes in `libresource_mgr.so.1.0.0` (`241500b9b1ad`) at
`0x119d8`, `0x11ba0` and `0x11d40` address tree node +60, equivalent to
**resource record +20**. The video role is on a different object.
The property and window calls at `0x42b02` and `0x49a26` reached
`libums_pipeline_mgr.so.1` (`afb6530e2b08`, `0x181a4`, `0x182d8`,
miss at `0x2454e`).

**Why MAIN release remains unknown.** Static review shows separate video
and surface disconnect calls (`0x19b8c`, `0x19ce2`). With a nonempty
release list the handler calls the resource client at `0x19dde`, then
overwrites the return register at `0x19de2`. Local state cleanup
(`0x19dee–0x19e10`) and the role write (`0x19bd8`) do not verify a
server release. The selector can try to reconnect at `0x1d0ca`.
We stopped at the missing caller without injecting a private callback.
No actual MAIN release, SUB request, rejection during a move, grant or
picture was observed. This leaves dual-HDMI hardware support unknown.

**Reproduction.** From the repo root, run `python -B` on each script under
`build/phase-2/c1-hdmi1-running-move-20261215-001/`. Both reruns matched.
SHA-256 prefixes are listed below.

| Script | Receipt | Coverage |
|---|---|---|
| `audit.py` · `37ef15b5872c` | `audit.json` · `b82003066dcd` | 114 distinct saved little-endian ARM32 images including build outputs, excluding G4 and tool dependencies. Selected imports, literals, direct branches and nearby Thumb PC-relative references. Indirect calls and dynamically built names may be absent from this scan. |
| `replay.py` · `fdbae9a73d41` | `replay.json` · `caf2864856b9` | Four resource-level cases, two pipeline lookups and three handle lookups. No bus, physical source, device connection or live resource grant. |

**Candidate observation for the move.** In the saved C1 `videooutput.elf`,
`VideoService::getStatus` calls `buildStatus` at `0x6c25a`. That builder
calls `buildVideoSinkStatus` at `0x6be28` and `0x6be74`. The sink builder
uses `sink`, `connected` and `context` at `0x6b79a–0x6b7cc`, then
`appId`, `connectedSource` and `connectedSourcePort` on its client path
at `0x6b8c4–0x6b920`. These fields could corroborate the same HDMI 1
session moving from MAIN to SUB0 and MAIN becoming disconnected. The
status is service bookkeeping. It supplies neither a scaler release receipt
nor a resource-manager owner ID for a targeted selector. The evidence here
comes from the saved executable. A live HDMI 1 move remains untested.

### Which resource ID did HDMI 1 propose as its owner?

On C1 firmware 03.53.45 the app's HDMI receiver resource client obtained a
connection ID in its registration reply and used it to request `HDMI_INPUT`
and `VHDMIRX`. The two AV connectors each registered separately. Both proposed
the HDMI backend's video-output context as their parent. That context differed
from the receiver's returned connection ID and matched zero earlier registration
replies in the capture. Both child IDs matched their own callers' registrations.
The server rejected both associations. In a separate **non-HDMI** playback
pipeline observed during the stock capture, the accepted parent matched an
earlier registration whose client requested `VDEC`. Each comparison joins
IDs and call/reply order within one capture.
[HDMI 1 trial](../device-tests/c1-journal.md#browser-hdmi-1-connector-ownership) ·
[Stock comparison](../device-tests/c1-journal.md#stock-hdmi-2-switch--read-only-log-capture)

The saved C1 allocator calls `ResourceManagerClientRegisterPipelineWithApp`
at `0x39914` and `ResourceManagerClientTryAcquire` at `0x3a1ea`. The C1
media server generates a registration ID, passes it to the manager at
`0x5537c` and sends the reply at `0x558c2`. For ownership the C1 server
delegates to its resource manager at `0x4b808`.

**Comparison, G4 firmware 03.11.20.** In the retained
`libresource_mgr.so.1.0.0` (SHA-256
`85cedf79cc5779cf6eedc43469d59cad22ea1edc63c858b040383df2b5132a82`),
`setOwnerPipeline` looks up the supplied owner at `0x1432c` and the child
at `0x1433a` in the same connection table. Each missing-key path returns
false. With both records present, it links them at `0x14344–0x14356` and
returns true. The G4 method occupies virtual offset 68. The C1 wrapper calls
offset 64.

**Verified in the C1 on-disk library.** The collected
`libresource_mgr.so.1.0.0` has SONAME `libresource_mgr.so.1` and SHA-256
`241500b9b1add5101af72865e11ab75f9df75acd86f4178605f9e9e8390505d9`.
Its ResourceManager vtable binds offset 64 to `setOwnerPipeline`. The method
looks up the owner at `0x1209c` and the child at `0x120ac` in the same
connection table. The missing-owner branch at `0x120a4` and missing-child
branch at `0x120b4` have distinct diagnostics and return false. When both
entries exist, it links them at `0x120b6–0x120c8` and returns true at
`0x120cc–0x120da`. The inspected success branch has no HDMI-port or
scaler test.

Both children in the HDMI 1 trace had already registered. Their proposed
owner matched the video-output context and none of the earlier registration
replies captured. The receiver's separate registered ID had already requested
`VHDMIRX` before either association. A missing parent entry is therefore
the best-supported explanation. The live failing branch and loaded-library
identity were not recorded. The receiver ID meets the **observed registration
prerequisite**. Recovering an owner relationship through a supported,
app-scoped caller and moving only the video connector remain **unverified**.

### Where does the HDMI video connector get its owner?

**Verified for the JS probe on C1 03.53.45.** The saved read-only Luna bus
trace covers HDMI 1 from both open calls. webOS rejected the proposed owner
of the same connector that went on to acquire the main scaler. The table
uses call → reply sequence numbers from the 0.1.3 receipt. Each reply
matches the call token and the two endpoints in reverse order.

| Question | Events | Identity check in the saved rows |
|---|---|---|
| Which input opened? | UTP 5 → 11 and backend 7 → 9. Port selection 13 → 204 and 15 → 202. | Each open identifies the pair app and HDMI. At each layer the same caller used its own returned pipeline ID to select port 1. The two IDs differ. Selection began at 15 and its reply arrived after the resource requests. |
| Which connector handled video? | Registration 59 → 61, scaler acquisition 80 → 89, output connection 96 → 101. | The same caller used its returned AV connector ID for the accepted `MAIN_SCALER` request. The accepted HDMI connection on `MAIN` used the backend open's ID as its output context. The receiver had its own registration at 17 → 19 and requested `VHDMIRX` at 21. |
| Did webOS accept that connector's owner? | Ownership 63 → 67. | The registered caller sent the child ID from 61 and proposed the backend ID from 9 as its owner. The reply echoed that child as `mediaId` and returned `false`. No earlier registration reply in this capture returned that proposed parent ID. The other AV connector has a separate rejection at 166 → 170. |

**How to reproduce the read.** In the private directory
`build/phase-2/c1-hdmi1-app-owner-20261118-001/`, read
`monitor-result.json` (`events`, keyed by `sequence` and `replySequence`).
The adjacent `verification.json` records the summary and receipt digest.
The receipt has both stream markers, zero malformed rows and conflicts, and
no reported cap. The as-used `monitor.cjs` builds its `associations` summary
from successful replies only. Use the event rows for rejections.
[Receipt hash and observed laptop picture](../device-tests/c1-journal.md#browser-hdmi-1-connector-ownership)

The saved C1 code explains how that ID reaches the connector. In
`gibb-load.asm`, the load path takes the string at `PipelineBase+96` at
`0x255a2` and passes it to `Element::Base::open` at `0x255c0`. The base
appends it to the element's pipeline records at `0x1a41e–0x1a48c`. On a
fresh open the video sink copies the first record's ID at `0x8c38–0x8c44`
and passes it to the AV proxy builder at `0xae8a–0xaecc`. The proxy saves
the ID at `0x5848–0x5854` and uses it for the ownership request at
`0x712e–0x7148`. A shared element can skip the plugin open and retain its
first parent. The receiver has a separate ID lookup in `tvrm.elf` at
`0x3aad0–0x3aaf0`. Both direct calls to that wrapper in the saved allocator
disassembly are in `TVRMClass::debug_feature` at `0x61816` and `0x61f54`.
Neither call feeds the HDMI video sink.

### Does the stock HDMI caller supply a registered parent?

**Verified in the saved C1 input app.** Both first launch and ordinary open
construct a new request with `inputSourceType` and two options, `appId` and
`windowId`. The caller supplies neither `mediaId` nor `mediaFrontend`. It saves
the `pipelineId` **returned by open**, then uses it to select the physical port.
The nearby code that saves `response.mediaId` belongs to DVR/media playback and
writes a different variable. In the collected `com.webos.app.inputcommon`
sources, see `ExternalInputService.qml:47–64,76–93,163–168` and
`DisplayVideoModel.qml:345,360,495–497,710–717,972–975,1300`
(`hdmi-discovery-20261111/route-1.qml` and `route-5.qml`, SHA-256 prefixes
`2ecc5608daa2` and `d61ee398fef6`).

**Verified in the native open path.** The earlier description of a top-level
backend `mediaId` was incorrect. On a fresh external-input open, the field stays
nested throughout:

| Stage | Evidence on firmware 03.53.45 |
|---|---|
| UTP admission of the field | Both regional handlers read `options.mediaId`. With an empty `mediaFrontend`, they clear the ID for an ordinary window and reject `InitialWindow`. ATSC `utp-atsc.elf` at `0x5625ac–0x5625c0`, `0x56272e–0x5627be`; DVB `utp-dvb.elf` at `0x5624fc–0x562510`, `0x56267e–0x56270e`. |
| Fresh open versus reuse | ATSC `TVExternalManager::open` queues a fresh `TVPlayer::extinputsOpen` at `0x5c42a2–0x5c4384`. A stored boot session can take a separate adoption branch at `0x5c4092–0x5c40ee`, `0x5c429e`. On the fresh path the serializer writes a retained nonempty ID into `options` at `0x5d2d66–0x5d2db2` and dispatches `open` at `0x5d2e2e`. The saved HDMI provider mapping selects the HDMI backend. |
| HDMI backend | In `extinput-integration.elf` (SHA-256 prefix `4caec3536b68`), `HdmiService::open` parses the outer `options` into a JSON object at `0x51150–0x51156`. It checks that object's `mediaId` and reads the string at `0x51290–0x512d8`. A nonempty value takes the service-key path to `createService` at `0x5139c–0x513ca`, `0x51432–0x51436` and `0x51482–0x51486`. An empty value takes the ID-generation branch at `0x51842`. Service creation supplies no resource-manager ownership receipt. |

A **different native caller**, `UTPConnector::registerId` in
`libav-connector.so.1` (SHA-256 prefix `c7cffeb1437f`), does send a
`mediaFrontend` and a `mediaId`. Its constructor copies a caller-supplied
string at `0x15752`, `0x15802–0x1580a`. The open builder serializes that
string at `0x159a0–0x159c0`. Its port switch uses the fixed value 5 at
`0x160bc–0x160dc`. The [native caller trace](#which-native-caller-registers-the-parent-before-hdmi-open) identifies where Starfish obtains that string.

**Remote-selected HDMI 1.** The 2026-11-21 capture saw both HDMI opens omit
`options.mediaId`. The video child proposed the backend ID as its owner,
received an explicit rejection, then acquired `MAIN_SCALER`. The owner saw
the laptop on HDMI 1. Exact caller package attribution remains unknown.
[Matched exchanges and receipt](../device-tests/c1-journal.md#hdmi-1-selected-with-the-lg-remote)

**Stock HDMI 2 ownership remains unknown at runtime.** The saved HDMI 2 monitor
contains zero HDMI open calls. Its request projection also retained only top-level
`mediaId` (`c1-hdmi2-luna-join-20261118-001/monitor.cjs:76–85`, adjacent
`monitor-result.json` SHA-256 prefix `b18967d046e7`). Events 331 and 333 select port 2, and 395/398 tie its backend
to video output on `MAIN`. The scaler request at 343/347 lacks an HDMI 2
child association. The only accepted ownership call/reply, 595/599, joins
a different registered parent and child (569/573 and 591/593). That parent
requested `VDEC` at 612 and had a separate output context at 653. Thus the
stock capture establishes neither acceptance nor rejection for HDMI 2's
video connector. By contrast, the app's HDMI 1 capture recorded two explicit
rejections. [Stock HDMI 2 capture](../device-tests/c1-journal.md#stock-hdmi-2-switch--read-only-log-capture) · [App HDMI 1 trace](../device-tests/c1-journal.md#browser-hdmi-1-connector-ownership)

### Which native caller registers the parent before HDMI open?

**Verified in saved C1 code, firmware 03.53.45.** Starfish can register a media
pipeline and use the returned connection ID as `options.mediaId` in an HDMI
open. Its subsequent port selection is fixed at 5. No reviewed native caller
combines that registration with selection of physical HDMI 1 or 2. **Unknown
on the TV:** whether the Starfish branch ran or its video child received an
accepted ownership reply. [Port 5 mapping](#what-does-the-native-callers-fixed-port-5-select)

| Step in the Starfish path | Evidence in the saved ARM binaries |
|---|---|
| Register the parent | In `libplayerAPIs.so.1`, the player constructs its resource manager at `0x39bf8` and retains it at `0x39c00`. With an empty incoming ID the manager calls `registerPipeline("media", …)` at `0x74abc`. It does not check the boolean result at `0x74ac0`. A nonempty incoming ID follows the existing-ID constructor at `0x74c2c–0x74c3e`. |
| Follow the returned ID | In `resource-client.elf`, the client sends registration at `0x8fae`, waits at `0x8fe6`, and on a successful reply reads `connectionId` into its ID string at offset 28 (`0xf71c–0xf74e`, short-string branch `0xfa38`). The player's `getMediaID` reads that same client's string (`libplayerAPIs.so.1`, `0x37244–0x37248`, `0x744c4–0x744c8`). |
| Follow the ID to the port switch | On the qualifying `o208k` playback branch, the player gets the ID at `0x3a6ce`, copies it into the proxy builder at `0x3a75c–0x3a760` and constructs the proxy at `0x3a7d2`. `libav-proxy.so.1` copies that field at `0x58e2–0x58e6`. `libav-connector.so.1` passes it to the UTP connector at `0x1925c–0x1929a`, writes it as the nested `mediaId` at `0x159a0–0x159c0`, then writes literal 5 as `portId` at `0x160bc–0x160dc`. |

**The configurable-port callers have a different ID flow.** In C1
`libcbe.so`, the PHC `InputPlayer` constructs options containing
`appId` and `windowId` (`0x1d7893e–0x1d78a14`). Its open callback reads
the returned `pipelineId` at `0x1d784ee–0x1d78544`. The switch uses that
ID and parses the requested port at `0x1d782ec–0x1d783ae`. The DOM
external-input player likewise constructs those two options at
`0x328d9d6–0x328da48`. In the legacy backend, physical port selection
reaches `API_TVPipelineMng_PlayAction` at `0x18beda` on a legacy pipeline.
Its imported `AdapterAvmutemanager::registerPipeline` belongs to audio/video
mute handling. UTP also adds its own logical key before backend open
(`utp-atsc.elf`, `0x5c4088`, `0x5c410e`), to a map of `TVPlayerResource`
objects at `0x61a7ce`. Neither operation supplies a media-server registration
reply for the HDMI owner. [Observed physical HDMI 1 replies](../device-tests/c1-journal.md#hdmi-1-selected-with-the-lg-remote)

Our native 0.1.12 control registers its app name on Luna. Its HDMI open supplies
`appId`, `windowId` and `windowType`, and its switch uses the returned pipeline
ID with fixed port 4. Its successful picture test establishes no pre-open media
registration. [Luna setup](../../native/phase2-hdmi-dispatch/adapter.h) · [Request builder](../../native/phase2-hdmi-picture/session.cpp)

**Search coverage.** The offline search screened 88 distinct loose 32-bit ARM
ELF images under `build/phase-1` and `build/phase-2` for the UTP and backend
external-input service names, `switchExternalInput`, `inputSourceType` and
`ext://hdmi`. Eight vendor images matched, including both regional UTP service
providers. The screen excluded G4, archives and object files. Dynamically
assembled routes, delegated calls and uncollected binaries remain possible.
Saved binary SHA-256 prefixes for reproduction: Starfish player
`0b0f665415e6`, resource client `5f731199a4af`, AV proxy `bcbd9740e258`,
AV connector `c7cffeb1437f`, browser `2eb542f9011c`, legacy backend
`7d6ed117b10a` and ATSC UTP `721394f165f3`.

### Would our native helper keep its registered media ID on HDMI 1?

**Ordinary HDMI open on C1 03.53.45: no.** Even if the helper obtains a valid
media-server connection ID, adding it to the existing `NormalWindow` open
leaves the HDMI video child without that parent. UTP clears the supplied ID
during open when `mediaFrontend` is absent or empty. The later port-1 switch
uses whichever HDMI backend session the open actually established.

| Stage | What the offline check establishes |
|---|---|
| Obtain the helper's ID | **SDK compile and link verified.** A minimal ARM program constructed `StarfishMediaAPIs(nullptr)` and called the public `const char *getMediaID()` before `Load`. The installed SDK's `StarfishMediaAPIs.h:35–46` declares both. The saved C1 binary reads the connection ID populated by the [constructor's registration path](#which-native-caller-registers-the-parent-before-hdmi-open). The program was linked against `libplayerAPIs` and never run. A nonempty ID and successful registration for the HDMI helper's own session remain **unknown**. Phase 1 exercised that constructor for a local clip without recording its pre-load ID. |
| Open a fresh HDMI session | **Verified in firmware.** The 0.1.12 native HDMI control sends its app ID, exported window ID and `NormalWindow`. The separate registration helper only calls the media-ID getter after constructing its player. Even with an added `options.mediaId`, the ATSC and DVB handlers take the empty-frontend branch and clear it (`0x562734–0x5627be` and `0x562684–0x56270e`). The HDMI backend then takes its ID-generation path at `0x51842`. The distinct playback-frontend branch can forward a supplied ID. On successful fresh backend open, the service key passed to `createService` at `0x51482–0x51486` also populates the returned `pipelineId` in the success reply at `0x51790–0x517b8` in `extinput-integration.elf`. |
| Select physical port 1 | **Verified in firmware.** ATSC UTP reads the backend's returned `pipelineId` at `0x5c74ca–0x5c74ee` and saves it in the logical session's `extinputs` record at `0x5c7538–0x5c7562`. On switch it resolves that record with `toTVPlayerId`, writes the backend ID as `pipelineId`, and sends the port separately (`0x5c6658–0x5c6692`, `0x5c66be–0x5c66e2`). The backend looks up the existing service by that ID at `0x4e480–0x4e488`. Selecting 1 preserves the established backend binding. It cannot restore a parent discarded at open. |

The [playback-frontend trace](#can-the-playback-frontend-route-physical-hdmi-1-and-preserve-the-owner) follows the branch that retains the ID through physical port selection and fresh video-sink creation.

The cross-link check used the existing WSL SDK's
`arm-webos-linux-gnueabi-g++ -std=c++14 -Wall -Wextra -Werror -x c++ - -x none -lplayerAPIs -o /dev/null`
with the two calls above in `main` on standard input. The current 0.1.12
HDMI control has no media-ID registration or getter in its session. Its four
additional UTP permissions establish no result for a media-server registration
under the helper's identity. [Native request builder](../../native/phase2-hdmi-picture/session.cpp) · [Grant scope](../../native/phase2-hdmi-window/policy/README.md)

The [registration helper](../build.md#native-media-registration-helper) now exists as a local ARM executable. The installed SDK's `StarfishMediaAPIs.h` declares the getter and accepts opaque payloads for `Load` and `SetProperty`. It declares no physical HDMI selector or connector-owner attachment method. The header alone therefore supplies no contract for attaching that ID to the laptop input.

### Can a physical HDMI 1 API attach the helper's media ID?

**No such app-facing operation was identified in the reviewed C1 03.53.45 files.** A positive result would require a physical port-1 session and evidence that its video connector acquired the helper's own registered pipeline as parent. The [stock and browser observations](../device-tests/c1-journal.md#hdmi-1-selected-with-the-lg-remote) established a working picture and an explicit rejection for that child. The [ordinary open handler](#would-our-native-helper-keep-its-registered-media-id-on-hdmi-1) also explains why adding an ID to the stock request would lose it before backend open.

| Candidate | What the saved implementation does |
|---|---|
| `extinputs/bind` | The ATSC UTP callback delegates to `UtpBindCall::process` at `0x564bd8`. It resolves a TV resource from hints or current state, tracks the subscription and stores a string-to-string binding in UTP's own TV resource map (`0x51cc56–0x51cc68`, `0x51ce8e–0x51cfdc`, `0x61a938–0x61a94a`). Its response carries `broadcastId`, `binded`, `status` and `subscribed` (`0x51d600–0x51d696`). There is no helper media ID or AV connector ID in this binding result. |
| `setPipelineWindowId` | The HDMI handler parses two strings, `windowId` and `pipelineId`, looks up the existing service with the pipeline ID and passes the window ID to its watcher. This updates the display window. See `extinput-integration.elf` at `0x4ce40–0x4ce68` and `0x4cf38–0x4cf5e`, and `Watcher::setWindowId` in `libextinput-service.so.1.0.0` at `0x992c0`. |
| `pin` and `setProperties` | The stock caller pins an existing session with its `pipelineId` and a boolean `matched` (`ExternalInputService.qml:226–229`, HDMI parser at `0x4f318–0x4f334`). On the traced HDMI controller path, the property handler extracts a key and integer value and sends the fixed `setDiagnosticsExpertSetting` command to the video element (`libextinput-service`, `0x646d6–0x647b2`). Neither trace supplies a parent and video child to the media server. |
| Sink connection and window ownership | Both stock sink wrappers send an existing `context` and `sinkType: MAIN` (`PlayerVideoSinkService.qml:21–23`, `VideoSinkManagerService.qml:29–32`). Window publication supplies an app ID, window ID and dimensions (`InputWindowControlService.qml:37–40`). The HDMI 1 app manifest declares `owner` inside `windowGroup` (`appinfo.json:26–31`). These records describe the app's display objects. None identifies a registered parent for the HDMI video child. |

**Coverage.** The saved UTP policy lists 37 external-input method names (`hdmi-discovery-20261111/policy-4.txt:419–455`, SHA-256 prefix `f80033f99cdb`). The saved provider map routes HDMI to the HDMI backend. The [app's grant](../../native/phase2-hdmi-window/policy/hdmiwindow-utp.api.json) covers open, switch, stop and close. The table describes the vendor handlers independently of app permissions. The offline review used stock QML, the ATSC UTP ELF (`721394f165f3`), the HDMI service ELF (`4caec3536b68`) and its service library (`7e497c76c377`). Other firmware or uncollected callers remain unknown.

### Can the playback frontend route physical HDMI 1 and preserve the owner?

**Candidate on C1 firmware 03.53.45.** For a fresh session on the ordinary
sound-path branch, the saved code targets the model-mapped HDMI 1 input and
carries the supplied media ID to the video connector's ownership request. If
the parent and child are both registered when that request reaches the C1
resource manager, its inspected method links them and returns true. A moving
laptop picture and an accepted reply for this combination remain **unknown**.

| Question | Evidence in the saved C1 files |
|---|---|
| Does port 1 still select a video configuration? | In `libextinput-service.so.1.0.0`, a nonempty frontend installs one video entry with source index 12 (`0x830d4–0x83120`). On the ordinary sound path, selecting port 1 changes only the source index to 8 (`0x8377c–0x83796`, `0x82a14–0x82a1e`). The frontend configuration lookup compares key offset 0 and offsets 8 through 40, skipping the source at offset 4 (`0x41f64–0x41f76`, `0x41fc8–0x42016`). The entry still matches the configured `video-hdmi` and `video-sink` pair. |
| Which input does that configuration target? | The watcher copies the updated input type and index into the load parameters (`0x870fc–0x8712e`). For HDMI source 8 the pipeline calls the TV resource manager to request resources and checks the result. Source 12 has a separate branch that skips this request (`libgibb-pipeline.so.1.0.0`, `0x251f8–0x25200`, `0x25b98–0x25ba0`, `0x2523e–0x25246`). If setup proceeds, the HDMI controller uses port 1's model-map entry. Only port 5 takes the fixed-index branch (`libextinput-service`, `0x654e2–0x6551c`). The video plugin stores the resulting hardware index at `0x38132`. Ordinary HDMI 1 previously reported index 3 on this TV. This frontend has no recorded receiver grant or physical output. |
| Which ID reaches the video child? | The HDMI service key passes unchanged into `WatcherHDMI`, then into its `WatchPipeline` (`libextinput-service`, `0x7b918–0x7b91e`, `0x7aef0–0x7aefc`, `0x9552e–0x95556`, `0x67ecc`). GIBB stores that string in the pipeline and passes it into element open (`0x15d4e–0x15d52`, `0x255a2–0x255c0`). Both frontend nodes have `isHwElement=false` and resource type 255 (`libextinput-service`, `0x416a4–0x416c4`). On this fresh path GIBB calls `getNewElement` with selector 255 (`0x1f206–0x1f224`, `0x1ecbe–0x1ecd6`). That selector is separate from the physical port. The fresh sink uses its first pipeline record's ID as the proposed owner of its own registered AV child. [Sink and proxy ID flow](#where-does-the-hdmi-video-connector-get-its-owner) · [C1 ownership decision](#which-resource-id-did-hdmi-1-propose-as-its-owner) |

**Sound-path exception.** When `getSoundPath()` returns 2, the watcher also
adds an entry with subtype 5 and flags 64 (`0x837c6–0x838d6`). The saved
frontend table contains only the video entry with subtype 4 and flags 32
(`0x4171a–0x41784`). A fresh lookup for the extra entry therefore fails
(`0x870c8–0x870d0`, `0x8756c`). The video entry still matches, but successful
completion of the whole switch or working audio cannot be inferred.

**Which setting selects that branch?** In the saved service library
(`7e497c76c377`), the HDMI watcher checks port 1 at `0x86a3e–0x86a46`.
Its virtual call at `0x86cc2–0x86cc4` resolves through relocation
`0xc8ad0` to `ExtinputConfig::getSoundPath()`. That function reads
`audioDB.hdmi1SoundPath` (`0x52a44–0x52a80`). Its table maps `auto`
to 0 and `av` to 2 (`0x52b64–0x52b9e`). A zero selects the audio
input-map fallback (`0x86cd0–0x86cd6`, `0x86a4a–0x86a54`).
The effective value on this C1 is **unknown**. A saved `av` value from
the applicable configuration would explain why the extra entry is needed.
The string table alone cannot establish the current setting.

The saved remote-selected and JS HDMI 1 runs used ordinary opens. Neither
tested a live helper registration with the playback frontend. Confirming this
candidate would require a receipt tying the helper's registration, fresh
backend key, port-1 binding and accepted ownership reply to the same video
child, alongside a visibly advancing HDMI 1 source. Secondary placement and
simultaneous inputs remain separate questions. [HDMI 1 device record](../device-tests/c1-journal.md#hdmi-1-selected-with-the-lg-remote)

### Does the port-1 open reply establish a fresh session?

**No freshness signal was found in the reviewed C1 reply path.** On
03.53.45 the ATSC UTP manager can queue a new backend open or adopt its
stored boot session. Both paths reach `0x5c46a0` and populate the same
call-chain object with `key` and `pipelineId` (`0x5c46c4–0x5c471c`).
On completion, `onAsyncDone` removes the internal `key` and `results`
(`0x5c8614–0x5c8626`). The open handler’s delayed reply action,
`UtpLSUtils::replyAsync`, serializes the supplied JSON and sends it
(`0x564de0–0x564e02`). An accepted reply with a logical ID is compatible
with either history. Saved image: `utp-atsc.elf`, SHA-256 prefix `721394f165f3`.

Even a nested backend open needs interpretation. `HdmiService::open` calls
`ServiceManager::createService` at `0x51486`. The service manager first
looks up the key at `0x7b7b8`. A populated result takes the existing-service
return path (`0x7b7de–0x7b82e`). The HDMI creation branch calls
`createWatcher` at `0x7b91e`. Observing that branch for the correct key
would help distinguish backend creation, but would still need the same
app's registered parent and physical port-1 binding. Saved images:
`extinput-integration.elf` (`4caec3536b68`) and `libextinput-service.so.1.0.0`
(`7e497c76c377`).

The two saved HDMI 1 monitors each observed a backend open and a port-1
switch. In the browser receipt the video child's owner reply at 63 → 67
was false. In the stock receipt the corresponding reply at 111 → 114 was
also false. Neither receipt records service creation. The reviewed native
caller that does supply its registered parent selects port 5. The saved
evidence therefore leaves the combined port-1 requirement **unknown**.
[Browser receipt](../device-tests/c1-journal.md#browser-hdmi-1-connector-ownership) ·
[Stock receipt](../device-tests/c1-journal.md#hdmi-1-selected-with-the-lg-remote)

### What does the native caller's fixed port 5 select?

**Verified in the saved C1 firmware (03.53.45).** Logical HDMI port 5 selects
a special media-frontend branch with fixed video hardware index 4. The
reviewed native caller gives the app no way to choose physical HDMI 1 or 2.
The distinction is visible in the port values themselves:

| Input path | How webOS selects it | Video hardware index (`sourcePort`) | Evidence |
|---|---|---|---|
| Laptop on HDMI 1 | Logical port 1, ordinary model mapping | **3 observed** | App trace, port switch 15 and accepted HDMI connection 96. [HDMI 1 trial](../device-tests/c1-journal.md#browser-hdmi-1-connector-ownership) |
| Stock HDMI 2 | Logical port 2, ordinary model mapping | **2 observed** | Stock trace, port switch 333 and accepted HDMI connection 395. [HDMI 2 capture](../device-tests/c1-journal.md#stock-hdmi-2-switch--read-only-log-capture) |
| PS5 on HDMI 4 | Logical port 4, ordinary model mapping | **0 observed** | All 20 connected HDMI rows in the [visible PS5 watch](../device-tests/c1-journal.md#current-scaler-holder-status) reported source index 0. |
| Native media frontend | Logical port 5, separate controller branch | **4 in code** | The controller passes 4 directly to the video element. Neither saved capture contains a port-5 switch. Its live output and board wiring remain **unknown**. |

**Caller and service.** On a fresh switch, `UTPConnector::_connect()` in
`libav-connector.so.1` constructs the integer 5 at `0x160bc` and writes
it to `portId` at `0x160dc`. The C1 ATSC UTP handler reads the integer at
`0x56457e–0x5645ae`, and its manager forwards the same value as `portId` at
`0x5c66bc–0x5c66e2`. The stock input model exposes HDMI 1–4 and assigns
logical values 1–4 (`DisplayVideoModel.qml:1293–1305`). The HDMI watcher
recognizes a fifth logical value separately: its jump table at `0x83750`
dispatches 5 to `0x83766`, which sets source enum 12.

**Hardware selection.** In `libextinput-service.so.1.0.0` (SHA-256 prefix
`7e497c76c377`), `HdmiController::setResourceInfo` tests for port 5 at
`0x654ea–0x654ee`. Ordinary ports index the model map at `0x6550a–0x65518`.
Port 5 requires a `mediaFrontend` field and sends the video element a fixed
numeric `port` of 4 alongside that string (`0x65ad6–0x65ae6`,
`0x65c24–0x65c8e`). Thus the missing saved model table does not prevent
resolving this branch. In the saved `video-hdmi` plugin (SHA-256 prefix
`f6b8e5c055b4`), `setHwPort` stores the integer at `0x38126–0x38132`.
The driver receives that index plus one, giving driver input 5
(`0x4070a–0x40738`). The video sink reports the upstream `elementPortHw`
index as `sourcePort` (`video-sink`, `0x9cba–0x9cc6`, `0x9b50–0x9b76`).
The 4 in this branch is a hardware index; physical HDMI 4 has its own
logical port and uses the ordinary model map.

The saved kernel converts driver input 5 to zero-based index 4 and checks
it against the configured input count before activation (kernel image file
offsets `0xb316c4–0xb316f4`). The out-of-range branch can also return
success. A successful switch reply alone would leave signal and wiring
unverified.

**Purpose and limit.** The reviewed Starfish player builds this connector
on a platform-specific `o208k` branch with a separate flag
(`libplayerAPIs.so.1`, `0x3a692–0x3a69a`, `0x3a9aa–0x3a9cc`). It
supplies a playback content type as `mediaFrontend` at `0x3a7bc–0x3a7c4`;
examples include `movie_8k` and `dtv_8k`. The video plugin publishes the
nonempty string as `contentType` at `0x3a1c2–0x3a1e6`, `0x3985a`. This
supports a media-playback purpose for the branch. Its activation on this TV,
the signal physically feeding index 4, and any independent `SUB0` routing
remain **unknown**.

### Other setup paths

| Path reviewed | Result on C1 03.53.45 |
|---|---|
| Direct UTP, browser and alternate frontend | The saved HDMI open and switch paths carry no secondary sink into connector creation. |
| Legacy renderer and AV proxy wrapper | Setup and render-ready are separate, but the reviewed caller neither binds physical HDMI 2 nor applies the stored secondary role to the connector before ready. |
| Native input connector | The fixed port-5 media-frontend branch uses hardware index 4. The HDMI 1 and 2 captures reported indices 3 and 2. No initial secondary sink is supplied. |
| SMP/NDL | Early sink selection is evidenced for media playback. The reviewed HDMI resource reports no caller-selected binding to port 2. |

The connector can request `SUB_SCALER` when the secondary type is applied
early enough. The saved C1 callers provide no verified way for the app to
force that ordering on its own HDMI 2 connector. A later `SUB0` descriptor
shows the later route. The first scaler request remains **unknown**.
[Trial reopening conditions](../../STATUS.md#c1-trial-readiness)

## Glasshouse preview source and owner observation

The pinned Glasshouse code plays one HDMI feed using a video source with
`service/webos-external` and `ext://hdmi:<port>`. **Reported on G3 / webOS
9.2.2**, the project also tested that source from a web app, saw HDMI 4 follow
the video rectangle on `MAIN`, and received `playing` on HDMI 2 with a black
picture while that source was asleep. The C1 owner observed one moving HDMI 4
preview with sound in Glasshouse Home. The installed Glasshouse revision was
unrecorded. Our verified HDMI 4 trial used direct UTP.
[Pinned call site](https://github.com/rorygallagher2024/glasshouse/blob/43ec5ac020838ebee985b1a392c0f9afe7d8f95e/server/assets/home.html#L2352-L2379) · [G3 web app measurements](https://rorygallagher2024.github.io/glasshouse/development/TV-RESEARCH/#an-input-or-channel-playing-in-a-web-page-g3-webos-922) · [C1 owner observation](../device-tests/archive/c1-first-picture-campaign-2026-11-15.md#glasshouse-hdmi-preview--owner-observation)

**Verified on C1 03.53.45.** Our standalone web app played moving HDMI 4 with
sound in one window. The saved C1 launch path supplies no initial secondary
sink. Independently live HDMI 1 + HDMI 2 through this path remains **unknown**.
[Browser picture result](../device-tests/c1-journal.md#browser-hdmi-4--moving-picture-and-sound)

## Can JavaScript select the HDMI sink?

**Verified in saved C1 03.53.45 code.** The browser reads `mediaOption` from a
source MIME parameter. Its physical HDMI player logs that payload and builds
the UTP open request separately from the input type, app ID and compositor-issued
window ID. `play()` sends the logical pipeline ID and physical port to the selector.
The HDMI path does not forward `mediaOption` to the selector. The C1 regular
media client reads `option.avSink.videoSink`, and the WebRTC decoder writes
`sub_video`. Those code paths handle decoded video. Their sink values do not
reach this HDMI connector. [LG `mediaOption` interface](https://webostv.developer.lge.com/develop/guides/mediaoption-parameter)

Trace anchors in the saved `libcbe.so` with SHA-256 starting `2eb542f9011c` are
`0x3b3e00c` for MIME parsing, `0x328d97a` and `0x328d9d6–0x328da94` for HDMI
payload and request construction, `0x32965dc–0x3296684` for the native window
callback and `0x3649ce0–0x3649d18` for the WebRTC secondary value.

### Can a browser clip leave HDMI 4 active?

**Unknown on the C1. Offline comparison closed on 2026-12-20.** One
browser policy allowed the second player to proceed without asking the
external player to suspend. We could verify a secondary setting inside
the file client. We could not identify a separate window, the first
scaler request or independent unload for that clip. Keep the
[mixed trial](../device-tests/current-plan.md#hdmi-4-and-a-silent-local-clip) parked.

The [earlier browser test](../device-tests/archive/lg-c1-phase-1.md#browser-html5-comparison)
recorded A pausing at 2.518 s when B started. Both used the
[plain file path](../../apps/phase1-browser/playback.js#L42-L48).
That observation cannot identify the cause or predict the response of
an HDMI player. The [successful two-clip test](#compare-with-the-moving-local-clips)
used native playback.

#### Browser activation

In the [saved C1 engine](../device-tests/c1-journal.md#c1-browser-engine--read-only-capture)
(`libcbe.so`, SHA-256 prefix `2eb542f9011c`), the external player
(`0x32878c0`, `0x32970f0`) supplies zero with its player ID to delegate
slot +0x3c at `0x3297030–0x329703a`. The ordinary media player
(`0x3287b64`, `0x32ae99c`) initializes byte +0x15f to one
(`0x32a5274–0x32a5294`), copies it to +0xe9 and passes it to the same
slot (`0x32af2c8–0x32af2cc`, `0x32af38c–0x32af398`). This is the
default before preferences or player options (`0x32a48b4`, `0x32a4de0`).

The delegate packages the ID and flag for media creation
(`0x4658974`, `0x4658952–0x4658962`, message `0x230073`).
Creation and activation request are separate events
(`0xf62cb4 → 0xf5a654` and `0xf62cfc → 0xf5a638`).
The capacity policy at `0x52b237c` puts zero-flag players on a separate
list (+0x44, `0x1145406–0x11454de`). Their requests go straight to
dispatch (`0x1144f5c`). The capacity check counts active, activating
and retiring players (`0x1144c82–0x1144ca2`).

| First player, then an ordinary file | Modeled slots | Flags | First dispatch after the file requested activation |
|---|---:|---|---|
| Ordinary file | 1 | 1, 1 | Suspend path (+0xe8) for player 1. Player 2 waited. |
| Ordinary file | 2 | 1, 1 | Activation path (+0xe0) for player 2. Player 1 remained active. |
| External input | 1 | 0, 1 | Activation path for player 2. Player 1 remained outside the count. |

The [private replay](../build.md#browser-clip-comparison) ran ARM slices
through the message arguments and separately through the manager to
the first outgoing call (`0x1142fd4` or `0x1142fb4`). It modeled one
frame, two IDs, IPC, allocation, list operations and the first activation
acknowledgment. It skipped timer bookkeeping. The C1 startup choice and
capacity (`0x11434fc–0x114350c`, alternate policy at `0x1143580`) were
not measured. Neither a delivered pause nor continuing playback was observed.

#### File sink at first load

Two more slices used modeled JSON operations and a starting `main_video`
sink. An empty option kept that value. With a supplied
`option.avSink.videoSink` object containing `type=sub_video`, the file
client copied that object into its saved settings at +0x120
(`0x32a4b72`, `0x32a4e1a`, `0x32a4f3c`, `0x32a50c8–0x32a50e6`).
Both cases separately exercised the conditional write back to
`option.avSink` at `0x32a6a90–0x32a6aa4`.

**That write is skipped on ordinary first load.** The normal caller
passes zero (`0x32b0c06–0x32b0c08`, branch at `0x32a68ac`).
Resume supplies one (`0x32b0864`). Static inspection shows the original
options are parsed again (`0x32a6c18–0x32a6c2a`) before serialization
and `loadAsync` (`0x32a6d6a`, `0x32a9352`, `0x32a2c34`). A supplied
role could travel in that original payload. The replay starts after
parsing and cannot prove delivery from the HTML source to a video child.

The [configured media process](#can-the-c1-media-client-prime-the-hdmi-4-parent)
is `starfish-media-pipeline`. No copy under that name was found in the
saved build tree. The [managed preload replay](#can-a-managed-preload-own-the-hdmi-4-video-child)
modeled the process. Neither a cached role nor a successful activation
identifies which scaler the clip requests. The external HDMI selector
still builds its own request.

## Can the compositor or Multi View assign SUB0 before playback?

**HDMI 1 window creation on the C1 browser.** In the same saved `libcbe.so`,
the custom player initializes its window parameters at `0x3296c44–0x3296c54`.
The external-input branch constructs the HDMI pipeline at `0x32970f0`. The
player then gets the first parameter byte from that pipeline's virtual slot
`+0x44` and stores it at player offset `+0x188` (`0x329703c–0x3297046`).
The HDMI slot at ELF virtual address `0x5361d00` resolves to a function
that always returns 1 (`0x3287de0–0x3287dec`). In
`EnsureVideoWindowCreated`, the player passes this parameter block to the
window creation callback at `0x32963b2–0x32963c2`. The reviewed branch
gives HDMI 1 and HDMI 4 the same value regardless of port or element order.
The meaning of that byte and the compositor's eventual scaler grant remain
unknown. Together with the HDMI open and switch traces above, this leaves
no verified JavaScript control for assigning HDMI 1 to `SUB0` before playback.
This was an offline firmware check. [Owner-observed pair result](../device-tests/c1-journal.md#browser-hdmi-pair--40-second-retry)

**Verified in the C1 compositor code.** The foreign-window handler can set
layer order, direct scaling mode and mute. Its general property forwarding
passes a name and value with an existing media context. Attaching the media
layer also takes a context supplied by the caller. The reviewed window-property
path provides no early `SUB0` assignment for a fresh HDMI connector. Exact
anchors in `libWebOSCoreCompositor.so.0.0.1` (SHA-256 starts `32ccefca06c8`)
are `0x67630` for the property handler, `0x67788–0x677b0` for the forwarding
gate, `0x67806–0x6782a` for the context passed to the communicator, and
`0x67412–0x67446` for attachment. [C1 collection](../device-tests/c1-journal.md#c1-compositor-and-multi-view-controller--read-only-lookup)

**The G4 controller registration is absent at its checked C1 path.** LG's
generation table excludes stock Multi View for 2021 webOS 6 TVs. The saved G4
controller shows a conditional secondary route on that model. A different C1
controller or per-app route remains **unknown**. [LG model table](https://www.lg.com/it/supporto/supporto-prodotto/risoluzione-anomalie/help-library/cs-CT20154005-20152532939115/) · [G4 comparison](prior-art.md#retail-g4-comparison)

Each web element passes the decimal port in its `ext://hdmi:<port>` URL to
`switchExternalInput`. In the 0.1.2 default-routing trial, HDMI 4 stopped
while HDMI 1 played and resumed when HDMI 1 closed. The two web elements
did not produce concurrent pictures. Secondary assignment before the second
connector's first scaler request remains **unknown**.
[Device result](../device-tests/c1-journal.md#browser-hdmi-pair--40-second-retry)

## Built-in tuner preview

**Candidate for HDMI + broadcast TV on C1 firmware 03.53.45.** The saved Glasshouse caller chooses a broadcast preview source for a tuner channel and an external-input source for HDMI. It puts the selected source in one preview element. The maintainer reports that the tuner preview worked on a G3 running webOS 9.2.2. Internet TV takes a separate stream path. [Pinned caller and G3 observation](https://github.com/rorygallagher2024/glasshouse/blob/43ec5ac020838ebee985b1a392c0f9afe7d8f95e/server/assets/home.html#L2299-L2379)

The offline trace used the saved C1 browser library `libcbe.so` (SHA-256
prefix `2eb542f9011c`, ELF inventory Evidence
`ev_8a733ead8d639f15350dce6faef6434517b9bed4d5ad27416b9a865e5c14bff9`)
and the retained regional UTP binaries. Addresses below are ELF virtual
addresses. [C1 browser capture](../device-tests/c1-journal.md#c1-browser-engine--read-only-capture) · [Regional UTP collection](../device-tests/archive/c1-hdmi-preparation-2026-11-14.md)

| Gate | Static evidence and remaining check |
|---|---|
| Open | The browser's preview MIME match reaches the `TvPipeline` constructor (`0x3296e18–0x3296e52`, `0x3296fcc–0x3296fde`, `0x329096c`). Its load method at `0x32938b8` takes the compositor-generated window ID and builds an open request with `options.appId`, `options.windowId` and `updateLastChannelId:false` on the preview branch (`0x3293a88–0x3293b82`, `0x3294012–0x3294028`). Service table entry `0x52a6870` selects UTP broadcast for the call built at `0x3293c12–0x3293c2a`. The 0.1.5 browser probe **verified** playback of the built-in channel. The native probe's direct broadcast open has permission-map coverage and has yet to be tested. [Trial](../device-tests/c1-journal.md#hdmi-4-and-live-tuner-playback) |
| Secondary placement | Both UTP handlers read a separate `options.windowType` (DVB `0x527272`, ATSC `0x527322`). The reviewed preview request supplies the compositor window ID and leaves the window type unspecified. The saved UTP path can forward a window type, but the trace does not establish an app-accessible assignment of the tuner to the secondary video path or scaler. The Glasshouse placement code moves the rectangle of a single preview element. [Pinned placement code](https://github.com/rorygallagher2024/glasshouse/blob/43ec5ac020838ebee985b1a392c0f9afe7d8f95e/server/assets/home.html#L2131-L2154) |
| Close | `TvPipeline` unload calls its close routine when it has a broadcast ID. The routine issues broadcast stop and close with that instance's `broadcastId` (`0x3291122–0x3291178`, `0x3290f50–0x3290fc2`, `0x3290fee–0x329101c`). UTP close forwards the same key to `TVPlayerManager::close` (DVB `0x527aec–0x527b2e`, ATSC `0x527b9c–0x527bde`). This establishes session-scoped requests in code. Whether teardown leaves a concurrent HDMI 4 picture advancing remains **unknown**. Glasshouse pauses, clears and reloads its single preview element. [Pinned release code](https://github.com/rorygallagher2024/glasshouse/blob/43ec5ac020838ebee985b1a392c0f9afe7d8f95e/server/assets/home.html#L2207-L2215) |

**DVB placement follow-up, C1 03.53.45.** In `legacy-broadcast-dvb.elf`
(SHA-256 prefix `aca6401ce435`), `API_PathMgr_SetWindowType`
(`0x5763c0–0x576486`) distinguishes `InitialWindow` and `NoWindow` and
passes a type flag and string to the pipeline record setter at `0x57cf24`.
The traced handler establishes window metadata. The video renderer converts
`sub_video` to a distinct mode at `0x69d89c–0x69d8dc`. Direct callers include
`vsm_openAvRenderer` at `0x69e848` and `vsm_setAvRendererMode` at
`0x69ed84`. Broadcast `setSink` unwraps the session's `avSink.videoSink`
(`0x294668–0x2946a2`) and dispatches it to the VSM sink path
(`0x294780`, `0x227ea6`, `0x69cfe0`). Placement through the explicit sink
selector remains unverified.

The saved browser's `setSink` caller is in the stock Live HbbTV path.
The app-ID check at `0x32cd9e2–0x32cd9f4` precedes its session-bound UTP
request at `0x32cda82–0x32cdb12`. Current permission replies cover
`utp.broadcast` open, volatile tune, stop and close for the native probe. They show
zero coverage for `setSink` on UTP broadcast and legacy broadcast. The
unresolved gate is secondary placement under the app's own identity.
[C1 checks and receipt hashes](../device-tests/c1-journal.md#hdmi-4-and-live-tuner-preparation)
[Default tuner overlap trial](../device-tests/c1-journal.md#hdmi-4-and-live-tuner-playback)

### Tuner secondary allocation

The stock C1 live channel was **verified** on `MAIN` with a tuner-owned
`VDEC` context. `SUB0` was disconnected at the time of the query. The saved
permission maps cover videooutput `register`, `unregister`, `connect` and
`disconnect` for the native probe. UTP broadcast `setSink` has an exact rule
with zero group coverage for either probe. The examined videosinkmanager
routing methods also had zero coverage for either identity. These maps
establish group coverage. Runtime admission for direct calls remains
**unknown**. [Read-only checks and hashes](../device-tests/c1-journal.md#live-tuner-and-secondary-output-read-only-checks)

- The DVB backend builds a render-ready descriptor with its backend pipeline
  ID as `context`, `VDEC` as `source`, a resource-derived `sourcePort`, and
  `MAIN` as `sink` (`legacy-broadcast-dvb.elf`, `0x69dc2e–0x69dc42`,
  `0x69dcc6–0x69dd24`). The trace has yet to link the UTP `broadcastId`
  returned to an app to that internal pipeline ID. The stock snapshot supplies
  no app-owned identifier.
- The saved AV connector starts at type 2 (`libav-connector.so.1`, SHA-256
  prefix `c7cffeb1437f`, `0x12094`). It reads that type when preparing the
  first scaler request (`0x12df6`, `0x1b5a6`, `0x1b644`). Type 2 requests
  `MAIN_SCALER`. The subsequent output stage can emit `SUB0` (`0x13ede`).
  An output connection alone therefore cannot establish acquisition of
  `SUB_SCALER`. [Shared connector trace](#does-the-port-1-open-reply-establish-a-fresh-session)
- `videooutput.elf` (SHA-256 prefix `e3f86a398e68d`) reads context and app
  ID on registration (`0x695ca`, `0x695fe`). Its connect handler reads the
  context, source, port and sink (`0x6fa38–0x6fb0c`) and can disconnect the
  incumbent on that sink (`0x702d0`). This routes an already-allocated video
  source. The DVB Multi View wrapper at `0x68f29c` returns immediately. The
  internal ExSub reconnect path uses a previously connected logical index and
  saved connection (`0x69c902–0x69c934`). Neither establishes an initial
  secondary grant for an app-opened tuner.
- Native UTP broadcast `open` reads `options.windowType` (`utp-dvb.elf`,
  SHA-256 prefix `745ff06f5eef`, `0x527272`) and dispatches to
  `TVPlayerManager::open` (`0x527440`). `TVPlayer::open` forwards `appId`,
  `windowId`, `windowType` and `aliveMode` (`0x5d1b24–0x5d1c36`). Its
  request builder omits `options.sink`.
- Legacy broadcast `open` parses both window type and sink and writes them
  to the pipeline record (`legacy-broadcast-dvb.elf`, `0x29a180–0x29a1f2`,
  `0x5763c0`, `0x5764cc`). Its next call splits into video and audio
  initialization (`0x29a1fe`, `0x227a14–0x227a2e`). The video hook
  `API_PathMgr_OpenAvRenderer` returns zero immediately (`0x57668c`);
  the audio initializer reads the stored window type (`0x5766fc`). The
  open-time sink setter in this sequence writes metadata. The separate
  runtime sink handler is the operation that can update the AV proxy. The
  covered UTP open therefore gives no evidenced early secondary type write.

### HDMI 4 secondary allocation

#### Can the saved trace identify the requester at line 3252?

**Unknown on OLED55C14LB, 03.53.45.** The [stock HDMI 4 receipt](../device-tests/c1-journal.md#stock-hdmi-4-switch-and-first-scaler-request)
retained a capture-local alias for the requesting connection. Comparing
every retained pipeline, connection, client session, owner, child, service
and context field in that receipt gives exactly one other occurrence of
that alias, the successful response at 3294. The nearby client hint at 3286
has a different session alias. Allowing registrations on either side of
the switch gives the same result.

The pre-switch proxy at 817 provides a positive control. Its UID matches
the connection requesting decoder resources at 827, and its child matches
the scaler request at 850 and response at 851. Neither side joins to 3252.
The port-4 rows at 3000 and 3002 share a pipeline alias, and 3007 carries
another. The saved projection contains no backend-qualified switch,
video-output context, or owner exchange connecting either alias to 3252.
The receipt stores the full child ID only for the proxy it observed at 817.
Aliases from other runs cannot recover the requester's original ID.

**What could identify an already-registered child.** A same-run accepted
`setOwnerPipeline` exchange containing the requester ID and the proven
port-4 backend ID would establish their association. It may predate the
switch if the evidence covers both IDs through the request and rules out
unregister, reset and reassignment. In the saved HDMI 1 control, the
output context matched the backend, but the scaler request (80) and output
connect (96) had different Luna callers. The stock HDMI 2 capture shows
the same caller distinction at 343 and 395. A common caller cannot be
assumed. [HDMI 1 control](#where-does-the-hdmi-video-connector-get-its-owner)

**Candidate independent of registration timing.** The C1 media-server
`notifyPipelineStatusCommand` reads `connectionId`, `pipelineStatus` and
`windowId` at `0x5eefa`, `0x5ef32` and `0x5ef66`
(`media-server.elf`, SHA-256 prefix `1f3a45553139`). The allocator has a
conditional playing-state log carrying the connection and window together
(`libresource_mgr.so.1.0.0`, `241500b9b1ad`, `0x1148a–0x114ce`).
The stock input app passes its window in `ExternalInputService.qml:61,90`
and uses the returned pipeline to switch ports. Such a status record could
corroborate an existing requester if that exact window were independently
bound exclusively to HDMI 4 over the request interval. Whether this HDMI
child emits that notification is unknown. The saved HDMI 4 receipt has
neither a requester-to-window record nor the exclusive window binding.
Even a valid attribution would establish only the first **retained** request
if the child's earlier request history is missing.

#### Can an existing HDMI video child be identified while it holds the scaler?

**Verified in the saved C1 firmware, candidate during playback.** In
`media-server.elf` (03.53.45, SHA-256 prefix `1f3a45553139`),
`getActivePipelinesCommand` at `0x5304c` builds a row per resource
connection. The exact row format is `resource: [{resource, index}]`.
The PC-relative literals at `0x530ae` and `0x530aa` name the entry fields.
The literal at `0x530ba` supplies the singular array key written at `0x531b6`.
The row also includes
connection type (`0x531ce`), window group (`0x53240`) and connection ID
(`0x5325c`). The handler uses the same connection ID for the managed
pipeline lookup (`0x533b4–0x533c6`) and the app-lifecycle lookup
(`0x535cc–0x535d2`). Even when the managed lookup fails, execution reaches
the lifecycle lookup. When that lookup succeeds, the row includes
`currentAppId` (`0x535ea`). When it fails the handler still appends the row
(`0x535d8`, `0x53616`). A holder can therefore appear without an app label.

This gives a way to look up an already-registered video connector by the
scaler it holds. A unique connector holding a scaler with an explicit
HDMI 4 app ID, bracketed by matching HDMI 4 video-output status, would
identify the current holder at app level. A generic app label, a shared
window group, or the only occupied scaler cannot by itself identify the
jack. These fields describe current allocation. Recovering startup order
still requires a history for that same child. The older switch receipt
retained only a capture-local alias for line 3252.
[Holder checks](../device-tests/c1-journal.md#current-scaler-holder-status)

#### Which app and source supplied the decoded MAIN picture?

**Verified immediate source, unknown app name and upstream origin.** In
the corrected C1 holder receipt (`c1-current-scaler-inventory-20261129-003`,
SHA-256 prefix `d7aa468d0f0d`), connector 7 held `MAIN_SCALER[0]`.
Its current app alias 1 matched both the `MAIN` output app and the media
pipeline's app ID. In both output reads the context matched media pipeline
2, and the source was `VDEC[2]`. That pipeline held `VDEC[2]`,
`VDEC[3]` and HEVC decoder resources. The HDMI 4 TV pipeline (5) had a
distinct app alias (6) and held `HDMI_INPUT[3]` and `VHDMIRX[0]`.

The reader (`read.cjs:47–54,66–77` beside the receipt) assigned aliases
in memory and saved unlisted app names as `other`. Only the reader and
summary survive in the run directory. Neither preserves the literal app
ID or the decoder input. There is no saved association between pipeline 5
and pipeline 2. Receiver allocation and decoder activity establish
coexistence. Determining the picture's origin would require a same-session
record identifying what fed pipeline 2. The earlier switch trace uses its
own aliases. [Device receipt](../device-tests/c1-journal.md#current-scaler-holder-status)

#### Which read-only fields identify the app and the decoder input?

**Verified on the saved C1 03.53.45 binary.** The existing
`com.webos.media/getActivePipelines` read can answer both questions when
the managed media row supplies a meaningful input locator. In
`media-server.elf` (SHA-256 prefix `1f3a45553139`), the handler looks up
the managed row by connection ID at `0x533c6`, then copies `uri` at
`0x5343e–0x5345e` and `appId` at `0x53552–0x53572`. Its conversion helper
calls `JValue::asString` at `0x60c4c`. The separate per-connection lifecycle
lookup emits the literal `currentAppId` when available (`0x535d2–0x535ec`).
Match the scaler holder's `currentAppId` to the output app and the managed
row's `appId`. Use the managed row whose full `id` equals the connected
`MAIN` output's `context` and whose VDEC resource matches its source index.
Read the URI on **that** row. The earlier receipt already verified the ID
and app matches, but its reader omitted the URI and replaced the app name.

**Verified query, candidate additional source detail.** The saved bus map
lists `com.webos.media/getPipelineState` (`compat.api.json:887`). The C1
handler reads a string `mediaId` and calls the pipeline manager at
`0x52db6–0x52e04`. On success it wraps the state and replies at
`0x52e1c–0x52e28`. The wrapper writes `returnValue`, `mediaId` and string
`data` at `0x2ba9a`, `0x2bb3e` and `0x2bb72`. A caller can use the full
managed media ID from the same observation, verify the echoed ID, then
parse the state text as JSON. The pinned OSE source tracks the load URI
in `args[0]` on one serialization path and an updated URI in `setUri.uri`.
Those nested fields and caller access for this method remain unverified on
this TV. [Pipeline source at the pinned revision](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/pipeline/Pipeline.cpp#L295-L325)

**Interpretation.** A file or network locator identifies the pipeline's
declared input. A port-specific HDMI locator identifies the requested jack.
Neither getter was shown to trace the actual frames back to a physical
receiver. In the tested C1 local-clip control, `BUFFERSTREAM` and provider
`Chrome` accompanied bytes the app read from a packaged H.264 file and
submitted via `Feed`. An empty or opaque locator leaves the producer
unknown unless another same-session record links it to that decoder.
[Feed control](../../native/phase1/smp-session.h) · [Playback result](c1-smp-ndl-resource-path.md)

#### HDMI 4 control and selector

**Can our working HDMI 4 path start on the secondary scaler?** No
app-accessible selector has been verified on C1 03.53.45. The browser pair
already played both inputs in turn. The visible PS5 watch identified the
stock HDMI 4 holder during playback. The two observations leave the cause
of the browser handoff open.
[App pair](../device-tests/c1-journal.md#browser-hdmi-pair--40-second-retry) · [Stock holder](../device-tests/c1-journal.md#current-scaler-holder-status)

The saved connector distinguishes the render-ready descriptor from the
role used to build a scaler request. In `libav-connector.so.1`
(`c7cffeb1437f`), the constructor stores type 2 at offset `+0x3c`
(`0x12092–0x12094`). The video render-ready branch passes connection
information to a string field at `+0x4c` (`0x1a9c6`, `0x1218c–0x12192`).
Preparing the request reads `+0x3c` (`0x12dd0`, `0x12df6`). Type 2
selects `MAIN_SCALER` and type 4 selects `SUB_SCALER`. The normal-window
role-change path writes the role at `0x19bd8`. Changing a render descriptor
or choosing a different port supplies no demonstrated write to that field
before preparation. The ordinary backend switch loads and plays in one
call. A cached owner command has no completion barrier before preparation.
[Setup and ordering](#could-a-native-helper-prepare-hdmi-1-for-the-browser)

- In the external-input service library (`7e497c76c377`), the watcher
  stores the window type at `+0x60` (`0x99696–0x996a4`). Its
  `InitialWindow` branch compares that string and dispatches `setWindowId`
  (`0x99420–0x9948a`). The value sent to the video sink is a window ID.
  This branch supplies no secondary role to the scaler decision.
- When `setWindowId` creates a surface in `libav-connector.so.1`, it looks
  up `surface` then `video` (`0x1b0a8–0x1b12c`). It copies the existing
  **video role to the surface** (`0x1b13c–0x1b14e`). The later video
  update writes the window type at `+0xac` (`0x1b206–0x1b20a`). Delaying
  attachment supplies no new role to the video child.
- In the connector library, `changeSink` first looks for a UTP node
  (`0x1a424–0x1a432`). If present it updates that node and returns
  (`0x1a464–0x1a466`). The normal-window video-role handler is on the
  other branch (`0x1a4f8–0x1a516`). A parent's change therefore cannot
  be counted as an update to the physical HDMI video child without a
  forwarding path between the two.

The verified HDMI 4 control opens `NormalWindow` and sends port 4 with the
returned ID. The common HDMI backend switch parses only `pipelineId`,
`portId` and `inputSourceType` before resolving its watcher
(`extinput-integration.elf`, SHA-256 prefix `4caec3536b68`,
`0x4e306–0x4e350`, `0x4e480–0x4e488`). The backend window-ID handler
uses `NormalWindow` (`0x4cf6e`).
[HDMI 4 control](../device-tests/c1-journal.md#0112-physical-hdmi-4--moving-picture-and-sound)

The AV connector has a [running-session move path](#move-hdmi-1-to-sub0-before-opening-hdmi-4).
The current permission map shows zero coverage for either probe on
`com.webos.media/setSink` and `utp.extinputs/setSink`. The permissions read
also found zero coverage for the native HDMI control's open and switch methods
in the current configuration. The regular browser path was tested separately.
No move was attempted. [Read-only receipt](../device-tests/c1-journal.md#hdmi-4-secondary-selector-read-only-check)

**Separate output constraint.** In `videooutput.elf` (`e3f86a398e68`),
`checkOccupySubScaler` checks sink ID 0 (`0x6b3d0–0x6b3d6`) and combines
`subScalerOccupied`, `hfrEnabled` and `hdmiVrrInfo.vrrEnabled` with OR
(`0x6b434`, `0x6b604–0x6b60c`, `0x6b648–0x6b66c`, `0x6b53a–0x6b542`).
`doSetVideoData` passes that result to `doOccupySubScaler` at
`0x6de04–0x6de12`. The [visible PS5 watch](../device-tests/c1-journal.md#current-scaler-holder-status)
omitted these flags (`read.cjs:65–68`). Whether this path affected the
handoff is unknown. A future placement trial should control high frame
rate and variable refresh rate independently of receiver allocation.

##### HDMI 4 startup replay

**Verified offline, 2026-12-12.** Two separate ARM replays on saved C1
03.53.45 code located the missing step. The HDMI watcher can select port 4
with a playback frontend. An initialized video child can request only
`SUB_SCALER` on its first attempt. **Unknown** whether MultiView can own a
fresh port-4 child and deliver the command to it in time. The replays did
not join the two processes, contact the TV or grant a resource.

**Port selection.** In `libextinput-service.so.1.0.0` (`7e497c76c377`),
the guest supplied a synthetic nonempty frontend to
`WatcherHDMI::_setConfigForMediaFrontend` (`0x83070`), then ran
`_setPort` (`0x83698`) and `getElementConfigData` (`0x41f50`).
Logical 4 produced `HDMI_4` and changed the video entry's source enum
from 12 to 11 (`0x83750 → 0x837a8 → 0x82a14`). It skipped HDMI 1's
sound-path branch. The port-5 control kept 12. Both lookups returned
`video-hdmi` and `video-sink`. Only 12 skips the HDMI receiver request
in `libgibb-pipeline.so.1.0.0` (`98c22261bab5`, `0x251f8–0x25246`,
`0x25b98–0x25ba0`). These enums differ from the
[hardware port indices](#what-does-the-native-callers-fixed-port-5-select).
The dummy frontend establishes no valid app argument or physical picture.

**First request.** The fixture used the saved video constructor, a synthetic
`NormalWindow` implementor and surface, and the proxy's actual foreground,
render and private-command callbacks. This matches the video-sink builder's
kind 200 (`video-sink.elf`, `61fcee10`, `0xaeec–0xaf20`) and the connector's
video and surface branch (`0x190c4–0x190de`, `0x192c0–0x19392`).
The guest queued events in memory and ran the first scheduled connect
callback at `0x1bf60`. It recorded the serialized request at `0x1b644`
before the resource client call. A separate call to
`updateConnectionInformation` (`0x13a2c`) checked the output description.

| What the guest delivered to that child | First request | Formatted sink |
|---|---|---|
| Ordinary foreground and render callbacks | `MAIN_SCALER` × 1 | `MAIN` |
| `setSink` with `{"videoSink":{"type":"sub_video"}}` after initialization, before either callback or between them in either order | `SUB_SCALER` × 3 | `SUB0` |
| Same command after both callbacks, before the queued work ran | `SUB_SCALER` × 3 | `SUB0` |
| Command before initialization, missing surface, bare string in `videoSink`, or unstripped outer `avSink` at the child | `MAIN_SCALER` × 1 | `MAIN` |
| Render descriptor alone changed to `SUB0` | `MAIN_SCALER` × 1 | `MAIN` |

The late success required holding the event loop in the guest. The first
event was queued at role 2, the second at role 4. The first callback read
the current role during preparation (`0x1b5a6`, `0x12df6–0x12e66`).
No app-controlled delay is established. The three units match the entire
configured SUB pool (`umediaserver_resource_config.txt`, `50609323ba9e`,
lines 278–286). [Phase 1 local clips](../device-tests/archive/lg-c1-phase-1.md#mainsub-010-full-staged-feedplay--visible-overlap-verified)
held all three alongside MAIN. HDMI availability remains unknown.

**Can the app deliver it?** The candidate is a fresh, registered parent
with a cached secondary sink, a [frontend open preserving that parent's ID](#would-our-native-helper-keep-its-registered-media-id-on-hdmi-1)
and physical port 4. The following limits still apply.

- The media server serializes the **contents** of `avSink` at
  `0x48e92–0x48ea4` and can replay the cached string on owner association
  (`media-server.elf`, `1f3a45553139`, `0x4b808–0x4ba04`). The inner
  payload above belongs at the child callback. Adding either shape to
  ordinary HDMI open or switch supplies no such delivery.
- `libav-proxy.so.1` (`bcbd9740e258`) requests ownership before tracking
  foreground (`0x7148`, `0x7158`). The client sends and subscribes on
  the same connector (`libresource_mgr_client.so.1`, `5f731199a4af`,
  `0xe6e4–0xe72c`, `0xc3d2–0xc3f0`). It does not wait for role application.
  Once delivered, the ordinary non-AirPlay command goes directly to
  `_setSink` (`0x1d63e–0x1d64c`, `0x1d6da–0x1d6e4`). The proxy returns
  1 even for commands that left the role unchanged
  (`0x6bf2–0x6bfe`, `0x6c70–0x6c96`).
- No [probe coverage](../device-tests/c1-journal.md#hdmi-4-secondary-selector-read-only-check)
  was recorded for either selector. Neither saved UTP image (ATSC
  `721394f165f3`, DVB `745ff06f5eef`) contains the ASCII strings
  `setSink`, `avSink` or `videoSink`, or an exported external-input sink
  callback. The Starfish setter addresses its own proxy
  (`libplayerAPIs.so.1`, `0b0f665415e6`, `0x46c7e–0x46ca0`, `0x4a470`).
  No examined caller establishes an app-permitted cache write for this
  HDMI child. A fresh switch still runs load and play together. Even the
  reuse result 16 skips only post-load work (`0x97c22–0x97c4e`).

Private receipts under `build/phase-2/c1-hdmi4-role-simulation-20261212-001/`
are `frontend.json` (`fbc2fa9ca125`, two configurations) and `replay.json`
(`4ef3118d097f`, ten cases). From the repository root the runs used
`python -B build/phase-2/c1-hdmi4-role-simulation-20261212-001/frontend.py`
and `python -B build/phase-2/c1-hdmi4-role-simulation-20261212-001/role.py`.
Keep the original receipts and run copies in a fresh sibling directory.

##### Registered parent and cached secondary command

**Candidate on C1 03.53.45, checked offline 2026-12-12.** The server can
store a secondary command before any children exist. Under the conditions
below its replay reached the video child in time to change the first
request. **Unknown for MultiView.** Neither a permitted cache writer nor
the delivery order for a fresh physical HDMI 4 child has been established.

**What changed in this test.** The [startup replay](#hdmi-4-startup-replay)
supplied a command directly at the proxy. This guest ran the C1 resource
manager's registration and owner methods, the server's cache and replay
handlers, and the resource client's message builders and parsers. The
server's actual serialized payload went through the proxy to the first
acquire boundary. Render was already ready. The child waited for foreground.

| Guest case | Sink reply | Owner accepted | First scaler request |
|---|---|---|---|
| Registered parent, cached command delivered before foreground | false | yes | `SUB_SCALER` × 3, formatted `SUB0` |
| Same sends, foreground and first connect run before delivery | false | yes | `MAIN_SCALER` × 1 |
| Same cache, simulated send failure | false | yes | `MAIN_SCALER` × 1 |
| Pipeline manager reports handled, no other action simulated | true | yes | `MAIN_SCALER` × 1 |
| Write before parent registration, register before join | false | yes | `MAIN_SCALER` × 1 |
| Parent absent throughout | false | no | `MAIN_SCALER` × 1 |

**Why replies mislead.** In `media-server.elf` (`1f3a45553139`), a false
pipeline-manager result at `0x48ec2` enters the resource path. The server
can cache the serialized `avSink` contents there and still return that
original false result (`0x49030`, `0x491d4–0x491f4`). Owner acceptance is
saved before the replay send (`0x4b808–0x4b81c`, `0x4ba04`, `0x4bc24`).
Neither reply tells the app to retry or confirms the role change.

**Isolation.** A separate guest case joined two children to one parent.
Both were sent the same command. Detaching both via `resetOwnerPipeline`
left zero children and one cached entry. The server sent it to a later
child, too. It skipped the child of a separate parent. This route
needs a dedicated HDMI 4 parent, with HDMI 1 outside that group.
In `libresource_mgr.so.1.0.0` (`241500b9b1ad`), the vtable at `0x4b7e4`
binds lookup, registration and association to `0x10c78`, `0x1f224` and
`0x12064`. Association updates membership and the child's owner at
`0x120b6–0x120c8`. Detachment changes them at `0x12b9a–0x12bc6`.

**Delivery order.** The idle parent supplied no hold. The server reads
the child's own foreground flag (`0x5bfaa`) and replies at `0x5c112`.
The resource client (`5f731199a4af`) dispatches private and foreground
callbacks at `0x1142e` and `0x11e78` or `0x12166`. The two messages could
stay in order on one bidirectional connection. The C1 hub (`fe05e830674f`,
`0x20538–0x20732`) also supports separate directions. In
`libluna-service2.so.3` (`e731f7ab993d`), a new service-name lookup can
queue the private command (`0x1d412–0x1d5a6`) while the status reply uses
the existing request connection (`0x14744–0x1474e`, `0x1b7e6–0x1b7ec`).
The saved traces do not identify which case applies to this child.

**App access.** The [saved permission check](../device-tests/c1-journal.md#hdmi-4-secondary-selector-read-only-check)
shows no coverage for a direct media-server cache write. In `libcbe.so`
(`2eb542f9011c`) the ordinary media player's `SetSink` parameter reaches
its own client (`0x32adeb6–0x32ae03e`, `0x32a81ee`). The external-input
player (`0x3296eac–0x32970f6`) has a return-zero stub at the same virtual
slot (`0x5361e04 → 0x327af3c`). The Starfish `setSink` event is an incoming
command for its own player (`libplayerAPIs.so.1`, `0b0f665415e6`,
`0xad16c–0xad170`, `0x6492c–0x6493e`). Neither is a demonstrated writer
for an independent physical HDMI child.

**Scope and remaining evidence.** The guest modeled registration IDs,
sender bindings, callback dispatch, foreground state and transport. It
tested both returns of the missing pipeline-manager method. It used the
saved resource settings (`umediaserver_resource_config.txt:340–358,437–440`)
and the earlier video fixture. It did not open HDMI, check live permission,
grant resources or display video. The two missing providers were
[collected and checked separately](#can-the-c1-media-client-prime-the-hdmi-4-parent).

Private replay command
`python -B build/phase-2/c1-hdmi4-cache-replay-20261212-001/cases.py`
passed six startup cases and the isolation check. SHA-256 prefixes in that
directory are `ebbe252b4871` for `cache.py`, `e9e5c75114bb` for `cases.py`
and `77d78087d52c` for `results.json`. Preserve the receipt when replaying.

##### Can the C1 media client prime the HDMI 4 parent?

**No for the tested registration-only sequence.** The
[two C1 libraries](../device-tests/c1-journal.md#c1-media-client-and-pipeline-manager)
separate two queues. An idle media client keeps the command locally.
Only a command received by the server for the child's parent can populate
that parent's cache. All results below are offline on the 03.53.45 reference
firmware. The owner and child are synthetic. The
[port-4 selection check](#hdmi-4-startup-replay) remains separate.

| Input to the offline replay | Parent cache entries | Video role at preparation | First request | Separately formatted output |
|---|---:|---|---|---|
| Register parent, call idle client `setSink`, join child | 0 | 2 | `MAIN_SCALER` × 1 | `MAIN` |
| Supply command directly to server for that parent, deliver before foreground | 1 | 4 | `SUB_SCALER` × 3 | `SUB0` |
| Same server input, hold delivery through preparation | 1 | 2 | `MAIN_SCALER` × 1 | `MAIN` |

The descriptor still read `MAIN` at preparation in all three cases.
The early change was the role read by the request builder at `0x12dac`.
The guest separately invoked the formatter at `0x13a2c`. No grant or
visible picture follows from either observation.

**Why the server control works.** In `media-server.elf` (`1f3a45553139`),
`registerPipelineCommand` registers with the resource manager at `0x5537c`.
That leaves the pipeline manager's active map empty for this ID.
In `libums_pipeline_mgr.so.1` (`afb6530e2b08`), virtual slot `+200`
at `0x3f8a4` calls `setSink` at `0x182c0`. The lookup in the map at
`+0x88` misses (`0x2452c–0x2454e`) and returns false (`0x182d4`).
The server then looks up the **same ID** with the resource manager
(`0x48eb6–0x48ed6`) and caches the command at `0x49030`. Both server
controls returned false and both owner associations succeeded.

**Why the client misses that parent.** The `libumedia_api.so.1` constructor
(`92701164e78e`, `0xa6ce–0xa6dc`, `0xa74e–0xa77c`) starts with an empty
media ID, state 0 and an empty queue. `setSink` uses this client's own
ID and returns 1 even when dispatch queues the call in states 0 through 2
(`0x16888–0x1693a`, `0xad00–0xad96`).
The server's `attach` checks a separate table of managed sessions
(`0x2e05e–0x2e0d6`). For the registered-only ID it returned false and
reported detachment. The client attempted subscription on the echoed ID
but left the setter queued (`0x159e8–0x15c04`). The
[permission receipt](../device-tests/c1-journal.md#hdmi-4-secondary-selector-read-only-check)
shows no direct `com.webos.media/setSink` coverage for either probe.

**Managed preload is a different case.** Load and preload replies rewrite
the queued ID and send `setSink` before subscribing (`0x15120–0x151ba`,
`0x15644–0x156d0`). In the client replay, a subsequent load included
the managed ID only after `preloadCompleted` (`0xf21c–0xf230`,
`0x15f6e–0x15fdc`). The server dispatches to the pipeline manager at
`0x2d50a` or `0x2f5aa`. Even when given the registered-only ID directly,
the manager's load lookup missed and took the fresh pipeline path
(`0x1ce70–0x1ce78`, `0x1d19c–0x1d1a4`). It copied the pipeline's own ID
into the result and indexed it before load or preload
(`0x1cc42–0x1cc7e`, `0x1cf90`, `0x1cca6`). For that ID the setter
reaches `Pipeline::setSink` (`0x182d0`). A false result would still
select that same ID for the resource lookup.

**Unknown for the app.** The managed checks modeled the pipeline process,
its ID, the dispatch handoff and the replies. They stopped at the call
into `libums_pipeline.so.1`. The [actual setter replay](#does-the-managed-pipeline-forward-setsink-to-the-hdmi-video-child)
later resolved its return. Physical HDMI ownership remains unknown.
The configured `media` executable is
`starfish-media-pipeline` (`umediaserver_resource_config.txt:340–358`).
The [known Starfish caller](#which-native-caller-registers-the-parent-before-hdmi-open)
selects fixed port 5. The [managed preload replay](#can-a-managed-preload-own-the-hdmi-4-video-child)
checks which parts of that association can work.

Private replay files under `build/phase-2/c1-hdmi4-media-libraries-20261212-001/`
are `api.py` (`cf1704424fdf`, four client cases, `api.json` `4e5664f8aeac`)
and `manager.py` (`53180eab994f`, six cases, `manager.json` `f2d415dcbb6a`).
Run `python -B build/phase-2/c1-hdmi4-media-libraries-20261212-001/manager.py`
to verify the saved manager results without rewriting them. Both guests
model transport and callback order. Neither tests bus access or runs HDMI.

##### Can a managed preload own the HDMI 4 video child?

**Verified offline on C1 03.53.45 for a supplied first record.** The server
accepted the video child under the preload ID and kept the association
through a matching load. **Unknown for physical HDMI 4.** The guest supplied
the managed ID as the first pipeline record of a fresh video sink. Getting
that record from an app-owned port-4 open remains unverified.

**What changed on 2026-12-12.** The [previous client test](#can-the-c1-media-client-prime-the-hdmi-4-parent)
supplied a preload reply. This replay ran the server's preload and load
handlers, the video sink's open and builder, and the proxy's ownership
request after registration. It used the ID returned by the server.

| What the guest varied with matching IDs | Server sends to the video child | First request | Separately formatted sink |
|---|---|---|---|
| Preload payload contains `option.avSink` only | None | `MAIN_SCALER` × 1 | `MAIN` |
| `Pipeline::setSink` returns true | None | `MAIN_SCALER` × 1 | `MAIN` |
| Returns false before the child joins, replay delivered early | One cached command | `SUB_SCALER` × 3 | `SUB0` |
| Returns false after the child joins, command delivered ahead of the pending foreground reply | One direct command | `SUB_SCALER` × 3 | `SUB0` |
| Returns false before the child joins, delivery held through preparation | One cached command | `MAIN_SCALER` × 1 | `MAIN` |

Both returns of the missing `Pipeline::setSink` were **modeled**. The guest
gave the player no separate side effects. The after-join success required
delivering the command ahead of an earlier status reply in the guest.
At preparation the successful cases had role 4 while the descriptor still
said `MAIN`. The formatter was invoked separately. No scaler was granted.

**Evidence for the same ID**

- In `media-server.elf` (`1f3a45553139`), preload passes the manager's ID to
  resource registration with the managed flag set (`0x2f5aa–0x2f5e2`) and
  to the reply (`0x2f804–0x2f828`). The guest checked the actual record,
  including byte `+112`, independently of the reply.
- `video-sink.elf` (`61fcee10303e`) copied the first ID at `0x8c38–0x8c44`
  and built a video proxy at `0xae8a–0xaf20`. In `libav-proxy.so.1`
  (`bcbd9740e258`), the constructor saved the ID at `0x5848–0x5854`.
  The block at `0x712e–0x7158` proposed it as owner and requested status.
  The server's resource lookup runs only on a false pipeline result
  (`0x48ec2–0x48ed6`). An accepted owner alone cannot select SUB.
- In `libumedia_api.so.1` (`92701164e78e`), the completion check compares
  the ID length and bytes (`0xf068–0xf116`). Only the matching event
  reached state 4 (`0xf216–0xf230`). A missing ID and a same-length
  mismatch both left the subsequent load without a media ID.
- With a matching ID, `libums_pipeline_mgr.so.1` (`afb6530e2b08`) also
  requires process state `media_preloaded` (`0x1ce70–0x1cea4`). Another
  state reached fresh dispatch, where that control stopped. A match reused
  the pipeline at `0x1cf90`. The server skipped re-registration at
  `0x2d50a–0x2d514`. The original resource record still held the child
  and any cached command.

**Which player gets the option?** The guest recorded `option.avSink` in
the payload reaching pipeline configuration at `0x1cc3e`. Separately,
in `libplayerAPIs.so.1` (`0b0f665415e6`), Starfish preload runs its parser
at `0x43c64`, saves the sink at `0x4166a–0x41676` and maps `sub_video`
to role 4 at `0x42a46–0x42a5c`. Its player can apply the stored sink to
its own proxy (`0x4a442–0x4a470`). The [known UTP path](#what-does-the-native-callers-fixed-port-5-select)
still selects port 5. The [fresh frontend path](#does-the-stock-hdmi-caller-supply-a-registered-parent)
can retain an ID and [resolve port 4](#hdmi-4-startup-replay), but no
permitted caller was shown to join those steps.

**Follow-up.** The [actual setter replay](#does-the-managed-pipeline-forward-setsink-to-the-hdmi-video-child)
resolved the simulated branch above. The preloaded setter returns true.

Private command
`python -B build/phase-2/c1-hdmi4-managed-owner-20261212-001/managed.py`
passed eight cases. SHA-256 prefixes are `289e9792b54a` for the guest
and `4c7d1b847d88` for `results.json`. The guest modeled process creation,
state and notifications, app lifecycle, configuration defaults, IPC,
successful child registration, the first record and callback timing.
No TV contact, live permission check, HDMI acquisition or playback.

##### Does the managed pipeline forward setSink to the HDMI video child?

**No on the tested C1 path. Close the managed preload route.** On
2026-12-12 the [collected pipeline library](../device-tests/c1-journal.md#c1-pipeline-setter-library)
replaced the modeled setter return in the ARM guest. Even with the
managed ID supplied to a fresh video sink and ownership accepted, the
server cached zero commands for the owner and sent zero private commands
to the child. Its first request was `MAIN_SCALER` × 1 in all five cases.

| When the client selected secondary | What the C1 pipeline did |
|---|---|
| Preload reply pending | The client released the setter on the reply. The pipeline kept it queued through `preloadCompleted`. |
| Preloaded, before the child joined | The child reached its first request while the setter was still queued. |
| Preloaded, after the child joined | The guest allowed load to complete before the child's first request. The command went only to the player. |
| Loaded, before the child joined | The player received the only outbound setter call. No owner cache entry existed on join. |
| Loaded with the child joined, simulated player send failure | The setter still returned true. The server sent nothing to the child. |

**The two queues have different recipients.** In `libums_pipeline.so.1`
(`c6caece1286c`), `Pipeline::setSink` stores `setSink.avSink` and compares
the process state to `media_loaded` (`0x31692–0x31710`). A preloaded
pipeline queues a command for itself and returns 1
(`0x31728–0x31780`, `0x18224–0x18272`). This return travels through
`libums_pipeline_mgr.so.1` (`afb6530e2b08`, `0x182c0–0x182d0`).
`media-server.elf` (`1f3a45553139`, `0x48ec2–0x48ed6`) skips the
resource-manager lookup that could have populated the owner's cache.
The earlier SUB cases depended on a simulated false return here.

**Where the command goes.** The recorded `/preload` and `/load` payloads
were identical and contained no secondary command. On `loadCompleted`
the pipeline reads the stored value and calls its setter again
(`0x31c18`, `0x33dd4–0x33e16`). After successful serialization the loaded
setter sends to its own process at `com.webos.pipeline.<id>/setSink`
(`0x318a6–0x318c4`). Its return follows serialization, independent of
the send result (`0x317b6–0x317c8`, `0x3187a–0x3188e`, `0x31780`).
The response callback reads the message and returns 1 (`0x1769c–0x176a8`).

On the inspected launch path, the service name uses the same managed ID
(`0x1e2c6–0x1e2ee`, `0x1e32e–0x1e342`). In `libplayerAPIs.so.1`
(`0b0f665415e6`), Starfish uses that suffix for its player and preload
event (`0x2feee–0x2ff38`, `0x672ca–0x672d4`). Its setter targets that
player's own proxy (`0x64928–0x6493e`, `0x46c7e–0x46ca0`, `0x4a442–0x4a470`).
No second delivery to the separate HDMI video proxy was found.

**Scope.** The guest ran the C1 configure, preload, load, state event,
setter and queue routines with the earlier client, server and child.
It modeled the process and IPC, app state, accepted schema updates using
the C1 field merge, completion events and the initial sink ID. The
Starfish recipient was inspected statically. There was no physical
HDMI open, grant or picture. A different app-permitted caller reaching
the physical child before preparation remains an open question.

Private command
`python -B build/phase-2/c1-hdmi4-pipeline-setter-20261212-001/setter.py`.
SHA-256 prefixes are `c6c57f17ab5e` for the guest and `51743e2e7f6d`
for `results.json`.

##### Can the app select SUB0 directly on the video child?

**No working app route in these C1 03.53.45 replays, 2026-12-12.** We
targeted the registered video connection itself after the
[managed parent](#does-the-managed-pipeline-forward-setsink-to-the-hdmi-video-child)
failed to forward the command. All 15 ordinary cases requested
`MAIN_SCALER` × 1 first. Only the three controls that supplied the command
directly to the initialized child requested `SUB_SCALER` × 3 first.

| What changed in the ARM guest | First-request evidence |
|---|---|
| Use the child's own ID for `setSink` before association, after accepted association or after rejection | In `media-server.elf` (`1f3a45553139`, `0x48c38`), the pipeline manager missed the video ID. The server looked up the resource record (`0x48ed6`), counted its children (`0x48ee0`) and cached one command on that record for its own children (`0x49030`). It returned false and sent zero commands to the target itself. Knowing the exact ID cannot fix this delivery path. |
| Build a fresh video child using `NormalWindow`, `NoWindow` or `InitialWindow` | `video-sink.elf` (`61fcee10303e`, `0xa840`, `0xadc6–0xadfc`, `0xb136–0xb164`, `0xaf0a–0xaf20`) built proxy kind 200 with window 400, 401 or 402. An unrecognized `SubWindow` control fell back to 400. In `libav-connector.so.1` (`c7cffeb1437f`, `0x1930c`, `0x12092–0x12094`) all started at role 2. Only 400 added a surface (`0x1933c–0x19386`) and waited for foreground after render. Types 401 and 402 queued the connection on render alone. |
| Deliver the app's foreground window class to that video connection | The server's `setAppWindowTypeCommand` (`0x4d348`, `0x4d8fc`) sent the class through `updateStatus`. The client (`5f731199a4af`, `0x11ae0`) reached `libav-proxy.so.1` (`bcbd9740e258`, `0x6cd8`). Compared with `card`, `overlay` and `floating` added `OVERLAY_VIDEO` × 1 alongside MAIN. Results held with and without the TV policy callback (`0x4d90c–0x4d924`). With it, `ResourcePolicyTV::setConnectionExtraStatus` recorded the app's status in `libresource_mgr.so.1.0.0` (`241500b9b1ad`, `0x31dec`). |
| Carry the secondary type inside `videoInfo`, directly or wrapped in `avSink` with `sink` set to `SUB0` | The sink's `setVideoInfo` (`0xa27c`, `0xa4ee–0xa514`, `0xa59c`) sent both payloads through `setDecodeInfo` (`0x60cc` in the proxy). The connector stored them intact at video offset +100 (`0x1dad0`, `0x121d0`). Role at +60 was still 2 at preparation (`0x12dac`). |

**Positive controls.** For each of the three window types, invoking the
child's secondary callback locally after initialization and before render
changed the role to 4. We ran the first queued callback (`0x1bf60`)
immediately, without delaying it for another event. The
[earlier formatting check](#hdmi-4-startup-replay) mapped that role to
`SUB0`. The saved `compat.api.json` in `admission-permission-20261112`
lists the resource client's command callback under `private` (line 1047).
The [app role](../../scripts/hdmi-window-installed-role.cjs#L15-L23) and
[selector check](../device-tests/c1-journal.md#hdmi-4-secondary-selector-read-only-check)
establish no app permission to deliver that callback to the HDMI child.

The guests used synthetic app, session and window IDs, simulated IPC,
resource client readiness and event dispatch. The construction cases ran
the sink parser and both proxy and connector constructors. Physical port
selection remains a [separate replay](#hdmi-4-startup-replay). No case
opened HDMI 4, obtained a grant or exercised a live display.

Private runs used `python -B` with each script below under `build/phase-2/`.
The columns give SHA-256 prefixes for the script and saved receipt.

| Script | Script hash | Receipt and hash |
|---|---|---|
| `c1-hdmi4-direct-child-20261212-001/direct.py` | `599bfc203130` | `results.json` · `7720d2affae8` |
| `c1-hdmi4-window-types-20261212-001/windows.py` | `8a926d1457ed` | `results.json` · `5d756b01e7c3` |
| `c1-hdmi4-direct-child-20261212-001/window.py` | `2ba67865279c` | `window.json` · `da02943aecc3` |
| `c1-hdmi4-direct-child-20261212-001/window_policy.py` | `c06012ee4af5` | `window_policy.json` · `1ac6a91200da` |
| `c1-hdmi4-video-info-20261212-001/video_info.py` | `b58a0bd92d17` | `results.json` · `4f53e5d746d9` |

##### Does the HDMI plug-in's sub-scaler request select the video child's role?

**Verified offline on C1 03.53.45.** The earlier review followed the
service's availability reply as far as the input element. Following both
directions in the saved binary identifies an internal driver rule and
audio/resource updates. The path gives no app-controlled write to the
AV connector role read by its first scaler request.

| Step | Evidence in the saved firmware |
|---|---|
| Where the message starts | In `video-hdmi.elf` (`f6b8e5c055b4`), `HdmiVideoControl::periodicTask` calls the scaler-mode rule at `0x405e4`. A change in that rule dispatches to `HdmiVideo::requestSubScalerResource` at `0x3ec10`. It sends an element message named `subScalerResource` with a Boolean `requestSubScaler` at `0x38ec2–0x38f5a`. |
| What the watcher does | In `libextinput-service.so.1.0.0` (`7e497c76c377`), `WatcherHDMI::cbSubScalerResource` calls `_ctrlDualResource` through slot `+0x17c` at `0x85556–0x8555c`. The relocated watcher slots resolve its arguments 32 and 512 to `_ctrlRes4HDMI` and `_ctrlRes4AudioDual` (`0x826c4–0x826d2`, `0x82754–0x82760`). Those branches initialize audio input and decoder state (`0x88f0a–0x88f3c`, `0x89db2–0x89de6`). |
| Where the reply lands | The watcher calls `setSubScalerRequest` with resource-conflict state (`0x85684–0x856c4`). The controller inverts that Boolean and calls `setSubScalerAvailable` on `video-hdmi` (`0x64d48`, `0x64db4–0x64e02`). The plug-in stores it in the driver's scaler-mode rule at byte `+5` (`0x36f0a–0x36f1c`). The AV video connector reads a separate role at `+0x3c`. The stored availability flag gives no evidence of a secondary grant or a `SUB0` route. |

##### When does HDMI signal mode block video notifications?

**Verified offline on C1 03.53.45.** The input plug-in can withhold
signal and video information when a mode needs the secondary scaler
and the driver sees it as unavailable. In `video-hdmi.elf` (`f6b8e5c055b4`)
the periodic task checks high frame rate, scaler mode and notification
in order (`0x405dc`, `0x405e4`, `0x4060a`). For a pending good signal,
request byte +4 set and availability byte +5 clear, the notification
routine returns −1 at `0x3e378–0x3e384`, `0x3e458–0x3e45c`, before
either downstream call (`0x3e3da`, `0x3e3e2`).

| Simulated timing and mode | Unavailable | Available |
|---|---|---|
| Fixed 3840×2160 at 60 Hz or 1920×1080 at 120 Hz | Both calls | Both calls |
| Fixed 3840×2160 at 120 Hz | Neither call | Both calls |
| 1920×1080 at 60 Hz with VRR or FreeSync mode 2 or 3 | Neither call | Both calls |

The high-frame-rate test requires width ≥3840, height ≥2160 and raw
frequency 771–1250 inclusive (`0x3e9b0–0x3ea08`, conversion at
`0x3977a–0x3978c`). The scaler rule also considers width above 4096 and
the game-mode flags (`0x3ec14–0x3ecb2`). The 26 cases paired 13 synthetic
inputs with both availability values and stopped at the notification
sites. We did not measure the PS5 or laptop flags during the handoff.
This constraint neither selects the child role nor establishes a
one-input hardware limit. The [allocator replay](#two-hdmi-receivers-in-the-c1-allocator)
also leaves physical routing untested.

Private command `python -B build/phase-2/c1-hdmi4-signal-gate-20261212-001/signal_gate.py`.
SHA-256 prefixes are `e3a862415f01` for the guest and `3810f707373a` for
`results.json`.

##### Can the registered display services select SUB0 before acquisition?

**No such path in the checked C1 services, 2026-12-12.** The
[live registrations and file hashes](../device-tests/c1-journal.md#display-providers-on-the-c1)
identify three distinct services. The permission entry for
`com.webos.service.tv.display/setSubWindowMode` in the saved
`compat.api.json` (lines 3304 and 5454) matched no exact registered
service in this snapshot. No mapping from that name to either display
service was established.

| Service under `com.webos.service` | What the matched C1 code does | Consequence for HDMI 4 |
|---|---|---|
| `utp.display` | The installed `/etc/palm/utp/services/display.broadcast.json` (lines 2–10) selects `broadcast.bypass`, alias `display`. The reconstructed root method table contains only `freezeDTV`. | No window or sink setter in that table. |
| `legacybroadcast.display` | All five exported display-window routines in the matched DVB binary return zero immediately. [Addresses](#does-the-legacy-display-setter-change-the-window) | No child selection or role update in those implementations. |
| `videooutput` | `VideoService::doConnect` looks up the supplied sink at `0x6fd58–0x6fd64`. The SUB name check at `0x6fda4–0x6fdbc` can call `setDualVideo(true)` (`0x652e4`) before output connection at `0x6fdd8–0x6fdea`. | This branch already needs a selected sink. It supplies no early role to the [connector preparing the scaler request](#hdmi-4-control-and-selector). |

**Offline verification.** The saved `utp-dvb.elf` selects the factory for
`broadcast.bypass` at `0x4857d8–0x4857fe`. The ARM guest constructed
that service with the factory at `0x48839c`, ran its generator
(`0x492e2c` → `0x5668d6` → `0x4c44c6`) and read the root method table
from `Service::get_methods` (`0x4c47a8`). The stock table had one entry
with callback `0x4934dc`. A synthetic extra name produced a second entry.
An empty methods array produced no category. We stopped at `0x4c488a`
before timer setup, without registering on Luna or invoking a display
method. The saved G4 OLED77G4WUA 03.11.20 root filesystem contains a
byte-identical display configuration at the same path. Its
[secondary placement logic](#saved-g4-receiver-and-scaler-comparison)
is a separate comparison.

The output review reuses the saved `hdmi-videooutput-handler-offline-20261117-001/raw/findings-final.json`
(`e8649869cd65`, lines 177–182). An already active sink can be disconnected
and replaced at `0x702cc–0x702e2`. This is consistent with a handoff,
but the [browser trial](../device-tests/c1-journal.md#browser-hdmi-pair--40-second-retry)
did not establish its cause. No physical input, live method admission,
scaler request or grant was tested in this review.

Private replay `python -B build/phase-2/c1-display-provider-20261212-001/offline.py`
checks all three device receipts, matches the three executable hashes,
reconstructs the tables and checks the five legacy Thumb bodies.
SHA-256 prefixes are `b5fdd2024ebb` for the guest and `c5be3c35a56b`
for `offline.json`. The guest compares reruns against that receipt.

##### Does the legacy display setter change the window?

**No in the two saved implementations.** The saved policy receipt contains
an exact native-probe rule for `tv.display/setSubWindowMode`. The saved
legacy ATSC (`7d6ed117b10a`) and DVB (`aca6401ce435`) implementations of
`interface_display_setSubWindowMode` immediately return zero
(`0x4d92e4`, `0x68f174`). The corresponding sub-window properties and
dual-window mode exports also immediately return zero
(`0x4d9374`, `0x68f204`, `0x4d92f4`, `0x68f184`). In the
[registered DVB provider](../device-tests/c1-journal.md#display-providers-on-the-c1),
`setSubWindowShape` (`0x68f178`) and `getActiveVideoWindow` (`0x68f1d8`)
have the same four-byte body as the three other window exports.
[Permission and registration receipt](../device-tests/c1-journal.md#live-tuner-and-secondary-output-read-only-checks)

##### Does the saved browser call the display window-mode setter?

**Offline result on C1 03.53.45.** The saved `libcbe.so`
(`2eb542f9011c`) has the `luna://com.webos.service.tv.display` prefix
at `0x4872140`. It is entry 1 of the URL builder's table, at
`0x52a6864`. The builder loads the base at `0xb46606`, indexes it using
the caller's service enum at `0xb46608`, and appends the method at
`0xb46644–0xb46652`. A bounded Thumb immediate-branch scan of the
builder at `0xb465c8` and its known veneer at `0x3061abc` found 38 direct
call candidates, with no call setting the service argument to 1. The
known HDMI caller at `0x328db32–0x328db36` was present and selects entry
6, UTP extinputs. The image contains no literal `setSubWindowMode`. This
search covers the saved binary's direct paths through that builder.
Other callers that construct URLs outside it remain unknown.

The [first hub lookup](../device-tests/c1-journal.md#display-provider-hub-lookup)
closed before its query. The [completed provider check](#can-the-registered-display-services-select-sub0-before-acquisition)
distinguishes the compatibility name from the services actually observed.

##### Reopen gate for HDMI 4 and the tuner

Find an app-accessible way to acquire the secondary scaler
for an owned physical source. An initial secondary grant or a move that
verifiably releases the main scaler before the other source opens would give
a distinct trial. The device pass condition is independently advancing
physical HDMI 4 and built-in tuner pictures.

## Two built-in DVB channels

A read-only model query identified this C1 as **OLED55C14LB** running
**03.53.45**. LG lists this model without Multi Tuner support. The German
OLED55C11LB is a separate C1 variant that LG lists with two tuners.
A trial on this TV cannot assume two independent RF tuning paths for channels
on different frequencies. [Model receipt](../device-tests/c1-journal.md#built-in-tuner-model-identification) · [LG OLED55C14LB specifications](https://www.lg.com/gr/tileoraseis/lg-oled55c14lb) · [LG OLED55C11LB specifications](https://www.lg.com/de/tvs-und-soundbars/oled/oled55c11lb/)

**Same multiplex remains a candidate.** In the saved DVB backend
(`legacy-broadcast-dvb.elf`, SHA-256 prefix `aca6401ce435`),
`CM_IsTuneSameChannel` compares the front end's current frequency with the
requested channel's frequency (`0x40aabc`, `0x40ab28–0x40ab36`).
`CM_TuneDigitalChannel` checks that result at `0x461656–0x46165c` and has a
dedicated same-multiplex branch at `0x46180c–0x461860`. Its callee looks up
the existing pipeline ID and tuner port (`0x460cbe`, `0x460cd8`). It calls
`CM_SetPids` for that pipeline (`0x460dea–0x460dfa`), which can program its
audio and video PIDs through `CM_SetAudioVideoPIDs` (`0x3f23f6–0x3f2400`).
That approach retunes the selected playback path within a multiplex. A
separate path that attaches another service and acquires a decoder is
**unknown**. [Offline comparison](#same-multiplex-watch-comparison)

Playback requires its own resources. The legacy channel change reaches
`API_TVPipelineMng_PlayAction` at `0x195780`. `PipelineMgr_PlayPipeline`
requests resources before starting the pipeline (`0x673aca`, `0x673ae0`).
The usual app preview has no evidenced early secondary assignment and its
separate sink selector has zero group coverage for both probe identities.
Two logical `broadcastId` replies or a same-frequency tune do not establish
two independently advancing pictures. [Tuner placement evidence](#tuner-secondary-allocation)

For a same-multiplex trial, first establish a second app-owned watch path
with its own decoder and a secondary output while the first stays live.
The two services must be distinct and share the same RF multiplex. A
successful TV trial must show both moving inside MultiView and leave the
first advancing after the second closes.

### Tuner sharing and same-app ownership

The installed config returned `false` for `tv.hw.supportDualTuner`,
`tv.hw.supportTripleTuner` and `tv.hw.supportNewDualTuner`. In the DVB
backend, frontend pre-initialization calls the tuner-count check before
creating frontend tasks (`0x21f082–0x21f088`). The count check consults the
model's dual- and triple-tuner flags (`0x56cade–0x56cafc`, `0x3a9e60`,
`0x3a9ea0`). This ties the hardware configuration to the running firmware's
initialization path. [Read-only receipt](../device-tests/c1-journal.md#built-in-tuner-model-identification)

- **Tuner sharing is an explicit allocator operation.** In the saved C1
  `tvrm.elf` (SHA-256 prefix `82b6ef471b79`), the transaction setup evaluates
  `_PM_NeedToShareTuner` and stores the result in its working records
  (`0x4b550–0x4b558`). The non-dual branch returns true
  (`0x440d8–0x440ea`). The sharing decision gives no evidence of a second
  video decoder or of two successful watch allocations.
- **Foreground priority is app-wide in the traced decision.** The allocator's
  screen lookup reads the pipeline's app ID and calls `is_foreground_app_id`
  (`0x42e4a–0x42e58`, also `0x42d88–0x42d94`). Separate window IDs inside one
  app cannot distinguish two panes for that check. The DVB reconnect branch
  separately looks up an existing output connection before reconnecting it
  (`0x195420`, `0x19630c`). A new app window alone supplies no such connection.
- **Status must be tied to the individual session.** In `utp-dvb.elf` (SHA-256
  prefix `745ff06f5eef`), `getCurrentVideoInfo` reads the global active
  broadcast ID (`0x52ab3e–0x52ab8e`), and `bind` resolves an existing
  broadcast (`0x51cba6–0x51cbb8`). The successful tune reply can update which
  broadcast is active (`0x5efedc–0x5eff4c`). The corresponding `inactive`
  hook returns without stopping playback (`0x5d42b4–0x5d42c8`). Changing the
  active ID therefore does not prove the earlier decoder stopped. For an owned
  session, `getChannelChangeStatus` reads `broadcastId` (`0x52b0f4`). Such a
  callback would need a matching backend decoder grant and visible motion
  to establish simultaneous playback. Runtime admission and response
  coverage for that subscription remain **unknown**.

### Can the allocator forecast a second channel?

**Candidate for an isolated host test.** The saved `tvrm.elf` registers
`simulateResource` at `0x96098`. The handler parses input, purpose and channel
information (`0x651f8–0x6521e`). It enters simulation mode, registers a
conflict callback, runs the regular resource request on a temporary pipeline,
reads the result, restores the callback, and exits simulation
(`0x65224–0x652ea`). Entering simulation copies resource and pipeline state
(`0x4e166`, `0x4e16a`, `0x4bb74`, `0x427ec`). The mode flag is shared within
the allocator process (`0x48fe0`). Keep this investigation off the running TV.

The comparison to reproduce is one already allocated watch session and a
distinct second service on its multiplex, with a different-multiplex request
as a control. Check whether the allocator forecasts a second decoder without
reclaiming the first. A forecast would answer the allocation question for the
test fixture. App ownership, separate output placement and actual simultaneous
playback would still require independent evidence.
[Offline comparison](#same-multiplex-watch-comparison)

#### Isolated host run

The saved C1 ARM executable ran in Unicorn 2.1.4 on Windows. The guest
had no OS or device transport. The harness loaded the retained ARM C++
runtime for selected container routines and supplied host implementations of
memory, logging and single-thread synchronization imports. Unhandled imports
stop the run.

- **Simulation setup verified.** The executable completed the ELF
  initializers and `API_RM_InitializeRM`. Its native simulation setup made
  five state copies, and the mode flag read back as `1` on entry and `0`
  after exit.
- **First-watch control incomplete.** A synthetic DVB watch request reached
  `_PM_GetVisibleTuner` via `0x4b528`. The seven tuner inventory bytes in
  the sandbox were all zero at `0x438d0`. The selector returned zero before
  the resource-list builder and the request returned `-1` with an untouched
  output buffer. This run had no device resource inventory. It supplies
  no result for decoder contention on the TV.

The runner and receipts are under ignored `build/phase-2/c1-tuner-simulation-host/`.
`simulation.json` SHA-256 prefix `e27dbbfab8ba`; `first-watch.json` SHA-256
prefix `70cc8a2effe7`. Run `python build/phase-2/c1-tuner-simulation-host/run.py simulation`
or use the `watch` mode for the first-watch control. The latter exits with
status 1 when the control produces no resource list.

#### Replay with C1 tuner counts

The allocator resolves the provider registered for the resource kind
(`tvrm.elf` `0x47fb8–0x48028`). The DVB backend registers handled kinds
at `0x6791e8`. The saved client library handles a `getData` query with
`queryType:getPhysicalResourceNum` (`0x7394–0x73c8`). A bounded device read
joined the registered service to the legacy DVB executable and retained only
numeric counts. The tuner kinds `0–2` reported `1`, `0`, and `0` for the
DTV input. [TV receipt](../device-tests/c1-journal.md#built-in-dvb-resource-inventory)

The host runner replays the pinned response at the two resource-query
boundaries (`0x27c74`, `0x29168`) and rejects a missing input or kind. With
these counts the allocator reached `MRCCalcVdecResources` at `0x46cd2`.
The initial replay stopped at `__newlocale`
(`first-watch-with-inventory.json`, SHA-256 prefix `015be8994d37`).
The completed sandbox loads retained ARM libc, initializes its single-thread
C locale and static TLS, and binds the matching C++ stream functions. It
registers the saved provider locally as both a valid client and the handler
for those resource kinds. That enables the bulk tuner selection
(`0x42524`) and the scalar capacity check (`0x4975c`).

The calculator's embedded H.264 table (file offset `0x7d80`, library SHA-256
prefix `f7e86c495370`) charges one `VDEC` unit for 720p30 and two for its
1088p30 profile. These are per-profile costs. The watch comparison uses the
firmware's default request configuration for synthetic channel identities.

#### Same-multiplex watch comparison

The saved C1 03.53.45 TVRM code ran in separate guest processes per case.
The harness used the C1 DVB inventory and submitted two distinct pipeline
IDs and window IDs under one synthetic app ID. Paired runs committed the
first request in the guest, copied its state through TVRM's simulation
entry point, and then submitted the second request. Physical channel and
transport ID held constant for the same-multiplex case. The service ID
changed. The comparison reached no TV transport or physical playback.

| Fixture | Native allocator result |
| --- | --- |
| First watch with saved inventory | Status `0`. The returned acquire list reports `ADTU` index `0` and `VDEC` index `0`. The guest committed the first pipeline. |
| Different service on the same multiplex | Status `-1`, empty acquire list. At `0x4dc62–0x4dc86` the allocator saw one `ADTU` available in total, one used, and one requested. The first pipeline's resource table stayed intact. |
| Different service on another multiplex | Status `-1`, the same tuner capacity check, and only the first pipeline retained. |
| Same service with a new pipeline ID | Status `-1`, the same tuner capacity check. A second ID alone does not enable tuner sharing. |
| Same-multiplex second service alone | Status `0` and `VDEC` index `0`. |

The caller-facing index is the first set bit written into the resource list
at `0x47caa–0x47cba`. The internal pipeline table also contains decoder
configuration rows. Read the returned acquire entry for its index. In the
paired cases the raw simulation flag remained `1` (`Possible_NoConflict`).
The stock handler explicitly maps a failed request with that flag to `6`
(`Impossible_Conflict`, `0x652c0–0x652d8`, `0x653d0–0x65408`).
The actual request and resource list show why the raw flag alone is
insufficient.

In the saved DVB backend, the normal play path calls
`Pipeline_RequestAllocateResource` before `Pipeline_Play`
(`0x673aca–0x673ae0`). Its resource-manager skip check returns zero
(`0x65e83c`, `0x6752e8–0x6752ea`). The direct callers found for the
shared-pipeline list query belong to CI module detection and debug code
(`0x333e94`, `0x333f5e`, `0x57880a`). The PVR shared-pipeline registration
is reached from `DASY_StartRecordInTS` (`0x517e4e`). These leads establish
lookup and recording paths. An app-owned second watch entry remains unknown.

**Verified offline for ordinary `WATCH_NORMAL` requests.** The second
request needed another tuner allocation and failed before a second decoder
grant. The first allocation survived.
[Alternate DVB routes](#dvb-attachment-candidates)

Run the local `build/phase-2/c1-tuner-simulation-host/run.py` with Python and
one of the modes below. The runner and redacted receipts remain in that
ignored directory with the retained offline inputs.

| Mode | Receipt | SHA-256 |
| --- | --- | --- |
| `watch-with-inventory` | `first-decoder-grant-001.json` | `c0eaf8966a98fb59144d4dd75f5f91daede8a3041520bcc9112242cc7e339a31` |
| `same-multiplex` | `same-multiplex-001.json` | `9ea5f514abe937aaf1cf2716465b7d1e6bf3abd621dd25c15ca86e8f911b00fc` |
| `different-multiplex` | `different-multiplex-control-001.json` | `7abde3b0fa5a472671555911aa7f519680c1133a4a3b27e04b643ed5cabdb571` |
| `same-service` | `same-service-control-001.json` | `3d5d6dc4fa09fd8fecc28980caf6cc8fa696a0a109c91f426c74b9d7f25e1f71` |
| `second-alone` | `second-alone-control-001.json` | `245502618325b47983c3b54851d7573480b126c6c5d397a229652a517b266ad9` |

#### DVB attachment candidates

The follow-up ran on the saved C1 03.53.45 DVB and TVRM binaries. In each
paired run a normal watch committed `ADTU` index 0 and `VDEC` index 0
under the first pipeline ID. Separate guests ran each case. The first
pipeline's committed resource table matched before and after every check.
The copied simulation table also retained only the first pipeline after
each alternate watch request.

| Candidate | Offline result |
| --- | --- |
| `WATCH_DUAL_STREAM` in TVRM | Alone, it returned `VDEC` index 0 as the sole acquire entry. With the first watch allocated, same- and different-multiplex requests reached the same `G1_MSVC` capacity check and returned empty lists. The sandbox lacked a provider for that decoder bandwidth count. |
| `WATCH_VIDEO_NORMAL` in TVRM | The resource configuration lookup at `0x4b5c0–0x4b5c4` returned zero both alone and alongside the first watch. Both requests returned an empty list. |
| DVB dual-stream caller | The observer handles a 3D detection event and calls `tv_path_configDualStreamPipeline` at `0x1e9ad8`. The saved function at `0x1fda50–0x1fda5c` returned zero without calling pipeline setup. The isolated execution reached no dependency boundary. |
| DVB `setPipHotkey` caller | The saved function requires factory mode and multi-tuner capability before the action path at `0x1fc644`. The guest ran the native gate at `0x1fc610–0x1fc640` and its native capability check at `0x3a9eec–0x3a9f2c`. Replaying both C1 tuner flags as false caused the rejection in normal mode and in a synthetic factory-mode control. Neither probe reached the action path. |

The bandwidth diagnostic supplied eight synthetic units to the two decoder
bandwidth comparisons at `0x4dc66`. This carried the request past
`G1_MSVC` and `G1_H264` to the `VDEC` capacity check, which also lacked a
saved count. The diagnostic left the first pipeline intact and yielded no
grant. The zero counts in these decoder checks are sandbox gaps. The
decoder-only list and the DVB caller's lack of setup rule out
`WATCH_DUAL_STREAM` as an identified second tuner-service attachment.

`API_SDEC_Connect` first looks up a demux port under the supplied pipeline
ID (`0x584c64–0x584c8c`) and resolves or loads its transport path before
setting input configuration (`0x584cb4`, `0x584cda`, `0x584dac`). This
connects a pipeline that already owns a demux. The reviewed watch routes
provide no separate demux for a second service on the first tuner.
The route is parked pending a caller that establishes that attachment and
owns a distinct decoder. Physical playback of two channels remains
**unknown**.

The redacted `dvb-attach-candidates-001.json` receipt is in
`build/phase-2/c1-tuner-simulation-host/` with SHA-256
`3c5535ca95648780b56fca13e2d29f0b60b7d63247477326b09b7fe5a22dce02`.
The same local `run.py` accepts `dvb-callers` for the native entry checks,
or `same-multiplex --second-purpose dual-stream` and
`same-multiplex --second-purpose video-normal` for the alternate allocator
checks. Substitute `second-alone` for the matching isolated controls.
