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
- [System services and physical removal](#can-a-system-service-protect-sub0)
- [Split holders and reservation](#can-two-holders-protect-sub0) · [Native cleanup time budget](#native-cleanup-time-budget)
- [Video child ownership on parent loss](#video-child-ownership-on-parent-loss)
- [Which HDMI pipeline does the service monitor close?](#which-hdmi-pipeline-does-the-service-monitor-close)
- [Does GIBB stop the sink it loaded?](#does-gibb-stop-the-sink-it-loaded)
- [G4 secondary HDMI cleanup and C1 reuse](#can-the-c1-reuse-g4-hdmi-cleanup)
- [SUB0 source and reset at the processor mailbox](#sub0-source-and-reset-at-the-processor-mailbox)
- [Passive HDMI 1 timing on Home](#passive-hdmi-1-timing-on-home)
- [O20 inset processing](#o20-inset-processing)
- [What clears SUB0 mute with MAIN idle?](#what-clears-sub0-mute-with-main-idle)
- [SUB0 buffer use and close](#sub0-buffer-use-and-close)
- [GSC1 read controls, end interrupt and bus traffic](#can-gsc1-confirm-the-last-sub0-read)
- [SUB bus and frame-buffer flush](#does-a-frame-buffer-flush-retire-sub0)
- [Saved transaction traces and kernel events](#do-we-have-a-gsc1-transaction-trace)
- [Kernel handle lifetime and buffer reuse](#can-the-kernel-own-sub0-until-reuse-is-safe)
- [Permanent SUB0 pool ownership](#can-sub0-have-a-permanent-exclusive-pool)
- [Waiting client after media loss](#does-firmware-block-a-new-sub0-owner-after-client-loss)
- [HDMI 2 first-scaler assignment](#can-hdmi-2-select-sub0-during-setup)
- [HDMI 1 ownership and placement](#hdmi-1-ownership-and-secondary-placement)
- [Physical HDMI at managed load](#physical-hdmi-at-managed-load)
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

### Is there a separate capture route below TVRM?

**Candidate found, no usable independent HDMI capture established.**
OLED55C14LB 03.53.45, offline 2026-12-22. This follows the kernel and
firmware below the [Stage 28 allocator checks](#can-hdmi-1-supply-live-frames-while-hdmi-4-keeps-main).
Those purpose combinations and output taps were not rerun.
[Private audit](../build.md#separate-capture-routing-audit).

**GPS.** Kernel `10adace3603b` stores eight input records at
`0x1882528`, stride 72. All are named `VDEC0–VDEC7`.
`v4l2_gps_vidioc_enum_input` at `0x673c00` reads that table.
`s_input` checks the driver count at `0x675938–0x675940`, then stores
the selected index at `0x675958–0x675964`. This interface supplies
no HDMI jack selection. `DE_IO_SetCviVideoFrameBuffer` at
`0x644908–0x64490c` is a zero-return stub. No driver device was opened.

**Firmware source windows.** Image A `87f5f0cf1733` accepts source
command 0x52 through `0xb9eda → 0xb75c4`. Its jump table at
`0x50202320` chooses the destination row at
`0xb75f4–0xb7619`. Four fresh guests selected the same HDMI 1 port
with source windows 0, 1, 2 and 3.

| Source window | Pending row, base 0x3fffd7d0, stride 680 | Result |
|---|---|---|
| 0 | 0 | MAIN control |
| 1 | 1 | SUB control. No PiP enable was supplied |
| 2 | 1 | Reuses SUB's configuration row |
| 3 | 3, at 0x3fffdfc8 | Distinct pending row |

Window 3 has task `IPP3_TASK` at `0x7a690`. It waits on event 0x100
at `0x7a69f–0x7a6ab`, then calls the ROM entry at
`0x7a6d4–0x7a6d7`. In image A that reaches manager `0xa0dc`,
which applies pending row 3 to current row 3 at `0x3fffd280` via
`0xa0df–0xa0e8 → 0x1df1c`.

The manager requires bits 12–15 of current row +4 to equal 3 at
`0xa0ee–0xa109`. Ordinary HDMI selection left them at 1.
The guest returned −10, with no allocator call or monitored input
address stores. Video-data command 0x0d and region command 0x68
both returned −1 for window 3.

**Separate configuration still needed.** The firmware handler
`MCU_DE_IO_ProcFrameForWebOS` at `0xb5798` receives 0x98 bytes,
compares and saves them at `0xb57ac/0xb57f6`. It can open row 3 at
`0xb5ac8 → 0xbcf5c`. Setup includes the physical pointer
validator at `0xb5832 → 0x40019f0c` (`0x1d0f8` in image A).
Three guest requests with only an initial word of 1, 2 or 3 returned
−1 and supplied no frames. These are incomplete configuration controls.

In the kernel, `_set_vtg_info` at `0x66da90` fills shared
configuration with dimensions and buffer properties.
`_set_vtg_run` at `0x66f8e0` updates the run fields and calls
`DE_IO_SetSharedMem` at `0x66f918`. These paths have yet to
establish a physical HDMI selector independent of MAIN and SUB0.

**Stage 102 decision.** The source request alone could not start IPP3.
The [shared configuration trace](#can-ipp3-select-hdmi-1-while-hdmi-4-keeps-main)
below resolves the source question.

### Can IPP3 select HDMI 1 while HDMI 4 keeps MAIN?

**Unsupported through the traced VTG path.** OLED55C14LB 03.53.45,
2026-12-22, [verified offline](../build.md#c1-vtg-source-replay).
The full request opened the IPP3 row. Its CVI branch copied MAIN's
port even when window 3 had already selected the other HDMI input.

**Kernel `10adace3603b`.** VT open maps two 0x98-byte records at
`0x6712bc–0x671330`. The start helper at `0x66f924–0x66f948`
uses the shared address, three buffers, cached location and 960 × 540.
The O20 address getter at `0x682958–0x68296c` supplies the address for
command 0x4d, sent as [0, address, enable] at `0x64b3dc–0x64b41c`.
The guest intercepted the send.

Plane settings 1 and 2 reached `0x670400 → 0x66dab4–0x66dad4` and
set request +0x1c to 0 and 1 respectively. Settings 3 and 4 selected
display feedback and **disabled** VTG at `0x670478–0x6704a0`
(table `0xe26600`, diagnostic `0x1378538`). The direct location 2
case below models the firmware branch by seeding the cached location.
It does not establish a working plane control for that mode.

Separately, `DE_REG_O20_SetWinPortSrc` calls `CviMap` at `0x681610`.
Window 3 records the requested port at `0x6813a8` but skips the
selector edits at `0x681410` or `0x6814f0`. The modeled mux words
at +0x0c and +0x70 stayed as MAIN left them in both port orders on
revision controls 0x24af and 0x24b0.

**Image A `87f5f0cf1733`.** Command 0x4d reaches
`0xb9ec2 → 0xb60d0 → 0xb6195 → 0xb5798`. It sets the required
format to 3 at `0xb589e–0xb58ad` and opens the row via
`0xb5acd → 0xbcf5c`. With modeled 1080p MAIN, location 0 chose
tag 0x61 via MAIN state (`0xb599a–0xb59d2`, `0xbd6f8–0xbd754`).
Location 1 chose display tag 0x40 (`0xb593d–0xb5995`).
Location 2 or MAIN flags matching mask 0x600 lead to the CVI branch
at `0xb58b0–0xb591c`, tag 0x13, CVI index 3.

The decisive copy is at `0xb591f–0xb5928`. Current MAIN
(`0x3fffca88`) +0x64/+0x68 replace pending IPP3
(`0x3fffdfc8`) +0x64/+0x68. Source command 0x52 mapped HDMI 4
port 0 to code 0 and HDMI 1 port 3 to code 6 at `0xb7948–0xb796b`.
The CVI setter takes row +0x64 at `0x16d36–0x16d3c` and writes
bits 14–17 at `0xbbf8–0xbc34`. The guest's CVI3 address was
`0xc9000500` from table `0x3ffe1fd8`.

| MAIN | Window 3 request | CVI3 code after both commands | IPP3 manager |
|---|---|---|---|
| HDMI 4 | HDMI 1 before VTG | 0, MAIN | Format 3, returned −16 |
| HDMI 1 | HDMI 4 before VTG | 6, MAIN | Format 3, returned −16 |
| HDMI 4 | HDMI 1 after VTG | 6, HDMI 1 | Format 1, rejected with −10 |
| HDMI 1 | HDMI 4 after VTG | 0, HDMI 4 | Format 1, rejected with −10 |

Without a window 3 selection, CVI3 also followed MAIN. A late
selection replaced the row and failed at `0xa106–0xa109`. In the
early HDMI 1 case CVI2 (`0xc9000400`) retained code 6 while CVI3
returned to 0. Check for a separate consumer of CVI2 that can write
frames without SUB0. The selector alone establishes no frame delivery.

The guests used synthetic mapped memory, MAIN configuration and direct
manager calls. The sampled MAIN fields stayed unchanged and SUB's enable
bit stayed clear. No receiver lock, live MAIN picture, DMA completion,
concurrency or cleanup was verified. No TV test was performed.

### Can CVI2 feed a writer without SUB0?

**Verified offline, 2026-12-22, OLED55C14LB 03.53.45.** Image A
`87f5f0cf1733` can program an IPP2 writer from CVI2 with the SUB
row disabled. **Unsupported through the ordinary source request.**
The entry and task wake both failed with HDMI 4 on MAIN. The
[private replay](../build.md#c1-cvi2-writer-replay) calls the manager
directly to isolate what it would do if scheduled.

**The fifth source window.** Command 0x52 accepts window **4** at
`0xb75ea–0xb75fc`. Jump table `0x50202320` sends it to
`0xb760b–0xb760f`, pending row 2 (`0x3fffdd20`). Source type 6
with channel 2 selects tag 0x12 via `0x50202924` at
`0xb76ab–0xb76f0`. Format 4 comes from `0xb7827–0xb7850`.
The guest retained HDMI 1 code 6 on CVI2 while MAIN kept HDMI 4
code 0 on CVI0. Swapping the ports swapped the codes.

**Channel and window differ.** Video data 0x0d takes channel 2,
matches tag 0x12 across the first three enabled-row candidates and
fills row 2 via `0xb4bf5–0xb4c20` and `0xb4c4e–0xb4c88 → 0xb43e4`.
IPP2 at `0x79c74` applies that row to `0x3fffcfd8` at `0x79cfa`.
It measures CVI2 via `0x79d4d → 0x16040 → 0x14fe8`, including
`0xc90004c4` and `0xc90004c8`. Both port orders gave these results.

| Synthetic input | Direct IPP2 manager result |
|---|---|
| No size, or channel 4 rejected with −1 | Zero width at `0x16448–0x16458`, returned 267, no address pair |
| Channel 2 with 1080p geometry but no sync | Returned 140, no address pair |
| Channel 2 and matching 1080p60 timing | Seven calls programmed units 0, 0, 1, 2, 0, 1, 2 |
| Same timing with completion withheld | Identical unit sequence |

The manager reached `PQE_IPP2_SetAddr` at `0x79fa6 → 0x797d8`
before waiting at `0x79fe6 → 0x79b55`. The three pairs at descriptor
`0x3fff27d0` reached `0xc901714c/0xc901744c`. Neither of the two
monitored IPP1 address pairs was written. Input size
at +0x98 was 1920 × 1080. Output request +0xa8 remained zero and
`0x5ca8–0x5d1d` clamped +0x194 to **32 × 32**. The replay established
only the minimum for this configuration.

**Why this cannot launch a prototype.**

- Kernel `10adace3603b` routes the normal request through
  `0x640ac4 → _ioctl_source`. Both copy branches meet at
  `0x63fca4–0x63fcac`. Window 4 returned −5 before the send path
  at `0x63fcf4`. Window 3 passed the comparison.
- `IPP2_TASK` requires event 0x1000 at `0x7a5b7–0x7a5c9` before
  `0x7a601`. The producer at `0x1fa14–0x1fa2d` requires pending
  MAIN tag family 0x20. HDMI 4 tag 0x10 skipped it. Current MAIN
  also faces checks at `0x1faee–0x1fb0c`. The two completion posts
  at `0x205ae–0x205b4` and `0x20604–0x2060a` carry 0x80.
- Firmware's internal window 4 setup at `0xc5895–0xc58b5` also
  requires the 0x20/0x30 family and copies MAIN's cached source.
  The alternate feedback branch at `0x7a3ca–0x7a430` copied HDMI
  MAIN over row 2 with tag 0x53. The guest stopped after that copy.

No receiver lock, live picture, DMA completion, app buffer interface or
safe teardown was established. These are isolated software controls.
No TV access. Close this IPP2 path for the current prototype.

### Can the encoder use CVI2 without a SUB0 display?

**Candidate, unsafe to test.** The [offline replay](../build.md#c1-encoder-replay)
on C1 03.53.45 passed three rotating address pairs from IPP1 to the
H1 encoder driver's metadata reader in both HDMI port orders. It used
the SUB input row without publishing a SUB display event. An extra
format request was necessary. No codec ran or pixels were read.

**Kernel 10adace3603b.** VSC1 input `[3,port,2]` at `0x669fb8`
produced `[2,6,1,port,port]` via `0x66a02c–40`, `0x66a248–74`
and `0x66a0c0`. Window setup at `0x66a3b0` emitted region control
`0x40206139`. Neither sent DVR format. The replay separately invoked
`_venc_control` at `0x668588` and passed its `0x40206157` payload to
`DE_IO_SetDvrFmtCtrl` at `0x6459c8`. `0x645a18–44` inserted a
modeled memory base and sent command 0x3d. The periodic route through
`0x668b94–ac → 0x669020 → 0x6690d8 → 0x669108` requests mode 1
for source 1 with output 2. HDMI source 3 branches to `0x66913c`.
The source 6 and 5 cases at `0x66a488–9c` and `0x66a5b0–608`
request modes 2 and 3. No automatic HDMI mode 1 request established.

**Image A 87f5f0cf1733.** Command 0x52 window 2 reused row 1
(`0xb75f4 → 0xb75ff`, `0xb77e9–f8 → 0xb7838–50`) with format 2,
tag 0x12. Channel 1 video and region followed via 0x0d and 0x68.
Mode 1 at `0xb5618–6d` preserved CVI2. With synthetic 1080p60 timing,
23 of 24 starts ran IPP1 at `0x79420`. HDMI 1 retained selector 6
at `0xc9000400` while HDMI 4 kept 0 at `0xc9000200`. Sampled MAIN
fields held in both orders. MAIN state was staged without concurrent
MAIN processing. Resource calls and hardware events were modeled.

- `0x9dfd–0x9e11 → 0xbb16c` allocated the encoder writer at
  `0x3fff22f8`. `0x11ea3` programmed `0xc901710c/0xc901740c`.
  Format 2 skipped the slot 3 post at `0x9821` via `0x9803–0x980e`.
  Two display passes per update missed `0xaa90` with slot 3 and
  `0xc9007c4c/0xc9007e4c/0xc9007e8c` zero. Hardware idle is unknown.
- `0x9fbe → 0xacd40` first published at valid count 20 (start 21,
  `0xacd58–68`, `0xace3d–ec`). The kernel selected mailbox
  `0xc9026300` for modeled revision 0x24b0 at `0x9de690–b4`,
  `0x9de754`, `0x1011ec8`. Copying 64 mailbox bytes between guests
  let `0x9e0ab0 → 0x9deee0/0x9df210` recover the same luma/chroma
  pairs, 1920 × 1080 and pitches 1920. Omitting format gave one pair
  with zero pitches. Mode 2 rewrote the tag to feedback 0x61 at
  `0xb56aa–ce` and these starts never woke IPP1.
- Withholding the simulated IPP1 end at `0x204e2` still produced
  rotating pairs. Mode off at `0xb5633–35 → 0xbcb60` cleared both
  enables and descriptor +0x18/+0x24. An immediate H1 read still
  returned the last pair. **Metadata cannot establish completion or
  ownership.** Require a stock HDMI setup path, synchronized output
  and safe teardown through client loss before considering a trial.

### Can the stock recording services select HDMI?

**Unsupported in these two paths.** The C1 [offline service replay](../build.md#c1-encoder-replay)
tested the saved legacy backend `7d6ed117b10a` and DVB build
`aca6401ce435`. The two columns below give Thumb offsets.

| Action | Legacy | DVB |
|---|---|---|
| Video API calls DIL after pipeline checks | `0x4d4b82` | `0x68a8ea` |
| DIL builds constant input, port and output `[1,0,2]` | `0x5141dc–ea` | `0x6cad6c–7a` |
| VSC sends 12 bytes, control 0x98290c | `0x5143b0–ee` | `0x6caf40–7e` |
| Advanced DVR check | `0x4d3bfa–0x4d3c08` | `0x68990a–18` |
| Resource 13 lookup and DIL encoder call | `0x4d3c2e/56` | `0x68993e/66` |

Both DIL calls ignored synthetic port arguments 0 and 3. Kernel
`10adace3603b` at `0x669fb8` translated their analog request to
`[2,3,1,0,0]`. HDMI controls produced `[2,6,1,port,port]`. In a
separate encoder API replay the advanced DVR branch returned success
without calling the HAL. Otherwise the HAL received the modeled
resource port and zero. The resource port does not establish a
physical HDMI selection. Both depend on `libhal_lg115x.so.2`.
The [bounded lookup](../device-tests/c1-journal.md#encoder-library-lookup)
timed out before transfer. [Later reads](../device-tests/c1-journal.md#encoder-and-video-adapter-reads)
supplied the installed libraries for the follow-up below.

The legacy second-TV callback writes encoded data at
`0x421346/54/62` and releases it at `0x421394`. This alone gives
MultiView no HDMI source or output lease. Kernel
`hal_vsc_hwrap_setvencmode` stores a local mode record at
`0xb2f968–94`. Its calls are logging and comparison. The separate
`KADP_VP_SetSubOperation` path at `0x654cac–0x654d04` calls
`0x65c078 → 0x6407a0`, but no direct branch to its entry
`0x654a80` was found in the saved kernel. Indirect callers remain open.

### Does an H1 event protect a frame through close?

**No guarantee.** Seven [offline kernel cases](../build.md#c1-encoder-replay)
used C1 kernel `10adace3603b` with the HDMI 4 MAIN guest's actual
mailbox bytes. Interrupts, allocation, locks, scheduling, codec and
hardware helpers were modeled. No driver was run on the TV.

- Interrupt status bit 1 at `0x9e0b6c` led to a channel match at
  `0x9e0c1c–78`. A mismatch skipped the event. Valid count 19
  signaled event 1 at `0x9e0dd4` before the pitch check at
  `0x9e0dd8–dc`, with no work queued. The image helper waits for
  that event at `0x9e278c–b4`. Its reads at `0x9e27c0–f8` use a
  separate base and offset +0x1f8. The replay never called it.
- At count 20 the handler wrote the pair at context +0x26c and
  queued a context pointer (`0x9e0dbc–d0`, `0x9e0e08–6c`). After
  two interrupts the worker removed the first entry at
  `0x9e12d4–0x9e1314` but copied the **second** pair to encoder
  parameters at `0x9e13b4–c0`. A synthetic interrupt with the
  post-disable mailbox also passed the stale pair to that boundary.
  Whether hardware delivers such an interrupt is unknown.
- Last file release went through `0x1d31e10 → 0x9dd620 → 0x9dd580
  → 0x9e20a0`. State 2 called stop at `0x9e21e0`. A busy flag
  held throughout all 50 requested 10 ms sleeps still led through
  `0x9e0a64–90` to cleanup. Both runs requested codec close, work
  queue flush and memory cleanup at `0x9e0a58/0x9e09cc/0x9e09fc`,
  then interrupt, register and clock shutdown at `0x9e2198–d4`.
  No display engine format-off request appeared in this modeled
  close. The VSC source-zero path contains a conditional mode-off
  request at `0x66a310–48`. The [VAL replay](#can-val-select-and-stop-the-encoder-input)
  below shows why that call did not execute.
  [VSC file release](#can-the-kernel-own-sub0-until-reuse-is-safe)
  only clears the open word in the earlier display case.

Keep raw addresses and direct control out of the app. A service
would have to coordinate writer shutdown with the encoder and hand
out completed, owned output even if the client disappears.

### Can VAL select and stop the encoder input?

**Verified in separate software guests only.** On C1 03.53.45 the
[provider replay](../build.md#c1-encoder-replay) found a real HDMI
selector and a software stop. No supported end-to-end caller, physical
shutdown guarantee or live output has been established.

1. With window 1 and output mode 1, Starfish VAL `344afde92a52`
   skipped PiP setup at `0x1e8ce–e0`. `0x1e904 → 0x1beec` converted
   HDMI type 2 to source 3 and mode 1 to role 2 at `0x1bf14–1e`
   and `0x1bfa6–ae`. Both ports reached `0x1e928` and kernel
   `10adace3603b` at `0x664d90 → 0x669fb8`, producing only
   `[2,6,1,port,port]`. The saved `videooutput` service
   `e3f86a398e68` fixes this argument to **zero** at
   `0x6fdd2 → 0x6fde2 → 0x6fdea`. VAL output mode 1 and the
   firmware's DVR format 1 are two separate requests.
2. Explicit VAL disconnect at `0x1eac4/0x1ead4` requested mode 0,
   window 0 and a zero input descriptor via `0x1538e–92`. At
   `0x66a028` the saved output was still 2. That store cleared
   the word before `0x66a158–60` tested it. No DVR request followed.
   The kernel sent source reset `[1,0,1,0,0]` at `0x66a0c0`.
3. In image A `87f5f0cf1733`, starting from the separately supplied
   Stage 105 format, commands 0x5a and 0x0c with zero left both
   enables and allocation intact. Three further starts rotated
   through three pairs. Adding the observed 0x52 reset reached
   `0xb76a6 → 0xb7743 → 0xbcb60`, cleared both enables and the
   allocation, and prevented IPP1 wake on the next three starts.
   The 64-byte mailbox stayed unchanged. Both HDMI port orders
   preserved sampled MAIN fields. Transport and timing were modeled.

This closes the normal-disconnect software question. It gives no
proof that the encoder has finished its reads when the writer frees
the allocation or that client loss triggers this sequence.

### Does the encoder expose completed output?

**Candidate for a service-owned stream.** The [LG O20 archive](#what-does-lgs-public-o20-archive-show)
separates input setup, output and raw images in `include/venc_kapi.h`
(`8f52427fd3b7`, lines 81–91, 178–190, 237–244, 412–418).
`include/de_kapi.h` (`77f3af777603`, 316, 1233–1243) separately
declares the display engine format control. Neither header establishes
the installed ABI. The public START value 2 (line 291) returned −5
in the state-zero C1 command helper at `0x9e2a50–84 → 0x9e2c94`.

In C1 kernel `10adace3603b`, `0x9dd96c–0x9dd9a0` handles timing,
source class, resolution and aspect. `0x9de17c → 0x9e04a8` stores
the class at +0x25c. This setter supplies no jack or display format.
The H.264 completion path reaches `0x9e1170 → 0x9e4768`, then
`0x9e48ec → 0x9e1c00` installs the worker at `0x9e1c30–48`.
The [offline output replay](../build.md#c1-encoder-replay) supplied
a synthetic 128-byte copy at `0x9e05f8`. The real worker wrote a
16-byte index entry at `0x9e06c0–cc`, advanced both ranges and woke
the wait queue at `0x9e077c`.

`H1EncodeGetOutputBuffer` cleared the event count at `0x9e22ac`.
After modeled ten-tick wait expiry it returned success in all three
cases. Before publication both ranges were empty. The next poll gave
stream offsets 0–128 and index offsets 0–16. Polling again returned
128–128 and 16–16 (`0x9e2338–88`). Success alone says nothing
about fresh output. No codec or real stream was tested.

### What do the installed encoder libraries request?

**Close the stock VENC mode route for HDMI 1 + HDMI 4.** The two
[C1 dependency reads](../device-tests/c1-journal.md#encoder-and-video-adapter-reads)
resolved the missing format call. The [four offline cases](../build.md#c1-encoder-replay)
ended with feedback tag 0x61 and zero IPP1 wakes over 24 modeled
starts each, in both port orders and both format/source orders.
Sampled MAIN state held. The isolated mode 1 control in Stage 105
remains evidence for a writer only.

- HAL `7dfc0463b0f1` at `0x9b0f4–144` stores the encoder
  connection byte at +0xe0 between lock helpers. Start supplies
  command 1 at `0x9b6aa–ae`, stop supplies 3 at `0x9b8b6–ba`.
  The distinct `HAL_VSC_Connect` at `0xa8d98–dc6` requests an HDMI
  port then reaches `0xb1c10`. Output 1 yielded the same VSC role
  2 request as VAL at `0xb1d62–7a → 0xb1c9c`.
- With modeled open output 1 and 1920 × 1080,
  `HAL_VSC_SetVENCMode` at `0xa8f84` took 60 Hz and scan 0.
  `0xa90a8–dc` fixed **DVR mode 2** before the adapter call at
  `0xa90ee`. Adapter `bc5d0041ac15` at `0x1712f0` selected
  `0x1713b6–fe`. It bracketed format with subwindow 1 and 0,
  passing the mode through `0xd1cd4 → 0xd1d48 → 0xd1d72`.
  The replay intercepted device calls, logs and locks, and modeled
  the two open-state tables. This establishes helper behavior only.
- C1 kernel `10adace3603b` maps subwindow to 0x0b at
  `0x649bdc–ec`. Format 0x3d used the adapter's eight words with
  the modeled memory base supplied by the kernel. The later
  suboperation at `0x171374` was intercepted. The corresponding
  O20 case at `0x68353c–40 → 0x6835bc–d8` stores local state.
  Image A `87f5f0cf1733` applied feedback via
  `0xb56aa–ce → 0xbd6f8` even with the HDMI source already set.
- The other format calls do not supply the missing pair.
  `KADP_APVR_SetVideoFmt` at `0x14690a–58` requests mode 1
  after selecting source type 0x15 and window source
  `[1,0,0,0,0]`. `KADP_VP_SetCVICfg` at `0x171850–5e` and
  `0x171986–a4` reaches format only for window 2, types 3 or 4,
  passing mode 2. The HDMI-port branch at `0x1719a6–b6` skips it.
  Do not substitute analog, debug or raw control paths.

### Does the installed capture command reach a frame producer?

**Unsupported on the tested path.** [The compatibility replay](../build.md#c1-capture-and-selector-checks)
followed C1 HAL `7dfc0463b0f1` calls at `0xa93e2/0xa9418` and
`0xe06c4` by inspection to adapter `bc5d0041ac15` at
`0xd73fa → 0xd71b0`. The guest started at the latter helper and
intercepted `0x4030615a` at `0xd7202`. Kernel `10adace3603b`
passed this value through `0x634eb8 → 0x634f6c → 0x634d90 →
0x640810 → 0x63e458`. It returned zero via `0x63e7dc → 0x63e658`
without even copying a frame request. The command with the same low
number and a different size, `0x4080615a`, reached GetVTM at
`0x63ed90`. General capture `0x41406160` reached `0x63e94c`.
Controls stopped at handler entry. See [LG's archive](#what-does-lgs-public-o20-archive-show),
`include/de_kapi.h:319–320,333` for the separate declarations.

**Do not run the frame reader as a passive probe.** On the modeled
O20 revision, `HAL_VSC_ReadVideoFrameBuffer` takes
`0xa95f2–fa → 0xa9732–52 → 0xa9704`. Its adapter helper at
`0xd6bd8` contains register writes, including `0xd6cce/0xd6cf4`.
The older call at `0xa962a → 0xd6456–62` produces `0xc040615b`
and leads to the previously reviewed empty kernel handler at
`0x63e9d8 → 0x644908`. HAL `HAL_VT_FixSubCapture` at
`0xe1514–16` also returns zero immediately. None was run on the TV.

### Can window 2 hold the HDMI selector independently?

**Independent of MAIN in the modeled mux, shared with window 1.**
[Four O20 cases](../build.md#c1-capture-and-selector-checks) used
`[2,6,1,port,port]` at `0x6815e0 → 0x681610 → 0x681278` in
kernel `10adace3603b`. Both HDMI orders kept the MAIN field and
the second selection across a repeated MAIN request. At revision
0x24b0 the second field is bits 8–12 of mux +0x0c
(`0x68140c–20`). At 0x24af it is bits 4–7 (`0x6814ec–514`).
Selecting window 1 changed that same field. Selecting window 2 again
restored it. Only modeled register values were checked. No receiver
lock, allocation exclusivity or physical concurrency follows.

### Can memory output avoid the SUB display?

**No independent writer in this replay.** The [archive](#what-does-lgs-public-o20-archive-show)
names memory output at `core/de/vsc/hal_vsc_hwrap.h:112–119`
(`b5fef82bd039`). In [both port orders](../build.md#c1-capture-and-selector-checks),
Starfish `344afde92a52` mode 2 at `0x1bfb0–b8` sent role 3
without PiP setup. Kernel `10adace3603b` at `0x66a030–40`
preserved window 1 for that role. Image A `87f5f0cf1733` received
`[1,6,1,port,port]` plus channel and region. With no PiP enable,
23 IPP1 updates retained tag 0xfe, zero monitored writer luma
address and empty slot 3. Supplying the usual PiP commands separately
restored tag 0x12, three rotating addresses and 23 display posts at
`0x9821`. No app-owned frame interface appeared.

**Separate general capture control.** The O20 kernel at
`0x682a40–60` supplies shared memory base +0x8000. In the 0x5e
branch at `0x647ba4–cc/0x647de4–e8` the message carries eight
bytes. Two firmware guests with a modeled address and enable reached
`0xb9f02 → 0xb74f8` (VR360 mode). `0xb7532–3a` passed pending
MAIN to `0xb43e4`. Both stopped at the fixture boundary before
`0xb49b1`. The later stores to MAIN at `0xb755b/0xb7569` are
static observations. This branch supplied no HDMI jack selector.

### Can the HDMI receiver deliver its own frame queue?

**No standard video queue on this C1 receiver.** In kernel
`10adace3603b`, HDMI20 registration at `0xb319d0–e4` uses minor 12.
The [offline check](../build.md#c1-capture-and-selector-checks) followed
`0x1d26430 → 0x1d26b50` for file operations and
`0x1d26778 → 0x1d267b8` for controls. The query at `0x793678`
returned capabilities `0x80000001` and device capabilities 1 for both
modeled revisions (0x24af/0x24b0), with chip and string helpers stubbed.
That advertises video capture without streaming or read/write support.
The file operations contain only open, release, ioctl and event polling
(`0xb318e4`). Buffer request, query, queue, export, dequeue, creation
and stream start/stop entries were empty at +0x160–188 and +0x1b0/1b8.

Of 13 tables located by their querycap handlers, only VT (`0x1881898`)
and GPS (`0x18820d8`) populated request, queue, dequeue and both stream
controls. This check covers those tables only. See the [O20 archive](#what-does-lgs-public-o20-archive-show)
under `include/` at `uapi/linux/videodev2.h:412,442,444,446`,
`media/v4l2-dev.h:65,74` and `media/v4l2-ioctl.h:121–139`.

### Can three or four windows supply frames without SUB0?

**Candidate writer only.** C1 HAL `7dfc0463b0f1`, `HAL_VSC_SetQuadWinMode`
at `0xaa158–78`, passes 1 or 2 to adapter `bc5d0041ac15` at
`0x176058–6e → 0x1711a6 → 0xd10b2–be` (multi-window value 4),
then selects submode 7 (QUADWIN) or 8 (TRIWIN) at `0xd3a5e–6c`. See
[LG's enum](#what-does-lgs-public-o20-archive-show) at
`include/de_kapi.h:2440–2454`. Kernel `10adace3603b` forwards
the values at `0x63ece8 → 0x6433d8–f8` and
`0x63de14 → 0x64a168–ac` on O20. The [ten cases](../build.md#c1-capture-and-selector-checks)
started at the two firmware messages, 0x0c then 0x5a. The HDMI source,
channel, region and unblank were supplied separately. No DVR request,
picture enhancement calls or full service startup were modeled.

For both jack orders and both layouts, image A `87f5f0cf1733` kept the
sampled MAIN fields and opposite CVI2 selector across 23 IPP1 updates.
The writer rotated through the same three bank 1 pairs as PiP. At
`0x9819 → 0x9828 → 0x9872` neither display post was taken. Two display
passes per update left the monitored GSC1 addresses empty. The first
four decoded encoder fields stayed zero. The explicit disconnect sequence
cleared the allocation and the next four modeled starts produced no IPP1
task. This says nothing about outstanding transactions or client loss.

Short controls isolated the submode. Multi-window value 4 with mode 0
left addresses zero, mode 1 restored slot 3, and mode 7 still rotated
addresses with multi-window value 0. No completed-frame handoff was found.

### Does picture-by-picture bypass GSC1?

**No in the modeled path.** The relevant C1 HAL call is
`HAL_VSC_SetSubWinModeEx` at `0xaa520 → 0xb2468–b2`, control
`0x982902`. Kernel `vsc_set_sub_mode` at `0x66a6b0–b8 → 0x66a8d4`
sets both values to 2, submode first at `0x66a6dc`, multi-window
second at `0x66a6f0`. The [four firmware cases](../build.md#c1-capture-and-selector-checks)
started there with the same separately supplied HDMI inputs as above.

IPP1 published slot 1 at `0x9831` and signaled bit 2 at `0x9859`.
We manually scheduled the corresponding ND0 manager
(`0x7d698 → 0x7d6cd–cf`). It consumed slot 1 at `0x7d0b5`
and forwarded that pointer to slot 3 via `0x7d594 → 0x7d071 → 0x1ae3c`.
With the wait at `0x7ce2c` modeled as satisfied, VSD reached
`0xaa90` and GSC1 selected three successive pairs. With timeout
instead, the pointer still reached slot 3 but all three GSC1 address
words stayed zero across four updates in both jack orders.

With the wait satisfied, disconnect cleared the separate ten-entry
descriptor's base at `0x3fff208c + 24` and slot 3. GSC1 retained
`0xa3392000 / 0x6427b000`. In both directions, reopening without
further display service selected this same pair at
`0xc900ae6c/0xc900ae8c` on update four. The extra stage changes the
allocation and still leaves the [reader shutdown question](../device-tests/current-plan.md#sub0-reader-shutdown)
open. These are simulated addresses and scheduler outcomes only.

### Can either installed VTM helper consume the secondary writer?

**Both requests selected MAIN feedback in simulation.** The installed
adapter `bc5d0041ac15` has a source capture helper distinct from the
[empty capture command](#does-the-installed-capture-command-reach-a-frame-producer).
At `0xd9f54–0xda004` the first SetVTM request fixes the input and
output dimensions at 3840×2160 and 960×540. With modeled width and
height arguments of 1920 and 1080, varying the other argument values
between 0 and 3 yielded identical 128-byte requests. Those are argument
controls only. We did not assume any argument represented a jack.

The separate HAL `7dfc0463b0f1` entry `HAL_VT_QUAD_Init` at
`0xe08b4–0xe0986` used `HAL_VT_SetDefaultRegion` at `0xe0800–42`.
With modeled capacity widths of 1920 and 3840 it requested 1920×1080
and 3840×2160 input respectively, with 1920×2160 output for both.
Neither request specified the independently selected port.

**Common path.** [The private replays](../build.md#c1-capture-and-selector-checks)
intercepted `0x40806158` at `0xd7d38` with a modeled open descriptor
and cached capacity. Kernel `10adace3603b` ran from `DE_IO_SetVTM`
at `0x6467f0` with a fresh client list, synthetic memory, process and
allocation helpers and O20 callbacks `0x682958/0x6829c8`. At
`0x646cb0` it sent 0x4d with the shared configuration and enable.
Image A `87f5f0cf1733` reached `0xbcf5c` with IPP3 tag 0x61
([feedback mapping](#can-ipp3-select-hdmi-1-while-hdmi-4-keeps-main)).
The source helper gave the same result with MAIN alone and with the
three- or four-window writer already rotating, in both jack orders.
The QUAD helper gave it in all four capacity and jack combinations
with the four-window writer active. These checks end at source selection.
No frame was mapped or captured on the TV.

### Which embedded image do the C1 flags select?

**Image A if the embedded loader is used.** The [filtered C1 read](../device-tests/c1-journal.md#display-firmware-selection-flags)
supplied the branch conditions for the [offline replay](../build.md#c1-capture-and-selector-checks).
In kernel `10adace3603b`, `OS_ScanKernelCmdline` copies into a
bounded buffer at `0x5fd938–50` and scans tokens at `0x5fd960–990`.
Starting at `0x6847e0` with index zero and a fresh table each time,
we modeled the scan and string helpers and stopped at `0x68486c`
before the download call. The recorded conditions left
`0x1883748` pointing to [image A](#o20-inset-processing).
A year prefix of `20` without `y21` selected B at `0x684920–34`.
Adding `y21` or omitting both options kept A.

The running image remains **unknown**. The VSC loader at
`0x667328–34/0x667568–74` considers the firmware option
(`0x663a50–88`) and initialization state. At `0x667484–90` it
can try the file loader before the embedded table. The status of
`/var/firmware/pqefw0.bin` was inconclusive. Use A for the next
offline trace. No additional power cycle for this distinction.

### Does IPP1 completion give a client one frame?

**No handoff in the traced tasks.** On [image A](#which-embedded-image-do-the-c1-flags-select)
with the [three-window setup](#can-three-or-four-windows-supply-frames-without-sub0),
the end interrupt at `0x2045c–e2` signals bit 5 of `0x3ffeea80`.
The original fixture stopped there. [The extended check](../build.md#c1-dual-processing-replays)
continued to the return at `0x20950`. Bit 12 of `0xc9014110`
alone posted 0x20. Bit 12 of **a different status word**,
`0xc9014010`, posted 0x80 to `0x3ffeea98` at `0x205b4`.
Both posts required both inputs in this control. Masking the first
event at `0xc9014114` suppressed it. Neither post carried an address.

The IPP1 task waits for 0x10 at `0x79436`. At `0x792c2/0x7932f`
it clears 0x20 via `0x21b04`. The middle wait at `0x792d2` used
0x30 initially and 0x10 after row +0x28 bit 1 changed. With the
fixture's picture-end status set, inserting separate end interrupts
between updates or omitting those extra interrupts yielded the same
three-pair rotation in both port orders. The initial modeled wait
completion was present in both. The interrupt and two sampled display
passes did not access the bank 1 descriptor. The writer read the
address fields at `0x11b4d/53` for its two copies.

At `0x1c60a–11`, the write count modulo three chose the next unit.
`0x1c642–4d` cleared the top three bits of its status word.
All eight synthetic bit patterns in both port orders allowed reuse.
With picture-end bit 4 clear at `0xc90141f4` and the sampled counter
at `0xc9014654` set to 64, twelve attempts per order returned
−54 without a new pair. Setting the counter to zero let the next
update reuse the first pair (`0x79334–51`). This is a timing check.
No application release event was needed.

### Can freeze protect the rotating buffers?

**Only while the modeled window remains frozen.** The [known VAL command](#does-releasing-main-suppress-sub0)
uses `[window,enable,0]` at kernel `0x66af8c–b8 → 0x649410–48`.
In [six guest cases](../build.md#c1-dual-processing-replays), 0x53
set pending bit 1 at `0xb634e`. On the next input update
`0x1758d` set `0x3fffb8bc`, and `0x9dfa` skipped the write
path. For all three starting pairs in both port orders, six updates
left the writer address and count unchanged. Explicit unfreeze
resumed at the next pair. A separate disconnect branch cleared the
allocation with the flag still set. Reopening without sending
unfreeze restored all three pairs within three updates. A stationary
register cannot prove the hardware stopped using the old address.

### Can both HDMI processing tasks advance independently?

**Yes for simulated writer selection.** [Four runs](../build.md#c1-dual-processing-replays)
used one guest each, both jack orders and both task orders. The
three-window test sent MAIN and secondary source, timing and region
messages with two synthetic 1080p60 signals. IPP0 and IPP1 started
via `0x20094 → 0x201e6/0x20312` and ran at `0x79094/0x79420`.
Each MAIN iteration reaching `0x84b4` received an extra modeled MAIN
start through the same handler. This changed the secondary interval
in the shared timebase. Use these runs for ordering, and the
[corrected clock replay](#does-main-skip-every-other-input-pulse) for
cadence. Neither models receiver lock, pixel transfers or bandwidth.

MAIN programmed four distinct pairs at `0xc9016b0c/0xc9016e0c`.
The secondary programmed three at `0xc901710c/0xc901740c`.
No programmed base address matched between the sets. Withholding
start events on each side for four updates stopped only that side's
rotation. After both resumed, we forked the guest and disconnected
one side per branch, still supplying both start bits. In all eight
branches the remaining task advanced through its entire set during
six updates. The disconnected task stopped waking. The MAIN close
messages come from `c1-pip-visibility-20261217-001/visibility.py:230`
(`d945489747b5`). The secondary used the prior full disconnect.
Slot 9 received MAIN rows at `0x7ca1`. Slot 3 stayed empty.
This result concerns the writers only.

### Can both display readers advance together?

**Verified in firmware simulation only.** The [dual reader replay](../build.md#c1-dual-processing-replays)
kept both input tasks running and followed their separate histories
through both display readers. This is the first check here that exercises
both tasks, both readers and removal of each side in the same model.
It uses [image A](#which-embedded-image-do-the-c1-flags-select),
ordinary PiP commands 0x5a and 0x0c with value 1, two synthetic
1920×1080p60 timing records and separate unblank requests.
It deliberately reintroduces the SUB0 reader. **Unsafe to test on the TV.**

At `0xac69` the display task read slot 9 and took the MAIN path
via `0xae6e → 0xa82c → 0xa87f → 0x3864` (GSC0).
At `0x3e8d` it sampled the recent write indices. A changed index
could be remembered without applying it at `0x3ebd–c2`. A second
pass reached `0x3ec5–f4`, followed by `0x4139 → 0x12090`.
Slot 3 at `0xaa3e` supplied [GSC1](#o20-inset-processing).
Both paths used the saved display field 120 and two modeled display
passes per update. No display address or read index was injected.

| Observation in all four jack and task orders | Result |
|---|---|
| MAIN at `0xc9007c2c/0xc9007e2c` | Four pairs. From update 4, each matched the preceding MAIN writer selection. |
| Secondary at `0xc9007c4c/0xc9007e4c` | Three pairs. From update 4, each matched the secondary selection two updates earlier. |
| Modeled window state | At update 8 the SUB dark bit cleared. At 17 the MAIN dark bit cleared. `0xc900c604` was 0x10 and `0xc900d8fc` was zero. |
| Withhold each input's start events for four updates | Only the other side's writer and reader kept changing. Both resumed together. |
| Disconnect each side separately from a copy of the running state | In eight branches the remaining reader cycled through its full set over six updates. The removed window went dark and retained its last address words. |

These are address comparisons. A stale selection, missing pixel transfer
or in-flight read cannot be excluded. There was no receiver acquisition,
physical frame, service admission, hardware drain or client-loss test.
The initial replay used identical centered rectangles.

### Can the controller place the two HDMI windows side by side?

**Yes for modeled window registers.** [Four placement cases](../build.md#c1-dual-processing-replays)
covered both jack orders and both left/right assignments. A guest
ran kernel `10adace3603b` from `0x66a3b0`, with wrapper calls
stubbed and region control `0x40206139` intercepted at the dispatch
boundary. Its two region payloads went to image A as 0x68 messages.
On the 1920×1080 coordinate grid the windows were 960×540 at
(0,270) and (960,270). These test rectangles preserve 16:9.

The current rows and slot 9/3 records carried the requested sizes
and positions at +0x138/+0x13c. Window position and size pairs at
`0xc900c420/424` and `0xc900c450/454` matched both rectangles.
So did the corresponding border fields at `0xc900c660–66c`.
The position stores were at `0x1456a/0x145cb`, sizes at
`0x1463e/0x1469f`. See [LG's O20 archive](#what-does-lgs-public-o20-archive-show)
at `chip/o20/pe/reg/pe_vcp_reg_o20a0.h:2122–23,2134–35,2209–12`.
Swapping the positions reversed the two output assignments.
Both dark bits and mute reasons remained clear from update 17 through
28, including three starts for each side alone. The visible output
and actual HDMI concurrency on the C1 remain unknown.

### Do HDMI 1 and HDMI 4 share receiver registers?

**Separate in the saved driver.** The [earlier replay](#does-hdmi-1-produce-fresh-timing-for-sub0)
supplied independent registers and lock flags. The [new replay](../build.md#c1-dual-processing-replays)
ran kernel `10adace3603b` configuration, PHY dispatch, row initialization
and the mapping loop at `0x6f5530`, `0x6f67e8`, `0x737f28` and
`0x746c28–0x746ea0`. All 25 requested ranges were disjoint in each
revision fixture. These [jack assignments](#what-does-the-native-callers-fixed-port-5-select)
match the respective port rows in [LG's archive](#what-does-lgs-public-o20-archive-show)
`chip/o20/hdmi20/hdmi21_cfg_o20.h:79–96,139–156`.

| Jack / port | TOP at 0x24af / 0x24b0 | LINK | PHY PDC / POSTDR |
|---|---|---|---|
| HDMI 4 / 0 | 0xc9108000 / 0xc9100000 | 0xc9110000 | 0xc3311000 / 0xc3310000 |
| HDMI 1 / 3 | 0xc9168000 / 0xc9160000 | 0xc9170000 | 0xc3317000 / 0xc3316000 |

In both orders the drivers at `0x759040/0x759348` consumed modeled
TOP +8, POSTDR +0xb0 and PDC +0xe8/+0xec. With powered rows and hot
plug supplied, the two lock bytes (+0xe86) reached 1 together.
Changing one clock from 14850 to 12345 left the other at 7425.
Dropping and restoring each lock left the opposite clock and lock intact.
Each LINK callback read its own +0x1588/+0x1594 markers.
**Offline only.** The updates also issued register writes in the guest.
This checks driver addressing with simulated electrical conditions.
Simultaneous physical lock and video delivery remain unknown.

### Can selecting HDMI 4 put HDMI 1 to sleep?

**No idle request for either activated input in the modeled decision.**
The [boundary controls](../build.md#c1-dual-processing-replays) used
the kernel image's initial 10000 tick threshold, before the [O20 open
override](#which-ports-does-o20-scan). In both orders and revisions,
`0xb31694` selected both ports. At `0x74e518 → 0x74e538 → 0x74ee28`
each activation flag reset its own idle counter at +0x1044.

We also entered the final decision at `0x7521dc` assuming all earlier
idle conditions passed and state +0x1048 was 1. Before selection, 148500
at +0xfc advanced the seeded counter to 10001 and requested low power
at `0x75017c`. The 74250 control failed the 80000 cutoff at `0x752444–70`.
We intercepted the request before any power action. With the image
default at configuration +0x3e0c, a nonzero shared word at `0x229531c`
reset the counter even for an inactive port. Selecting both inputs then
disconnecting each via `0x793730` produced 1, 2, 3, 4 in that word
(`0x73a2d4–0x73a318`). Resume initialization cleared it at `0x737fc4`.
It cannot count live ports. These are isolated branches with synthetic
timing, not a measured idle duration.

### Which ports does O20 scan?

**Both target ports in all six configurations.** In kernel `10adace3603b`,
the O20 open branch at `0x746960 → 0x747224 → 0x74724c` cleared
the threshold at `0x1d18a48+0x384c` for both 0x24af and 0x24b0.
The later revision check at `0x7471c0` skipped the other chip family's
settings. With the threshold zero, `0x74e41c–20` skipped the request
even with a seeded count of 10000 and no activation.

In the [scan replay](../build.md#c1-dual-processing-replays) command 33
at `0x753c30 → 0x754118 → 0x754930–68` used the configured five rows
minus one for simulated display options 0 and 1, all five for option 2.
The loop at `0x74e3c0` called the 5 V check at `0x74e4d4` for every
expected row. TOP +0x10 bit 20 at `0x73db6c–9c` tracked both simulated
cables, each alone and neither across 24 scans. After sampling, the guest
jumped to the next iteration at `0x74e498`. Driver startup fragments,
a modeled clock and an option stub cannot identify the live configuration
or establish that both receivers power up and train together.

### Does attaching the second port power down the first?

**Neither modeled order displaced the first port.** In [four guest
runs](../build.md#c1-dual-processing-replays) on kernel `10adace3603b`,
both rows started with power, cable and hot plug flags clear.
The following fragments ran for each port in turn.

- `0x74e4b0 → 0x74e56c → 0x74f9b4` detected simulated 5 V and
  enabled the selected PHY. TOP +0x90 bit 0 rose.
- The attach tail at `0x745ae0–0x745b20` set +0xe93 and +0xe9a.
  At `0x74e680 → 0x74f578 → 0x759288` the guest consumed the
  pending attachment and ran PHY initialization. Hot plug at
  `0x74f658 → 0x7385c8` set +0xe94 and the hot plug getter returned 1.
- Each sequence through hot plug wrote 83 distinct mapped addresses
  at 0x24af or 104 at 0x24b0. All observed accesses to the 25 mapped
  ranges stayed inside the current port's banks. Supplying the
  [clock and lock inputs](#do-hdmi-1-and-hdmi-4-share-receiver-registers)
  after each attachment gave two set lock flags and distinct clocks.
  Dropping one 5 V signal through `0x74ede4 → 0x74ee20` cleared only
  that port's power bit. Its cached flags remained set at that boundary.

**Limits.** This isolates the power and hot plug steps. It omits the
full cable handler, link reset, audio and actual link training.
The loss check stops before disconnect cleanup. Neither receiver power
nor cached status alone establishes ongoing signal delivery.

### Can we observe fresh packets on both HDMI inputs?

**Host verified, TV pair unknown.** Extend the [HDMI 1 observation](#passive-hdmi-1-timing-on-home)
to two RAM interrupt reports. Use only `/proc/lg/hdmi20/port3/isr`
and `/proc/lg/hdmi20/port0/isr` in that order. On kernel
`10adace3603b`, entries `0xe52e88/0xe52828` reference file operations
`0xe556a0/0xe55928`. Open at `0x6fb410/0x6fbb90` selects
`0x6fcf90/0x6fcff0`. Each passes its own port to
`0x6f7ea8 → 0x73d7d0`. The [paired replay](../build.md#c1-dual-processing-replays)
ran those callbacks with simulated sequence output. Both emitted 177
rows from their own receiver data, without mapped register reads or
observed non-stack writes. The AVI packet interrupt increments
counter 109 at +0xa50 (`0x75d3c8–e0`).

The original filter exported only two counts. The [current check](#can-link-changes-disqualify-a-paired-sample)
also tracks link changes. On each revision, three paired samples distinguished two rising
counters from either one stalling or one resetting. Eight invalid pairs
per revision failed without output. This can support fresh packet
activity across overlapping intervals. Reports are sequential, and
interrupts may be masked. It cannot prove simultaneous pixel transfer,
receiver ownership or a moving image. No TV samples in this step.
[Collection conditions](../device-tests/current-plan.md#paired-receiver-activity).

### Can one AVI interrupt increment both port counters?

**No in the replay.** For kernel `10adace3603b`, the [registered
handler replay](../build.md#c1-dual-processing-replays) intercepted
IRQ registration at `0x757758`. Port 0 supplied IRQ 107, wrapper
`0x7582e8` and row 0. Port 3 supplied IRQ 116, wrapper `0x758360`
and row 3. The common handler at `0x757768` checked the row index.
The wrappers share dispatch code, while LINK reads and receiver
stores stayed within the selected port in both orders.

At revision 0x24b0 the open branch at `0x7471c0 → 0x747740–68`
set the packet unit 2 mask to `0x813800`. Initialization at
`0x75de88` copied it to the dispatch table and both LINK +0x50a4
registers. With modeled LINK +0x5000 bit 10 and +0x50a0 bit 11,
`0x75e514–60 → 0x75d190 → 0x75d3c8–e0` incremented only the
addressed +0xa50 counter. Omitting either bit or passing the opposite
row gave no increment. At 0x24af the same initialization left the
mask zero. Even the positive stimulus gave no increment.

A rising count supports activity on that receiver. A flat count
cannot exclude it. The [earlier HDMI 1 counts](../device-tests/c1-journal.md#hdmi-1-timing-on-home)
show that at least port 3 counted on that occasion. The live interrupt
mask and the outcome for port 0 remain unknown.

### Does the firmware enable both input interrupts?

**Yes in the image A guest.** The [first dual replay](#can-both-hdmi-processing-tasks-advance-independently)
supplied an unmasked input interrupt. This [dispatcher replay](../build.md#c1-dual-processing-replays)
ran the setup fragments at `0x892a0`, `0x89e8c` and `0x89c48(1)`.
See the interrupt initialization and enable calls at `0x117be2–ea`,
`0x117b57–5c`, `0x117e83–85` and sync setup at `0xbd3cf`.
The guest retained the firmware's masks for input, nested waits and
display. It started aggregate dispatch after timekeeping at `0x214d1`
and stopped at `0x215ee`. This is a partial startup model.

- The source messages cleared input mask bits 0 and 1 in turn at
  `0x89515`. The two sync controls at `0xc9014020/2c` held low
  selector values 0 and 0x20 (`0xe817/0xe861`). Compare the relative
  fields in [LG's O20 archive](#what-does-lgs-public-o20-archive-show)
  `chip/o20/de/de_ctr_reg_o20a0.h:2252–54,2293–95,4167–74`
  and base in `chip/o20/os/linux_platform.h:43`. This does not trace
  electrical sync to a generated start pulse.
- With both local causes supplied, aggregate status bits 1 and 11
  at `0xc9026060` gated IPP and display respectively against
  `0xc9026064` (`0x21575–80/0x215b9–c4`). Both bits posted flags
  2, 16 and 4. Neither bit posted anything. Disabling 0x10 or
  0x11 via `0x894c4` suppressed just the associated input flag.
  Calling `0x89c48(0)` suppressed display while both inputs continued.
- Both jack orders and both task orders retained two rotating readers.
  These 31-step sequences share the earlier extra MAIN pulses.
  They verify dispatch and address selection only.

### Can the two input clocks differ?

**Yes in simulation.** The extra MAIN pulse in stages 122–124 and
131 advanced time by 16667 µs on each pass. This doubled the interval
between secondary starts. With both nominally at 60 Hz the secondary
interrupt estimate fell to 2999 in hundredths of a Hz.

The [clock replay](../build.md#c1-dual-processing-replays) scheduled
both inputs and a 120 Hz display on one 600 Hz timebase, continuing
other events during MAIN waits. For 60/60, 60/50 and 50/60, the two
CVI estimates (+0x0a) matched the supplied rates and the interrupt
estimates (+0x18) were within 0.01 Hz. Both readers advanced. This
first run consumed the MAIN event on every wait and halved its
write count even with an immediate timeout control. The
[next replay](#does-main-skip-every-other-input-pulse) corrects that
assumption. Neither run measures TV frame rate.

### Does MAIN skip every other input pulse?

**No in the corrected PiP replay.** Image A initializes both event
groups with options zero at `0x73894–ae → 0x118274`. Neither the
waiting thread nor the wake path clears matches unless option bit 4
is set (`0x21e06–11`, `0x21acc–da`). In the guest, waiting for 2 with
6 pending left 6. The option 16 control left 4. The wait wrapper at
`0x73b79` also clears for argument bit 2. IPP1 requests this at
`0x79430`. MAIN passes zero, clears 2 explicitly at `0x8497`, then
waits at `0x84b4`. Its new flag satisfies `0x78c03` and the next
`0x790ad` until the next explicit clear.

The [replay](../build.md#c1-dual-processing-replays) used both
100-byte format messages from the saved kernel (`0x66c038`, observed
at `0x643988`) with synthetic 1080p timings. Each writer programmed
one luma address per scheduled input period after startup. MAIN
repeated its initial address twice. Each display reader then followed
its own ring in order. Counts over 800 ms include startup.

| MAIN / secondary | Hz | Writer stores | Reader address changes |
| --- | --- | --- | --- |
| Either order | 60 / 60 | 46 / 47 | 41 / 43 |
| HDMI 4 / HDMI 1 | 50 / 60 | 38 / 47 | 33 / 43 |
| HDMI 1 / HDMI 4 | 60 / 50 | 46 / 39 | 41 / 35 |

The model supplies interrupts, a secondary completion and immediate
task scheduling. Address selection alone cannot establish that the C1
can sustain two pixel streams or retire the SUB0 buffers safely.

### Does IPP4 give the app another frame path?

**No handoff in the M1 HDR manager.** Image A's MIF report at
`0xad5d0–621` uses names at `0x5035837c` and address getters
`0x8dbe4/0x8dd24`. IDs 6 and 21 match the MAIN and secondary
writers. IDs 19 and 20 match the OSC0 and OSC1 readers.
The [offline check](../build.md#c1-dual-processing-replays) sampled
IDs 0–50 after each of three successive pairs, in both jack orders
and submodes 1, 7 and 8. In 7 and 8 no sampled read pair matched
the secondary writer. PiP used OSC1. This covers reported addresses
only. A getter returning zero need not represent an idle interface.

`0x7b700` copies the secondary row, sets tag 0x63 and tests
+0x14 bits 21–23 at `0x7b7df–e8`. All ordinary samples gave zero
and skipped the address call. Setting the field to 4 in a separate
guest took `0x7b9ff → 0x7ab60`. It reused descriptor `0x3fff2564`
and programmed the same secondary pair at `0xc9016b2c/0xc9016e2c`
(`0x11f3b/42`). ID 49 is **MIF_W_G0_CAP**. Both simulated outcomes
of the later picture-end wait at `0x7aa75` left that pair selected.
This manually scheduled branch offers another writer to the same
addresses. No concurrent access or real HDR mode is established.

### Can ND1 read the secondary HDMI writer?

**Only in a forced recorder control.** The [ND1 replay](../build.md#c1-dual-processing-replays)
tested both jack orders at three successive rotations for PiP, three
and four windows and the [synthetic DVR 1 path](#can-the-encoder-use-cvi2-without-a-sub0-display).
MAIN and secondary writers advanced together. The display reader
for MAIN remained selected. Only PiP selected OSC1.

No IPP1 post woke ND1 (`0x9849–59 → 0x7e063–76`, group
`0x3ffeeaf8`, mask 2). The nonzero format branch cleared +0x24
bit 29 at `0x8b9e–a9`. The ND1 manager also checks bit 29 or
+0x14 mask 0x180000 at `0x7dfc5–d4`. Even directly scheduling
`PQE_ND1_SetAddr` with that input row stopped at `0x7d787`
because +0x24 bit 21 was set (`0x88f9–0x8924`).

Clearing only bit 21 **in a guest copy** let the routine select
descriptor `0x3fff22f8` at `0x7d85f–7e`. MIF ID 22 then read
back the preceding DVR writer pair at `0xc901702c/0xc901732c`.
This descriptor differs from the three-window pool at `0x3fff2564`.
The other modes did not yield their writer pair. No application
handoff, supported request or physical read follows from this control.

### Does the H1 image helper receive the encoder input pair?

**No matching publication in the traced producer.** In kernel
`10adace3603b`, `venc_ioctl` calls `H1EncodeGetFrameImage` at
`0x9ddaa0`. After the [shared event](#does-an-h1-event-protect-a-frame-through-close),
the helper expects a per-channel record with stride 0x2b8 and
the pair at +0x1f8 (`0x9e27b8–e4`). We did not invoke the helper
or map any frames.

The [producer replay](../build.md#c1-dual-processing-replays) ran
H1 initialization and first open at `0x9e1d28/0x9e1f40` with
allocation, synchronization, hardware and work queue services
modeled. The helper's base slot was passed as an initialization
key to two mutex calls and a wait queue call. Open allocated a
0x2b0-byte context and linked it to the device at `0x9e1fb4–c8`.
The interrupt used that list and wrote the pair at context +0x26c.
Across four mailbox sequences, including two with delayed work,
we saw no producer stores to the helper's base slot or the context
region +0x1f8–20b. The worker received the latest queued pair.
An event in this model establishes no image delivery. Keep this
interface out of the device plan.

### Do AVI or sync counters prove receiver lock?

**No.** In the [interrupt controls](../build.md#c1-dual-processing-replays)
with receiver activation, cable, hot plug, PHY lock, clock and published
dimensions zero, an injected AVI cause still advanced counter 109 at
0x24b0 on either port. The increment precedes the packet storage
call (`0x75d3c8–e0`). This tests the driver's dependency on cached
state. It cannot say which causes real hardware generates without lock.

Both modeled revisions initialized LINK +0x5054 to 0x5f302. At
`0x75d840–44` that mask excluded bit 0, the ordinary VSYNC counter
61, and included bit 1, threshold counter 60 (`0x75dae4–0x75db08`).
Injecting each cause on each port advanced only the latter. This
is consistent with [the earlier zero VSYNC count](../device-tests/c1-journal.md#hdmi-1-timing-on-home).
Keep the paired test limited to packet activity. No additional TV
reads or changes to interrupts.

### Does the receiver loop publish both sizes before selection?

**Yes with both simulated signals locked.** The [six cold starts](../build.md#c1-dual-processing-replays)
used the [receiver loop](#does-hdmi-1-produce-fresh-timing-for-sub0)
with separate VMON inputs for HDMI 4 (720p60) and HDMI 1 (1080p60).
In two runs neither port was activated, two selected only one and
two selected both in opposite orders. In every case both dimensions
started at zero and appeared on scan 24 via `0x7518dc`. In the four
cases with at least one selection, the periodic display task sent
formats for the selected windows. No scan proves the hardware powers
or locks both links.

We then removed the supplied lock and clock on one side and changed
its modeled monitor size. For 12 scans its old size **and** stability
count 24 persisted without new monitor width reads. The other side
kept sampling. Restoring lock reset the affected count on scan 38.
Only that row published 1600×900 on scan 62. Cached dimensions alone
cannot establish that either source is still live.

### Can two different input sizes reach the display together?

**Yes at the address and window registers.** The [linked replay](../build.md#c1-dual-processing-replays)
used both jack orders and swapped the supplied 720p60 and 1080p60
signals. Both inputs were selected before the first receiver scan.
The control guest supplied source and submode messages in order
(0x52, 0x5a, 0x0c, 0x52). The periodic task after scan 25 supplied
each 36-byte filter and 100-byte format message at `0x64393c/88`.
Image A dispatched those pairs before the two [regions](#can-the-controller-place-the-two-hdmi-windows-side-by-side)
and unblank requests. Each region used its actual modeled input size.
We supplied matching CVI measurements and the [corrected schedule](#does-main-skip-every-other-input-pulse).

In all four cases, each row at +0x184 held its input size, both
960×540 rectangles matched the side-by-side request and both
mute reasons were clear by 400 simulated ms. The MAIN writer used
three pairs at 720p and four at 1080p. The secondary used three
in either case. The counts matched descriptor +0x30 bits 2–5 at
`0x3fff0ac0/0x3fff2564`. From 200 to 450 ms both reader sets
matched their respective writer sets, with at least twelve changes
each and no shared base. This covers selected command boundaries.
It does not establish scaling quality, DMA completion or a TV picture.

### Does HDMI 4 keep advancing when HDMI 1 loses sync?

**Yes in two simulations.** HDMI 4 kept MAIN throughout. HDMI 1
started on SUB0 at 1080p60 or 720p60, lost its modeled lock and
clock, then returned at the other size. The [loss replay](../build.md#c1-dual-processing-replays)
withheld secondary starts and ends, ran the periodic format task
after 12 receiver scans and again after 1 and 25 scans of restored
lock. It forwarded the filter and zero-size message, no change,
then the new format. We kept the region and enabled secondary starts
again only after the new format. No source reset or disconnect.

- Input pulses stopped after 450 simulated ms. The next display
  pass at 458.3 ms selected **one more previously written pair**.
  That pair stayed selected through the gap. This happened even
  in the control with the secondary task unscheduled.
- On a modeled timeout at `0x79436`, the task took the error path
  at `0x7947c–81 → 0x794d9`. We supplied 11 timeouts spaced 38
  scheduler ticks apart, treating the wait argument 62 as ms and
  rounding up. At 516.7 ms the display changed from 0x10 to 0x90
  with reason 0x03ec0000. Without those timeouts it stayed at
  0x10 with no reason. MAIN kept rotating with its dark bit clear.
- After resuming starts at 1200 ms, the secondary read address
  changed at 1258.3 ms, **before** its dark bit cleared at 1333.3 ms.
  It returned to three pairs and the new input size at +0x184.

These are ordered register observations under a supplied schedule.
Signal loss and darkness cannot stand in for read retirement.
Physical behavior and elapsed times remain unknown.

### Can the browser select a second HDMI texture?

**Candidate only.** A [signage app](https://github.com/jusii/LGLocalRemote/blob/9ffbee38b35658c8017de306a595851fabdca119/app/index.html#L94-L116)
adds `texture` to an external input. The saved C1 browser (`libcbe.so`,
`2eb542f9011c`) has a texture path. Only render mode 2 reached the copy
branch at `0x3295032` in six offline cases. The setter at `0x3296aa4`
forwarded the flag at player +0x58, logging VTG for 0 and VTV for 1.

Separately, the VR360 initializers at `0x82adb4` and `0x82aec4` requested
location/region 0/1 and 2/0 respectively. Both created window 0 in a
stubbed run stopped at resource acquisition. Neither call supplied a jack.
The signage attribute, player flag, initializer selection and kernel plane
are separate boundaries. No evidence connects all four on this TV.
No live browser, capture or resource request ran.

### Which HDMI input does VTV return?

**MAIN in all four offline cases.** The [plane replay](../build.md#c1-dual-processing-replays)
used both jack orders and both assignments of 720p60 and 1080p60.
O20 plane 0 at `0x670228` built five 960×540 requests and three
1920×1080 entries at `0x66dbc0`, then sent `0x5e [shared,2]`
through `0x682a40 → 0x64b3c8`. The host stopped before the wait.

In image A, `0xb6f00` consumed that request on MAIN. All 32 calls per
case sampled at `0xb7222` had the MAIN selector and dimensions.
`MCU_DE_IO_RunVR360` copied five pairs from `0x3fff0afc` into the
reply at +0x1f8 (`0xb730e–84`). They matched all five MAIN writer
pairs and none of the three secondary pairs. The display flags changed
after the request at 450 ms and returned to their prior values by
850 ms in every case. The replay assumes coherent memory, modeled
clocks and a synthetic shared page. No physical blanking, pixel content,
complete browser call chain or safe release was verified.

### Does FPP publish the secondary writer pool?

**No supported handoff found.** In [eight replays](../build.md#c1-dual-processing-replays)
with both jack orders and modes 1, 7, 8 and synthetic DVR 1,
all 64 calls at `0x86f8` passed MAIN (`0x3fffca88`) to `0xc5760`.
The FPP page pointer at `0x5035d900` was unset in this fixture.
Giving the routine a synthetic page and the secondary row instead
returned −1 at `0xc59ba` because the row failed the +4 mask 0xf00.

Isolating the table copy at `0xc58e1` after lifecycle calls selected
the same four MAIN pairs for both HDMI tags. Only a forced tag 0x20
in a separate guest selected `0x3fff2334` at `0xc599b`. This gave
the three secondary pairs in synthetic DVR 1 and zero entries in
the other modes. The separate IPP_X refresh (`0x1b889–9b → 0xc5704`)
used `0x3fff280c` when forced on and returned no matching pair.
None of these copies takes a frame lease. Actual FPP setup on the
C1 remains unknown.

### Can paired status confirm fresh receiver timings?

**No.** Both port readers distinguished modeled lock loss, but both
could still report the old rate after lock returned. The [paired replay](../build.md#c1-dual-processing-replays)
connected timing cache snapshots from the receiver loop to the two
status renderers (`0x6fd888/0x6fd828 → 0x73cb10`) using separate
simulated clock and lock banks on both O20 revisions. No report wrote
outside the guest stack. The callbacks also read live register banks,
unlike the RAM-only interrupt reports.

With equal clock rates across a size change, pending and stable sizes
disagreed for 24 scans after relock. With a 60 to 50 Hz change at the
same clock and no new AVI metadata, the loop read the changed total
width at LINK +0x1588. Both rows 9 and 14 still printed the old total
and 60 Hz through scan 65. The stable count stayed at 24. Row 9 uses
the pending record rather than a new measurement. The timing fixture
omits other interrupt causes and supplies clock and lock externally.
Keep the paired TV procedure limited to interrupt counts.

### What tells the receiver about a new rate at the same clock?

**A changed AVI video identification code (VIC) worked in the model.**
The [six cases](../build.md#c1-dual-processing-replays) supplied 720p or
1080p on the secondary input, both inputs selected, no loss of lock.
Only the secondary timing changed from 60 to 50 Hz at scan 38.
Synthetic AVI frames used VIC 4 → 19 or 16 → 31. See the [LG O20 archive](#what-does-lgs-public-o20-archive-show),
`core/hdmi20/hdmi21_engine/hdmi21_rx_snps_pdec.h:164–168`, and
kernel `0x741150` for the rate codes.

The B0 interrupt handler at `0x75d3c8–e0` advanced counter 109.
`0x75fa50–c0` stored the AVI record from LINK +0x1200–1210.
The fixture transferred those 19 bytes to the receiver guest without
other interrupt side effects. `0x739c98–a0` picked up VIC at +0x20f.
When the new VIC arrived immediately or four scans later, only the
secondary row reset its count. The first poll at that change sent
a zero-size format. The poll 24 scans later sent the original size
with 500 replacing 600 in the upper half of word 22. MAIN sent no
replacement. Repeated old VICs left the reported 60 Hz unchanged,
even though both counters reached eight in every case. The latter is
an inconsistent-input control. Do not infer the physical rate from
counter increases. No packet files or hardware were accessed.

### Can the secondary reader change cadence without stopping MAIN?

**Yes in image A with supplied clocks.** The [cadence replay](../build.md#c1-dual-processing-replays)
applied the [receiver messages](#what-tells-the-receiver-about-a-new-rate-at-the-same-clock)
to the paired display model. At 500 ms only the secondary CVI pulses
changed from 60 to 50 Hz. HDMI 1 at 1080p with immediate VIC and
HDMI 4 at 720p with delayed VIC both temporarily set the secondary
dark flag. With stale VIC on HDMI 1 the flag stayed clear.

In all three runs the MAIN luma writer advanced at 60 Hz across the
transition. Between 1200 and 1500 ms the MAIN reader at `0xc9007c2c`
changed address 18 times and the secondary at `0xc9007c4c` changed
15 times. The sampler uses one scan per 20 modeled ms and a 120 Hz
display schedule. Measured address changes are independent of whether
the picture is visible. The guest supplies CVI measurements separately
from the driver. This is no proof of a physical signal or safe shutdown.

### Does simulated 4K MAIN displace HDMI 1?

**No in the two [paired replays](../build.md#c1-dual-processing-replays).**
HDMI 1 stayed at 1920×1080p60. With HDMI 4 at 3840×2160p60,
the ARM64 guest sent 594000 in format word 23 for MAIN and
148500 for HDMI 1. In image A the MAIN row at +0x184 and +0x18c
held 3840×2160. At +0x194 it held 1920×1080. The words at
`0xc9014434/38` showed the same size transition. At 1080p60
on both inputs both words held 1920×1080.

Both runs selected the same four MAIN pairs and three distinct
secondary pairs. Each reader cycled through its own set with the
two 960×540 regions in place and both dark flags clear by 400 ms.
The model supplies monitor timing, effective clock and CVI inputs.
It does not establish the PS5 output mode, link negotiation, image
quality, available memory bandwidth or safe buffer release.

### Do the HDMI clock and data selectors agree?

**Yes in the B0 guest.** The [two-way check](../build.md#c1-dual-processing-replays)
matched three separate paths on C1 03.53.45.

| HDMI input | Receiver and clock index | CVI data code | Link metadata word |
|---|---:|---:|---|
| HDMI 4 | 0 | 0 | `0xc902608c` |
| HDMI 1 | 3 | 6 | `0xc9026098` |

Kernel `0x9eacf4–0x9ead0c` mapped the clock block. In both port
orders, `0x6813cc–440` kept CVI0/1/3 on MAIN while CVI2 took the
second clock at `0xc930500c`. See [LG O20](#what-does-lgs-public-o20-archive-show)
`chip/o20/sys/o20a0/cvi_syn_o20a0_reg.h:79–100` and
`chip/o20/pe/reg/pe_cvi_reg_o20a0.h:7–21`. The latter names data
bits 14–17. Image A table `0x502028ec` gave 0/2/4/6/10 for ports
0–4. The kernel MAIN check `0x7525c0–0x7526b0` decoded all five
uniquely. Substituting clock index 3 as the data code matched no port.

The receiver's metadata setter `0x73fde0` and firmware link reader
`0x882d0` agreed on all five words. Replacing either marker in the
guest changed only the corresponding result. We called that reader
directly with each CVI selector. This verifies numbering and register
routing only. It cannot verify simultaneous pixels or clock edges.

### What happens when MAIN occupies the secondary scaler?

**HDMI 1 stalled in every occupied case.** The [C1 replay](../build.md#c1-dual-processing-replays)
started from [4K60 plus 1080p60](#does-simulated-4k-main-displace-hdmi-1).
We supplied the [display service decision](#hdmi-4-startup-replay)
as a separate input. At modeled revision 0x24b0, MAIN control
`0x982910` reached `0x666788 → 0x666864 → 0x66b7a4`. The secondary
state at `0x215fba8+0xd4` was 1, so the explicit window close for state
2 never ran. Request `0x40046134` reached `0x63de14 → 0x64a1ac`.
Setting the control sent `0x5a [9]`, clearing it sent `0x5a [0]`.
See [LG O20](#what-does-lgs-public-o20-archive-show) `include/de_kapi.h:2441–2455`.

| Image A command order | Secondary writer | Secondary display |
|---|---|---|
| Set occupied at 60 Hz | Inactive tag 0xfe | One pair, dark |
| Clear occupied | Still 0xfe | Still dark |
| Reapply PiP mode, multi-window and HDMI 1 source | Tag 0x12, three pairs | Three pairs, dark bit clear |
| Send 4K120 format, then occupied | Inactive tag 0xfe | One pair, dark |
| Send occupied, then 4K120 format | MAIN companion tag 0x11, four pairs | One pair, dark |
| 4K120 timing alone with PiP retained | HDMI 1 tag 0x12, three pairs | Three pairs, dark bit clear |

The last three cases started independently from the same 60 Hz state.
Each count covers the final 20 updates. MAIN selected four pairs in
every case. Only the occupied-first transition reached the merge open
at `0x79031`. Both rows then held 1920×2160 at +0x184 and the second
writer's luma address tracked MAIN plus 2400 on every sampled update.
Seeing two active writers can therefore mean **one** HDMI source.

Timing words, pulses and service requests were modeled. The
[HDMI plug-in](#when-does-hdmi-signal-mode-block-video-notifications)
can require the scaler before publishing a signal. This replay cannot
establish actual command order, automatic restoration, pixels or read
completion. Use fixed 60 Hz without VRR or FreeSync as the first
paired picture baseline if that trial becomes safe.

### Does releasing the secondary scaler restore HDMI 1?

**No automatic recovery in the [paired driver and firmware replay](../build.md#c1-dual-processing-replays).**
After [mode 9 cleared](#what-happens-when-main-occupies-the-secondary-scaler)
at fixed 60 Hz, each of three groups of 25 receiver scans and one
display poll (`0x66c038`) still queried 3840×2160 on port 0 and
1920×1080 on port 3. None sent a new command. A change to 720p60
on HDMI 1 produced filter and format messages, but the row stayed
inactive. The kernel's `v4l2_vsc_keep_submode` at `0x66bf90` has a
direct caller in the diagnostic write path (`0x637ed4`). Its value
4 submits zero at `0x66bfc4`. Leave diagnostics alone.

Reissuing the same window property and source in the kernel guest
produced `0x5a [1]`, `0x0c [1]`, `0x52 [1,6,1,3,3]` in that order.
From the same released state only that sequence restored tag 0x12,
three rotating secondary pairs and both dark bits clear. Window
settings alone, source alone and the source sent before the window
settings all left tag 0xfe, one selected pair and SUB dark. MAIN kept
four pairs in all five cases. This isolates an ordering requirement
in the tested commands. Actual service retries and buffer safety
remain unknown.

### Can repeated video updates clear PiP?

**A repeated free state sent no reset in this helper.** In
[16 C1 service cases](../build.md#c1-dual-processing-replays) we
supplied the requested flag at `doOccupySubScaler` (`0x64a28`) using
saved videooutput `e3f86a398e68` and Starfish `344afde92a52`.
The call sites in video updates and disconnect are `0x6de12` and
`0x6f4c2`. Nonzero sink ID 1 left before the getter in all eight
controls. MAIN read `0x982910` via `0x1bc84 → 0x1550c`. With a
successful read, only a change between 0 and 1 reached
`0x1bc20 → 0x1545c`. With a simulated read error the helper used
zero, so a clear request never reached the setter. Service messages
alone cannot confirm that the scaler became free.

The guest supplied virtual dispatch, logging and ioctl results and
stopped at response construction. No source or PiP setup was issued
by this helper. [Recovery](#does-releasing-the-secondary-scaler-restore-hdmi-1)
would have to come from elsewhere. No live control was used.

### Does display suspend acknowledge GSC1 shutdown?

**No acknowledgment in the C1 driver path.** In [32 saved-kernel cases](../build.md#c1-dual-processing-replays)
at 0x24af and 0x24b0, `DE_HAL_Select_Chip` installed row 4 at
`0x64bdd0` with reset at `0x64be6c–8c`. `DE_suspend` called it
with 1 at `0xb2c604–08 → 0x64cbc0`. The entire O20 target at
`0x6828a0–a4` returns zero without a register access. The caller
checked the subsequent save result at `0xb2c610`.

The save loop copied ten device records and their input data. With
`0x2146884` set, resume tried the first device at `0x640744 → 0x63b29c`.
Only an enabled MAIN generated a source call, always window 0 at
`0x63b350`. An enabled second row alone generated none. With
the flag clear, `0xb2c5b0` skipped the resource resume. We supplied
the records, IPC availability, allocation, logging and successful
lower device calls. Both firmware reload and initialization were
stubbed on the unavailable branch. No power transition was performed.

The separate O20 bus suspend callback `0xa29ad4–d8 → 0xa2a4d8`
copies seven mapped words (+0x24 through +0x3c) per present
[MPRO](#do-we-have-a-gsc1-transaction-trace) row at `0xa2a518–54c`.
[LG O20](#what-does-lgs-public-o20-archive-show)
`chip/o20/sys/o20a0/gsc_syn_o20a0_reg.h:18–56` describes clock,
reset and clock checks. None establishes a block on new requests
and completion of outstanding reads. Keep power operations out of
the cleanup procedure.

### Do the extra HDMI allocations protect the secondary frames?

**No in the [O20 allocation replay](../build.md#c1-dual-processing-replays).**
The driver has two dynamic pools named `de-btbuf-m0` and
`de-btbuf-m1`, separate from the [boot reservation](#can-sub0-have-a-permanent-exclusive-pool).
At `0x649064` a nonzero window bypassed the allocation. In 24
cases spanning both modeled revisions, both jack orders, two size
settings and three delays, secondary HDMI first allocated neither.
Opening MAIN requested two 5 or 20 MiB blocks with 1 MiB alignment
(`0x6491b8 → 0x683e6c/90`). Clearing MAIN while the other input
was still selected freed both (`0x649358 → 0x683f28/38`).
The guest supplied allocations, locks, selector success and IPC delivery.

The six-word message `0x59` at `0x649218` precedes MAIN source
selection. Image A's `MCU_DE_IO_SetFrameDelay` at `0xb649c–0xb64df`
rejected window 1. For window 0 it read only the window and delay
words. Replacing the remaining four words with markers made no
difference. With delays 0, 1 and 2, the [paired fixture](#does-simulated-4k-main-displace-hdmi-1)
used the same four MAIN and three secondary address pairs for writing
and display. These controls establish no dedicated SUB0 storage or
hardware completion. No active device operations.

### Can the CVI pixel getter observe HDMI 1 passively?

**No.** In [eight C1 kernel cases](../build.md#c1-dual-processing-replays)
with both O20 revision controls, either [MAIN HDMI code](#do-the-hdmi-clock-and-data-selectors-agree)
and either window index, the getter at `0x665390–a4` passed the
window to `0x66ad58`. The latter replaced that argument at
`0x66ad78` before calling the reader. Both indices produced the
same initial reads from the MAIN CVI bank. The first two were the
selector and size (`0x669afc/0x669b10`). Neither selected CVI2.
Every guest stopped **before** the register write at `0x669b98`.
All input words were synthetic. No pixels were collected.
Keep this getter out of passive discovery.

### Can link changes disqualify a paired sample?

**Yes, as a reason to withhold a positive result.** For the owner's
1080p target the [updated filter](../../scripts/c1-hdmi-pair-activity.awk)
uses two additional counters already present in each approved RAM
report. The [driver replay](../build.md#c1-dual-processing-replays)
checked 18 pairs of reports using the saved C1 kernel `10adace3603b`
and simulated interrupts on both ports.

| Report index | Event | Result at 0x24af and 0x24b0 |
|---|---|---|
| 10 | TMDS clock off state changed | Incremented only on the addressed port at `0x75a3d8–e8` |
| 28 | TMDS valid state changed | Incremented only on the addressed port at `0x75bb24 → 0x75bcc4` |
| 11 | TMDS clock lock changed | Mask excluded bit 4. No increment when supplied alone. Exclude from the filter. |

The modeled masks at LINK +0x5014 and +0x5034 were 0xc2e00022 and
0xb on both ports. The guest supplied causes independently. The
[host check](../../scripts/hdmi-receiver-decoder.cjs) requires rising
AVI 109 on each input with neither link counter changing. Earlier
events may leave nonzero totals. A changed count shows no direction.
A flat one cannot rule out a masked or missed event. Alternating
bursts can increase both AVI totals between sequential samples.
Only report packet activity. These counters do not identify resolution,
simultaneous lock, frame ownership or a moving image. No device samples.

### Can paired samples distinguish simultaneous and alternating traffic?

**No.** In the [host collector replay](../build.md#c1-dual-processing-replays)
with modeled 0x24b0 receiver interrupts, each of two intervals had
eight AVI events per jack. One schedule interleaved them. The other
sent all eight on HDMI 1 before any on HDMI 4. The saved C1 driver
produced byte-identical reports at all three sample points. Both
schedules returned `packet_activity`. Adding a TMDS valid change on
HDMI 1 gave `inconclusive` despite the same packet counts. These
schedules test what the observation can distinguish. They do not model
how a particular HDMI transmitter generates packets.

The [collector](../../scripts/collect-hdmi-pair.cjs) ran against the
simulated reports via a fake connection, local fixture paths and Git
Bash with a host timeout. The TV shell, source state and actual SSH
session were not tested. With two active sources, this check can
establish recent activity at both ports. It cannot certify simultaneous
lock, separate scaler ownership or concurrent motion.

### Can the graphics scaler acquire HDMI for a pane?

**Verified offline on C1 03.53.45.** The resource configuration
(`50609323ba9e`, lines 277–292) lists four `GP_SCALER` units alongside
one MAIN and three SUB units. Their function matters more than their count.
In `libav-connector.so.1` (`c7cffeb1437f`), the sink converter at
`0x184e0` returned 2, 4 and 8 for `main_video`, `sub_video` and `graphic`.
With state 1 and a synthetic connector, the first two reached the video
connection update and window punch-through calls. For 8, VideoConnector
returned an empty request (`0x12ddc → 0x13010`) and success without that
update (`0x13ed8 → 0x13fee → 0x1405c`).

LSMConnector requested 1, 2 and 4 graphics units for 960×540, 1280×720
and 1920×1080 (`0x14824`, `0x145bc`, `0x14f48`). It reached surface
attach and detach (`0x14b4a`, `0x14dcc`). Even 0×0 requested four,
then failed before attach. The twelve ARM cases modeled runtime helpers,
skipped log formatting and stopped at external calls or request fields.
No resources were granted. **Unsupported as an HDMI acquisition method.**
A separate producer would have to supply frames to that surface.

### Does the HDMI output pad supply a graphics buffer?

**No producer verified on C1 03.53.45.** In `video-hdmi.elf`
(`f6b8e5c055b4`, `0x35f82–0x35ffc`), `VideoHdmiSrcPad` declares
`video/hdmi`. Its constructor passes the function object at +0x194 to
`libelement-base.so.1.0.0` (`951ffed42164`, `0x28d74–0x28ec4`),
which binds it to `pushBuffer`. The binding lets a producer **send**
an existing buffer. Calling it with a synthetic buffer and empty context
reached `handleBuffer` once with an active pad and a connected sink.
The other three combinations returned −1 (`0x284a0–0x28646`).
Runtime helpers and the receiving method were modeled.

The HDMI element's direct accesses to +0x194 through +0x1a0 in
`0x34d88–0x3b800` handled construction and disposal. No direct invocation
appeared. This scan cannot exclude indirect aliases. The matching
`video-sink.elf` (`61fcee10303e`) registers method handlers
(`0x93f0/0x943e/0x948c`) and has no pad, buffer, surface or graphics-size
procedure imports. The separate Starfish player (`0b0f665415e6`) selects
role 8 at `0x42ba8–0x42bbc` and passes dimensions to `setGraphicSize`
at `0x46144/0x4619e/0x461da/0x46204`. None of these calls demonstrated
an HDMI frame handoff. No new TV test follows from this route.

### Can losing one HDMI cable delay the other picture?

**Yes in the receiver model if the other input was already waiting
to unmute.** Twelve runs on C1 kernel `10adace3603b` covered both O20
revisions and unplug directions at two supplied 148.5 MHz clocks.
After initial video mute released at 900 ms, the normal hold became
500 ms. Removing the other 5 V signal reset this **shared** threshold
to 900 ms. The surviving input's receiver row and mapped banks stayed
untouched during disconnect. The unplugged row lost power, hot plug and
lock, yet retained its cached clock.

| State of surviving input | At 490 ms | At 500 ms | At 890 ms | At 900 ms |
| --- | --- | --- | --- | --- |
| New timed mute, both cables present | Muted | Clear | Clear | Clear |
| Already clear when peer unplugged | Clear | Clear | Clear | Clear |
| New timed mute, peer unplugged | Muted | Muted | Muted | Clear |

Times are relative to the second mute or equivalent control instant.
The receiver scan took `0x74e4b0 → 0x74ec70 → 0x74eccc`.
Disconnect copied the initial hold into `0x1d18d64` at `0x745a48–50`.
The timed check at `0x74e730 → 0x750184 → 0x73a798` compares that
word against elapsed time from the port's own +0x87c timestamp.
Release restores the normal hold at `0x73a8e0–f8`.

The guest supplied the running thread flag, clock, link and timed mute
entry, with audio calls modeled. This measures receiver mute bits only.
It establishes neither uninterrupted motion nor a safe buffer release.
Keep both cables steady in the passive test. A later continuity trial
should distinguish an already moving peer from one still starting.

### How far does the receiver get from two absent cables?

**Both ports reached hot plug before either was selected.** Ten offline
runs on C1 kernel `10adace3603b` began with both cables absent, a
running receiver thread and four scanned ports. Unlike the earlier
[power check](#does-attaching-the-second-port-power-down-the-first),
each 20 ms iteration ran the loop from `0x74e3c0` to `0x74ed70`.
It detected 5 V, called the cable handler at `0x74ec68`, initialized
the PHY, reset the link and raised hot plug at `0x74f674`. The model
supplied a 148.5 MHz clock, lock and 1080p60 timing **only after**
hot plug. Receiver activation stayed clear.

| Modeled 5 V arrival | Hot plug | First stable size | Video mute clear |
| --- | --- | --- | --- |
| Both on scan 2 | Both 3 | Both 28 | Both 50 |
| First on 2, second on 60, either order | 3 and 61 | 28 and 86 | 50 and 88 |

For each O20 revision the first port stayed stable during the late
attachment. Withholding one response left that port at zero size even
when its mute cleared. This control rules out using mute alone to test
lock. The timing figures are scan numbers, not measured TV latency.

The shared word at `0xc330004c` changed from a synthetic `0xffffffff`
to `0xe0e0ffff` on first attach and stayed there on second attach
(`0x74fed4–0x74ff1c → 0x74f650`). Both revisions cleared the two
five-bit I²C gating fields for EDID and link. See the [LG archive](https://opensource.lge.com/product/list?keyword=OLED55C14LB&schType=1),
`soc/o20n_mt7921.tgz` (`5a298d94dfe3`),
`lg_kdriver/chip/o20/sys/o20a0/wov_syn_o20a0_reg.h:301–330,429–432`.
The guest modeled external services and omitted audio, content services
and CVTEM polling. Actual source negotiation and concurrent lock remain
unknown.

### Can a second input join an already running pane?

**Yes at the simulated display registers in both orders.** The cold
receiver loop (C1 kernel `10adace3603b`, revision 0x24b0) fed the
periodic display controller at `0x66c038`. The first port arrived on
scan 2 and its window was selected on scan 54. The other cable arrived
on scan 84. Each input used one source command (0x52), with PiP mode
and window 1 set before the HDMI 1 source. HDMI 4 stayed on MAIN.

- Selecting the second port on scan 81 produced zero size, then only
  0x35 and 0x0d on scan 110 with 1920×1080 at 60 Hz. No second connect.
- Waiting until scan 114 produced the stable dimensions immediately.

The replay transferred receiver state between ARM guests at sampled
scans. It sent the resulting commands to image A (`87f5f0cf1733`) and
supplied the side-by-side region, unblank and synthetic CVI pulses
only when each size was nonzero. The simulated clock could advance
to the end of a pending task before the next dispatch. From 400 ms
onward the first reader kept its original address set and stayed
unblanked. Consecutive changes were at most 16,667 µs apart. The four
cases ended with four MAIN and three disjoint SUB pairs, both dark bits
clear and both 960×540 rectangles in place. No negotiated link,
application ownership, physical pixels or safe teardown was tested.

### Can a centered HDMI pane move aside before its peer has timing?

**Verified in image A only.** Reuse the two [early selection](#can-a-second-input-join-an-already-running-pane)
schedules (receipt `5596e8539ec9`). Select HDMI 1 on SUB0 first
or HDMI 4 on MAIN first. Model a 960×540 rectangle at (480,270)
as in [the inset lab](../../native/phase2-hdmi-sub0/session.cpp#L261).
At scan 81 move it to its side with one region message (0x68).
Issue the peer's region and unblank (0x1f) once while its size is
zero. At scan 110 send only its pending 0x35 and 0x0d timing messages.

Before timing, the first reader had moved and the peer's region
registers still read zero. Both cases ended with MAIN at (0,270) and
SUB0 at (960,270), both unblanked. The first reader's dark bit stayed
clear from 400 ms. Both readers' address sets and change timestamps
matched the corresponding delayed-region control exactly. This covers
the modeled controllers, register pairs and supplied pulses. It does
not verify service acceptance, app access, pixel motion or cleanup.
There is no reason here to retry a connect or reapply a window on a
timer.

### Can HDMI 1 keep SUB when HDMI 4 gets MAIN without a takeover?

**Yes in the saved C1 allocators.** Six isolated runs started with
an empty [linked queue](#one-queue-with-both-receivers-main-and-sub).
We paired the HDMI 1 video request with a separate media client's
non-evicting request for three SUB units, and HDMI 4 with the only
MAIN request. Each video receiver used TVRM purpose 32. The guest
assigned frontmost status to the shared synthetic app. It supplied
registration, transport and distinct activity times.

In either order the first receiver got VHDMIRX[0], the second got
[1], and the input indices were 0 for HDMI 1 and 3 for HDMI 4.
For HDMI 1 first, MAIN stayed free through the SUB grant. For HDMI 4
first, SUB stayed free through the MAIN grant. Both orders ended
with SUB indices 2,1,0 and MAIN[0]. No policy action or queued request
remained. No HDMI 1 video child had to give up MAIN in this model.

**Scope each close to one pipeline.** In `tvrm.elf`
(`82b6ef471b79`), release at `0x64bc0 → 0x4ed78` uses a pipeline
name, input and purpose. Entering the latter for either video pipeline
released only that input and receiver. The other kept its index even
when index 0 became free. In contrast, reporting loss of the shared
peer at `0x4f714 → 0x4f7b6` released **both** receiver rows. In all
cases the separate scaler registrations remained allocated. This
models the receiver event alone, with no display or scaler teardown.
The app still lacks a verified way to bind the HDMI 1 receiver to
that SUB grant.

### Does PS5 audio displace either HDMI picture grant?

**No in the modeled queue.** The C1 HDMI watcher constructs purpose
32 and 64 entries (`libextinput-service`, `7e497c76c377`, `0x85bb2–0x85bfc`).
Extend the [independent requests](#can-hdmi-1-keep-sub-when-hdmi-4-gets-main-without-a-takeover)
with separate purpose 64 pipelines. The media configuration
(`50609323ba9e`, lines 62–70,98–100) supplies two ADEC, five
ADEC_BANDWIDTH and two AHDMIRX units. The saved external-input count
also gives two audio receivers.

In eight ARM runs across both video orders, HDMI 4 audio received
AHDMIRX[0], two bandwidth units and one decoder. Neither video
receiver nor either scaler changed. Releasing that audio pipeline
before requesting HDMI 1 audio let the latter take the same units.
All four original video rows stayed equal at every checkpoint.

**Keep one audio source.** Local TVRM capacity is independent of the
central pool. With both audio requests overlapping, TVRM compared
used plus requested against capacity (`82b6ef471b79`, `0x4dc62–86`).
AHDMIRX (2 of 2) and bandwidth (4 of 5) fit. The fixture lacked an
audio decoder provider and returned zero for ADEC. That case and a
synthetic one-decoder provider reached the conflict callback at
`0x608d8` naming the first audio pipeline and AHDMIRX/ADEC. We stopped
at callback entry. With a synthetic two-decoder provider both requests
fit. Actual local ADEC capacity is unknown. No sound, video output,
audio switching controls or device permissions were tested.

### Can audio move between the two video pipelines?

**Verified for allocation only.** The previous model used separate
audio IDs. This time TVRM used the existing HDMI pipeline ID for
each purpose 64 request and release, with both purpose 32 grants and
both scalers already held. In four runs (both startup orders, modeled
app observer off and on), the same audio units passed from HDMI 4 to
HDMI 1 and back after releasing each previous audio grant.

The repeat foreground call checked `media-server.elf` (`1f3a45553139`)
at `0x58f60 → 0x6df54`. In `tvrm.elf` (`82b6ef471b79`) purpose
release at `0x4ed78 → 0x4ee18 → 0x4ee2e` passed only AHDMIRX[0],
ADEC[1] and bandwidth [3,4] to the central server. All seven snapshots
per run retained the same two local video rows and all four central
registrations. Neither receiver client unregistered or requested
another handle. There was no central policy action. This tests the
queue under simulated registration and transport. A service caller,
audio output switching and uninterrupted video remain unverified.

### Can one app open both display contexts from idle?

**Verified offline on saved OLED55C14LB 03.53.45 code.** Eight runs
covered both opening orders, both sides and both first removals. Each
started with an empty client list and two idle sinks. One modeled
app registered two distinct contexts. The first pane moved from center
to its half before the other joined. Each kept 1920×1080 at 60 Hz
and its own 960×540 rectangle, at x=0 or 960 and y=270.

| Input | Service context | Plane | Source message 0x52 | AV scaler port |
|---|---|---|---|---|
| HDMI 1 | SUB grant ID | 45 | 1,6,1,3,3 | 1 |
| HDMI 4 | MAIN pipeline name | 44 | 0,6,0,0,0 | 0 |

In `videooutput` (`e3f86a398e68`) the two registrations at `0x694ec`
and connects at `0x6f930` generated distinct targets at `0x34a20`.
Video data and window handlers (`0x6cce4`, `0x708e0`) took each mask
from 18 to 16 to 0 and sent one unmute per context at `0x34ef2`.
Disconnect and unregister (`0x6ec1c`, `0x6805c`) left the survivor’s
sink, VAL connection, dimensions, rectangle and zero mask intact.

The harness compared the source words with step 161 and used step 163
grant snapshots as prerequisites. It supplied the context mapping,
ordinary MAIN occupancy (zero at `0x64b38`), successful region checks
and AV transport. No grant enforcement, AV delivery, pixels or physical
drain were established. The single-pane app stays unchanged.

### Can the same video mute caller control both panes independently?

**Verified offline, OLED55C14LB 03.53.45.** One saved AV manager
(`26b8ad941462`) processed the [two contexts](#can-one-app-open-both-display-contexts-from-idle)
in a shared map. Starting from empty owner and target lists, the same
modeled caller muted each context at registration. Adding its scaler
target produced a mute control. The duplicate mute added no second
owner. Each window update then unmuted only its own port. The other
pane stayed unmuted through the first disconnect.

| Delivery to first pane closed | Driver requests for that pane |
|---|---|
| In order, eight cases | Mute, unmute, mute |
| Hold window unmute until between close mute and target removal, eight cases | Mute, unmute |
| Hold until just after removal, eight cases | Mute only |

The two delays are synthetic ordering controls. They establish neither
reordering on Luna nor a physical read stop. The second pane always
kept its original sequence. Never rely on mute for release.

The guest ran map lookup `0x1df18`, owner changes `0x21400`, target
replacement `0x21660 → 0x25f1c` and driver dispatch
`0x259f4 → 0x2596c`. It intercepted control `0x980923` on distinct
simulated handles. It supplied registered contexts, translated scaler
and none to one and zero targets, and modeled library calls. Transport,
JSON validation, unregister and hardware were outside this test.

### Does disconnect wait for the AV manager to mute the pane?

**No in the saved service replay.** For either pane closed first on
OLED55C14LB 03.53.45, `videooutput` (`e3f86a398e68`) asked to mute
(`0x34ef2`), requested target removal (`0x34a20`), then invoked VAL
disconnect (`0x65344`). Both AV calls went through `makeCall` at
`0x23dc4`. No response callback ran. With simulated return values
of both zero and one, VAL cleared the connection, the source message
0x52 selected no input and the service still replied true at `0x50dc4`.

Separately, feeding these requests to the [paired AV guest](#can-the-same-video-mute-caller-control-both-panes-independently)
in order produced a final driver mute only if the mute request arrived.
Withholding both calls or delivering just target removal left the last
request at unmute. The other pane's driver sequence was unchanged.
These are injected delivery cases. Actual delivery and hardware state
are unknown. A successful disconnect cannot certify even this mute
step, let alone that all pending reads completed.

### Can one media grant bind HDMI 1 and SUB for the stock receiver?

**No in the saved C1 queue.** One simulated media client asked for
HDMI_INPUT[0], a VHDMIRX and all three SUB_SCALER units in a single
`tryAcquire`. We tested each receiver choice before and after the
normal HDMI 4 video request. The [linked allocator](#can-hdmi-4-get-a-central-receiver-while-hdmi-1-keeps-its-own)
used one foreground app throughout, with separate client registrations.

| Direct receiver choice | Result in six cases |
|---|---|
| 0 | Direct first made HDMI 4 ask for receiver 0 back. HDMI 4 first made the direct try fail with no partial allocation. |
| 1 | Both orders held the five direct units alongside HDMI 4 on receiver 0 and MAIN. A subsequent HDMI 1 open requested release of input 0 and receiver 1. |
| Unspecified | Both orders assigned receiver 2 alongside HDMI 4 on receiver 0 and MAIN. An HDMI 1 open requested release of input 0 alone. |

In all four coexisting cases, TVRM knew only HDMI 4 locally. It tried
HDMI 1 as a new client and then issued a regular acquire. The central
queue asked the direct client to release the conflicting resources.
None of the requests included SUB. Each replay stopped at the policy
request before any handoff. The single grant cannot serve as a stock
HDMI 1 open. Keep [separate receiver and display registrations](#can-hdmi-1-keep-sub-when-hdmi-4-gets-main-without-a-takeover).

OLED55C14LB 03.53.45, offline only. TVRM `82b6ef471b79`, purpose 32,
`0x45a38` and `0x39f28`. Media server `1f3a45553139`, `0x576c0`
and `0x562b8`. Manager `241500b9b1ad`, queue `0x2ac20`.
Registration, admission and transport were modeled. Central indices
establish neither signal routing nor protection after client loss.

### Can the HDMI port count or timing log prove overlapping lock?

**No.** Eight offline OLED55C14LB 03.53.45 cases compared both input
orders at 0x24af and 0x24b0 with and without overlapping lock. From
the [cold start](#how-far-does-the-receiver-get-from-two-absent-cables),
the simulated first port either stayed locked or lost lock on scan 62.
The other first locked on scan 63. Through scan 96 the two cases
had 34 versus zero scans with both lock flags set.

- In kernel `10adace3603b`, both published 1920×1080 at scans 28
  and 86. Both retained both sizes at scan 86. For each order and
  revision the six timing events matched by scan, site and port,
  including the updated sizes. They came from clear at `0x73eca0`,
  stable at `0x7518c0` and update at `0x73eb2c`.
- Loss itself produced a distinct call at `0x7732bc` or `0x77a098`.
  HDMI initialization enables level 2 for the timing messages
  (`0x6f5d90–94`) and disables level 11 used by that loss message
  (`0x6f5e08–0c`). The writer checks masks at `0x9f3554–70`.
  Actual logging settings and retention remain unknown.
- The link, PHY and video configuration reports use `0x6fa1b0`
  and a table copy at `0x73b328–c4`. Across 124 scans including
  cable removal, only the local mute hold field changed among
  626 entries at scan boundaries. `NUMBER_OF_ACTIVATED_LINK`
  at `0x1d19494` stayed at the configured scan count of four
  even with both tested cables absent.

Lock, clocks, timing, option zero and cable states were synthetic.
The replay intercepted calls before the log writer. It compared
specific events, not entire logs. Keep both reports out of the
paired procedure. No TV log read or logging change.

### Can the HDMI pipelines share a video element despite different jacks?

**Yes if the receiver index repeats in the model.** With the actual
[allocator replay](#can-hdmi-1-keep-sub-when-hdmi-4-gets-main-without-a-takeover)
indices 0 and 1, the saved C1 playback factory created two HDMI
plug-in objects, two message objects and two sinks. Their logical jack
bytes were 1 and 4 in either order. The four controls below change
only the modeled resource and input descriptors. No receiver opened.

| Second request relative to first | Both startup orders |
|---|---|
| Different jack and receiver (allocator result) | New input, message and sink |
| Different jack, same receiver (control) | Reused input still named the first jack. Reused message. New sink. |
| Same jack, different receiver (control) | New input, message and sink |

In OLED55C14LB 03.53.45 `libextinput-service` (`7e497c76c377`),
the configuration constructor at `0x40aec` produced two purpose-32
HDMI lists, each pairing `video-hdmi` with type 15 (VHDMIRX) and
`video-sink` with no required hardware resource. In `libgibb-pipeline`
(`98c22261bab5`), conversion `0x292d8` copied the supplied port byte
at `0x29344 → 0x293e4`. Factory `0x1eb34` compared type and port
for message sharing (`0x1df18–2c`, `0x1df86–9c`) and input reuse
(`0x1f25a → 0x1e980–94`). The sink took the new path at `0x1ecd6`.
The guest ran the saved constructors via `video-hdmi` (`f6b8e5c055b4`)
at `0x36838` and `video-sink` (`61fcee10303e`) at `0x976c`.

The fixture supplied TVRM reply fields, selected the matching config,
modeled the previous pipeline's element map and registry lookup, and
checked the returned object identities and logical jack at +0x184.
This stops before hardware port selection, scaler acquisition or
playback. Two display sinks alone cannot establish input independence.

### Do both HDMI plug-ins keep polling their own hardware ports?

**Yes in the C1 driver replay.** For OLED55C14LB 03.53.45, sixteen
runs covered two chip revisions, both startup orders, either first
removal and two close paths. The [factory objects](#can-the-hdmi-pipelines-share-a-video-element-despite-different-jacks)
opened separate simulated handles to the same receiver device.
We supplied the [model mapping](#what-does-the-native-callers-fixed-port-5-select)
to the port setter. The plug-ins then constructed their own drivers.

| Logical jack | Supplied hardware index | Input selected by plug-in | Timing provider index |
|---|---|---|---|
| HDMI 1 | 3 | 4 | 3 |
| HDMI 4 | 0 | 1 | 0 |

**The general input query is shared.** It returned the last selection,
even when that handle closed first. Each timing request instead
carried the sending object's port. The [timing correction](#can-the-two-hdmi-plug-ins-accept-independent-1080p60-signals)
limits this earlier result to routing. Changing the synthetic active
width marker from 600 to 500 raised only its change
flag. The survivor continued to poll its own port and detected a
second independent change after its peer closed.

**Disconnect matters.** Normal plug-in close requested disconnect on
its own port before closing. Only its activation byte cleared. Calling
the receiver file release alone left both bytes set. After normal close
of the survivor, the abandoned port's flag remained set. This isolates
the file callback. It does not simulate full process death, external
service recovery or SUB0 reader shutdown.

- `video-hdmi` (`f6b8e5c055b4`), port storage and driver construction
  `0x38132 → 0x3803a → 0x4070a–38 → 0x34164`, open and connect
  `0x34d8c → 0x3396a` and `0x34e74 → 0x3383c`, timing
  `0x3c0e8 → 0x3c024 → 0x33b64`, close `0x34e24 → 0x3b9d2–e2`.
- Kernel `10adace3603b`, shared selection `0xb316cc` and
  `0xb315cc`, timing control `0x985900` at `0x793aa0–b4`
  and `0x7961c0–d4`, disconnect `0x793730`, release `0xb3174c`.
  The guest translated ioctl structures and modeled timing and mode
  providers, worker synchronization, diagnostics, V4L2 core helpers
  and memory copies. No device I/O, pixel transfer or live timing.

### Do both display requests follow their linked HDMI sources?

**Yes in eight offline C1 runs.** On the saved OLED55C14LB 03.53.45
libraries, we opened the [two factory objects](#can-the-hdmi-pipelines-share-a-video-element-despite-different-jacks)
in either order and started their sinks in either order. The earlier
[single sink replay](#which-hdmi-pipeline-does-the-service-monitor-close)
supplied linked information. This time the base library created and
queried the links. We supplied the hardware map to each HDMI plug-in.

| Source | Receiver index by startup order | Linked hardware index | Render request |
|---|---|---|---|
| HDMI 1 | 0 or 1 | 3 | `sourcePort=3`, MAIN |
| HDMI 4 | 1 or 0 | 0 | `sourcePort=0`, MAIN |

In four crossed controls, each sink kept its context but picked up the
other source's hardware index. Two distinct proxies and correct port
numbers still produced **two MAIN labels**. No request reached allocation.

- `video-hdmi` (`f6b8e5c055b4`) at `0x37eec`, `libelement-base`
  (`951ffed42164`) link at `0x1bc34`, lookup at `0x1aed8`, open and
  start at `0x1a358` and `0x189b0`.
- `video-sink` (`61fcee10303e`) at `0xa840`, `0x992c`, `0x99ca`,
  `0x9a40` and `0x9c20`. The replay supplied normal windows, modeled
  threads and service replies and stopped at render-ready. This tests
  port propagation after explicit linking. Real grants, role assignment,
  simultaneous video and release remain unknown.

### Can a stopped HDMI pane still compete for MAIN?

**Yes in the C1 replay.** For OLED55C14LB 03.53.45 we gave both
[linked sinks](#do-both-display-requests-follow-their-linked-hdmi-sources)
normal windows in one foreground app. Each queued its own connect.
Stopping either sink returned zero and queued a disconnect in its own
event loop. The other queue stayed intact. The saved connect still
asked for MAIN after stop. It could affect the other pane through
the shared allocator.

| Modeled dispatch after stop | Cases | Central result |
|---|---:|---|
| Earlier registered child ran first, then the later child | 4 | Later child requested release of the first child's MAIN. In two cases the stopped child made that request. |
| Later registered child ran first, then the earlier child | 4 | Earlier child was refused. In two cases the stopped child held MAIN and the surviving child lost its request. |
| Stopped child's connect and disconnect both ran before the survivor's connect | 4 | Stopped child connected then released MAIN. Survivor acquired MAIN without a policy request. |

Each order included both physical port assignments. Both receiver
grants stayed intact. The guest stopped at refusal or the first release
request, before any policy handoff. These results depend on supplied
registration times and event order. They do not establish which
schedule occurred in the physical browser test.

- `libelement-base` (`951ffed42164`) start and stop at `0x189b0`
  and `0x18af8`, `libav-proxy` (`bcbd9740e258`) foreground at `0x6cd8`.
- `libav-connector` (`c7cffeb1437f`) timer creation and attachment
  `0x1705c–0x1707e`, connect `0x1bf60`, acquire `0x1b644`, output
  `0x13f58`, disconnect `0x1ce48 → 0x123a6`, release `0xd850`.
  The guest passed the serialized requests to [the saved central queue](#can-one-media-grant-bind-hdmi-1-and-sub-for-the-stock-receiver)
  and returned its grants to each requesting connector. Registration,
  scheduling, transport and display replies were modeled. No TV I/O.

### Does a separate scaler prevent a late HDMI start?

**It avoids contention in the model, but the start can still run.**
In twelve offline OLED55C14LB 03.53.45 cases, we supplied the
[secondary role callback](#hdmi-4-startup-replay) to HDMI 1 before
render. This is a local simulation control. Delivery by the app remains
unknown. Each order of opening and closing covered three stop points.

| Stop point for one pane | What its own worker did |
|---|---|
| Before foreground, after render | No connect was queued even when foreground arrived later. The disconnect worker had no grant, logged two JSON diagnostics and sent neither disconnect nor release. |
| After queueing, before the queued start ran | Acquired the assigned scaler and sent connect **after** stop returned. Its following worker sent disconnect and release. |
| After connect | Sent disconnect and release. |

The survivor held its original grant throughout the closing worker.
No request to displace it appeared. HDMI 1 acquired SUB indices 2, 1
and 0 and sent port 3 to SUB0. HDMI 4 acquired MAIN index 0 and sent
port 0 to MAIN. After a successful simulated connect the release listed
its own indices twice. The central row emptied and both receivers stayed
allocated. Display success was supplied, so this cannot verify removal.

The [deferred start guest](#can-a-stopped-hdmi-pane-still-compete-for-main)
used `libav-proxy` at `0x6bc8` for the supplied callback. For the
before-foreground cases the empty result reached `libav-connector`
`0x1c220–0x1c246`. We captured the two null-pointer diagnostics at
`libpbnjson_c` (`761a3ab7c091`) `0xf9f0` in place of its console
output. Do not rely on foreground timing as an app cancellation mechanism.

### Can each HDMI source supply its own video metadata?

**Yes in four OLED55C14LB 03.53.45 simulations.** The
[previous display replay](#can-one-app-open-both-display-contexts-from-idle)
supplied a sink and generic HDMI type with each video update. The
linked plug-ins actually emitted **no sink field** in `setVideoData`.
They used `hdmi1` and `hdmi4` with separate contexts. Both worked.

The guest opened the HDMI source and sink for each context and ran
the [separate role control](#does-a-separate-scaler-prevent-a-late-hdmi-start).
It passed the generated registration, connect, video data and first
disconnect bodies to the saved video output handler. Both start orders
worked whether metadata arrived before foreground or after connection.
Early data stayed cached until connect. Video information moved the
corresponding mute mask from 18 to 16. A **supplied** 960×540 rectangle
cleared the remaining bit and triggered an unmute request for that context.

After both 1080p60 panes were configured, changing only the first to
720p60 updated that client's dimensions. Both masks stayed clear.
Disconnecting that pane left the other's mask clear and grant intact.

- Kernel `10adace3603b` at `0x7961c0–0x796214` converted supplied
  timing into a receiver reply. `video-hdmi` (`f6b8e5c055b4`)
  `0x3c0e8`, `0x396e8`, `0x39778–0x39780`, `0x39880–0x3991a` and
  `0x39e2c` built the dimensions and rate and called the linked sink.
- `video-sink` (`61fcee10303e`) `0xa27c`, `libav-proxy`
  (`bcbd9740e258`) `0x60cc`, `libav-connector` (`c7cffeb1437f`)
  `0x1dbfc → 0x1d940`, `0x13fe8`, `0x1227e` and `videooutput`
  (`e3f86a398e68`) `0x6cce4`. Checks used client state and outgoing
  messages. The guest did not capture application replies to the updates.

We invoked the metadata change directly and modeled ancillary inputs,
worker scheduling, IPC and display geometry. The HDMI 1 role was supplied
locally. No real HDMI lock, role delivery, window placement or motion
follows from these runs.

### Do the HDMI window modes create a split automatically?

**No in six offline OLED55C14LB 03.53.45 cases.** We followed
both [linked HDMI clients](#can-each-hdmi-source-supply-its-own-video-metadata)
through the saved connector, allocator and output handler. We ran each
queued callback in order for both port orders. HDMI 1 still depended
on a simulated secondary role before render.

| Mode | Connector behavior before a supplied layout |
|---|---|
| NormalWindow | With surface callbacks absent, the connector supplied no rectangle. Both mute masks stayed at 16 after metadata. |
| NoWindow and InitialWindow | Both requested 1920×1080 at the origin with full screen true. Both messages said MAIN. The separate contexts still cleared the respective MAIN and SUB0 window bits. Metadata cleared the remaining mute bits. |

The full-screen requests did not supply distinct pane rectangles.
After we supplied two 960×540 regions, both client records kept their
own coordinates when the first source changed to 720p60. The extra
scheduled connect callbacks made no further scaler requests. This
checks stored regions and unmute decisions only. No app window
authority, service admission, physical placement or pixels were tested.

`libav-connector` (`c7cffeb1437f`) window branch `0x13fac–0x13fc4`,
window message `0x130ec–0x1331c`. `videooutput` (`e3f86a398e68`)
window handler `0x708e0`, client rectangle at +0x9c. The guest supplied
transport and region validation. The normal window depended on the
simulated foreground notification.

### Does an initial MAIN refusal move HDMI to SUB?

**No in six C1 guest runs.** On OLED55C14LB 03.53.45, we kept both
ordinary HDMI children at their default role. The later registration
ran first and obtained MAIN. We followed the [earlier child's first
refusal](#can-a-stopped-hdmi-pane-still-compete-for-main) through the
saved resource client and back into the connector. Unlike the
[previously displaced child](#display-and-receiver-checks), this one
had never held MAIN. There was no resource availability notification.

| After the first refusal | Result in both port orders |
|---|---|
| Holder kept MAIN | Six more requests, all for MAIN. Each requested a 200 ms timer. After seven denials there were no more queued events. |
| Denied pane stopped, disconnect worker ran, then retry ran | One more MAIN request failed. No further timer. |
| Both panes stopped and both disconnect workers ran before the retry | The stopped requester acquired the newly vacant MAIN and sent a connect for its own port. No second disconnect was queued. |

SUB stayed completely free in every case. Both receivers and client
registrations remained present. The guest retained the stopped
objects. It did **not** run full close, finalization or process exit.
Timers record requested delays, not wall-clock measurements. A pending
retry therefore matters for shutdown, but this cannot establish a
post-exit reconnect or explain a particular TV freeze.

The [normal window fixture](#can-a-stopped-hdmi-pane-still-compete-for-main)
used the central completion JSON and `libresource_mgr_client`
(`5f731199a4af`) acquire `0xa754`, callback `0x10580` and resumed
return value. A single client guest processed the supplied IDs serially.
`libav-connector` (`c7cffeb1437f`) requested 200 ms at
`0x1bb44–0x1bb48` and reentered connect through `0x1bf50`.
Disconnect with no grant produced the [same two JSON diagnostics](#does-a-separate-scaler-prevent-a-late-hdmi-start).
Registration timing, callback delivery, waits and display responses
were simulated. No hardware activity.

### Does closing a stopped HDMI sink retire its queued retry?

**Close alone did not in four offline OLED55C14LB 03.53.45 cases.**
Both port orders used the [refused MAIN request](#does-an-initial-main-refusal-move-hdmi-to-sub).
After stop and its disconnect worker the sink's close returned zero
with the same proxy attached. In the two cases where the other pane
then released MAIN, the pending timer still acquired MAIN and sent a
connect. In the controls we left the timer pending.

We entered the sink destructor explicitly. The saved code called
resource client finalize, then connector finalize. It scheduled a
quit callback on **the same event context as the retry** and requested
a join of that loop's thread. Only after the modeled join did it run
another disconnect, unregister the video context and join the other
thread. In the two late acquisition cases the first grant row emptied
with modeled service success. We checked the recorded quit target
separately. There was no running GLib loop or real join.

- `libelement-base` (`951ffed42164`) close `0x18d44 → 0x18dc0`,
  `video-sink` (`61fcee10303e`) `0x8ba8–0x8bbe` and destructor
  `0x8c88 → 0x8cb4`. We stopped at the proxy finalization return.
- `libav-proxy` (`bcbd9740e258`) `0x5bf6 → 0x5c04`,
  `libav-connector` (`c7cffeb1437f`) `0x1cbbe–0x1cbce`,
  idle source `0x17218–0x1723a` with quit callback `0x1681c`,
  join `0x1cce6`, disconnect `0x1cc02`, unregister `0x1cc40`,
  second join `0x1ccb4`. Thread presence, resource client finalization,
  IPC and scheduler were modeled. No cancellation deadline or physical
  shutdown was measured.

### When does HDMI unload drop the last sink reference?

On the OLED55C14LB 03.53.45 model, the [earlier manager replay](#does-gibb-stop-the-sink-it-loaded)
now reaches the release decision. With both receiver grants present,
`tvrm.elf` (`82b6ef471b79`, `0x4ea14 → 0x4eafe → 0x4eb24`) returned an
empty remaining list and HDMI_INPUT[0] plus VHDMIRX[0] for release.
HDMI 4 kept input 3 and receiver 1. The query left both grants intact.

The saved factory linked the HDMI source and sink through element base
`0x1bc34`. After simulated watcher loss, the pipeline (`98c22261bab5`,
`0x23a72 → 0x29688 → 0x29774`) used those lists, unlinked the elements
and closed source then sink at `0x23bde`. The source cleared modeled
receiver activation before closing its handle. Disconnect was still queued.

- With one sink reference at close, the second erase at `0x23d88` reached
  sink destruction (`61fcee10303e`, `0x8c88`) before receiver release.
- Holding the lookup result from `0x193f0` gave two references at close
  and one at the receiver release call (`0x23f5c`). Dropping the lookup
  there entered destruction. Whether a real client retains it is unknown.

Both runs supplied port mapping, delayed opening and start, passed the
two resource lists directly and stopped at destructor entry or before the
release call. They establish neither completed unload nor physical removal.

### Can a ready retry run before worker shutdown?

Yes in the saved C1 03.53.45 event loop. The connector (`c7cffeb1437f`)
attached the 200 ms retry through `0x1705c` and quit through `0x17218`
to one context before dispatch. GLib (`003f95b7f193`, `0x39fac`,
`0x3a134`, `0x38060`) gave the timer priority 0 and idle quit 200.

Starting `g_main_loop_run` at 0, 199000 or 199999 µs ran quit alone.
At 200000, 200001 or 350000 µs, retry entry (`0x1bf50`) preceded quit
(`0x1681c → 0x39b1c`). The loop stopped in all six runs. This is no
safe delay for reopening. The clock, locks, polling and thread state
were simulated and the retry stopped at entry, before requesting a grant.

### Does resource client finalization block new scaler requests?

No in three isolated C1 03.53.45 client and server replays. The proxy
calls resource client `finalize` before connector shutdown (`0x5bf6`,
`0x5c04`). The client (`5f731199a4af`, `0x7910 → 0x7950`) notified a
waiter with failure. It kept the connection ID and sent no unregister.

With MAIN free, a subsequent acquire (`0xa754 → 0x9dae`) still sent the
request and returned the grant. Finalizing with the request pending,
either before allocation or after allocation but before reply, woke
the caller with failure and an empty result. In both cases the server
held MAIN even after the completion arrived. Only processing the separate
unregister (`0x55dfc`) cleared ownership in these runs.

Transport, waits and registration environment were modeled. This checks
the resource client in isolation. It says nothing about an AV worker
reaching that call during destruction or hardware reads ending.

### Can a retry seize MAIN during sink destruction?

Yes in the C1 03.53.45 model. Four runs combined the saved shutdown
and resource client paths in both port orders. At connector thread join
(`c7cffeb1437f`, `0x1cce6`) the model suspended the caller, dispatched
one due timer then quit in the [observed loop order](#can-a-ready-retry-run-before-worker-shutdown)
and resumed the caller. The timer sent an acquire using the same client ID
after resource client finalization. The saved server processed its payload.

When the other pane held MAIN, the request failed and the other grant
survived. When MAIN had become free, the retiring pane obtained it and
sent a connect. The post-join disconnect (`0x1cc02`) then matched that
context and port, released MAIN and unregistered video. In all four
runs the retiring pane had no scaler after finalization returned.

This closes the normal delivered case. A stop, sink close or request to
quit alone cannot rule out a late connection. The guest serialized both
IDs through one client and modeled synchronization, service replies and
release transport. It cannot certify cleanup after loss or a physical
reader stop. No TV access.

### Does the stock switch offer an HDMI receiver alone?

No such configuration appeared in the eight saved C1 03.53.45 entries.
The constructor in `libextinput-service` (`7e497c76c377`, `0x40aec`)
paired video-hdmi with video-sink in both purpose 32 rows. Audio rows
64 and 256 had no video receiver. Purpose 512 had no elements at all.
HDMI pause built that key for deletion (`0x86f74 → 0x86fa6`).

The saved switch dispatch (`0x97b3c`, HDMI vtable `0xc9a48`) called
load, pre-play, play and post-play for both video keys. Supplied load
return 16 skipped the post-load hook that ran with return zero. Neither
return skipped play or called ready instead. The guest intercepted the
method entries and stopped before the status write. This covers the
switch sequence only. It cannot establish successful service playback.

### Can HDMI play start the receiver and skip the sink?

No in two C1 03.53.45 replays of the purpose 32 HDMI 1 pair. The
[unload model](#when-does-hdmi-unload-drop-the-last-sink-reference)
had started the sink explicitly. Here `WatchPipeline::_play`
(`7e497c76c377`, `0x68db8 → 0x68e68 → 0x68e80`) passed the full
factory pair to `HdmiController::play` at `0x6605c`.

The controller started video-hdmi at `0x66118`, then video-sink at
`0x66158`. The source posted `periodicTask` (`f6b8e5c055b4`,
`0x43aa0`, target `0x40574`). Before that task ran, the sink already
sent render-ready for HDMI port 3 and MAIN. Both play calls returned
zero without changing the modeled driver's operation list.

One case had only opened the receiver. The other explicitly selected it
before play (`0x34e74`). The identical render messages cannot prove
selection. Port mapping and sink setup were supplied, open was deferred
and the posted task was held. No actual signal, scaler grant or TV access.

### When does the stock manager select the physical HDMI receiver?

**During load, before play in the model.** The previous
[controller test](#can-hdmi-play-start-the-receiver-and-skip-the-sink)
supplied a partial grant and manually connected one source. Here TVRM
(`82b6ef471b79`, `0x5f0e4`) serialized both fresh grants. The client
(`db04ad77bd0b`, `0x9b68`) decoded each resources object. Both
HDMI_INPUT and VHDMIRX had `needToOpen` and `needToConnect` true. The
older three-field summary omitted these switches.

On C1 03.53.45, the controller (`7e497c76c377`, `0x652bc`,
`0x6550a–0x6554e`) called setHwPort using the [observed port mapping](#what-does-the-native-callers-fixed-port-5-select).
GIBB (`98c22261bab5`) opened both elements at `0x255c0`, then connected
both at `0x2569e`. The source ran `video-hdmi` (`f6b8e5c055b4`)
`0x34d8c → 0x34e74` before sink setup (`0x63efe` in the controller).
Play queued a timing task and both render requests still named MAIN.

| Jack | VHDMIRX | Driver selection | First timing provider | Render port |
|---|---|---|---|---|
| HDMI 1 | 0 | 4 | 3 | 3 |
| HDMI 4 | 1 | 1 | 0 | 0 |

The allocator held both grants. Separate playback and kernel guests ran
each load from factory setup. The supplied model map, windows, service
responses and timing were synthetic. The scheduler ran the posted task
(`0x40574 → 0x40596`) after render, mocked the 5 V check and stopped
after timing. This does not impose that order on real threads. No live
signal, simultaneous playback or cleanup was verified.

### Does one manager keep both HDMI receivers distinct through play?

**Yes for two shared C1 03.53.45 simulations.** Both startup orders
used the [full resource replies](#when-does-the-stock-manager-select-the-physical-hdmi-receiver)
and one GIBB manager (`98c22261bab5`, register `0x22820`, factory
pipeline set `0x2541e`). This time the controller received source
indices 8 and 11. The manager held both pipeline pointers. Each had
its own source, sink, controller, proxy and posted timing job.

Both jobs selected their own providers in one O20 driver model. The first
job was sampled again after the second input started. Its port and timing
provider stayed the same while the shared input query showed the newer
selection. Both activation bytes stayed set. Both sinks still requested
MAIN on ports 3 and 0, with different contexts and window IDs.

IDs, source keys, hardware map, scheduling and service transport were
supplied. The replay entered manager load at the factory after allocation.
It stopped each job after timing with the 5 V handler stubbed. No actual
foreground, grant of a display scaler, client loss, TV access or pixels.

### Can the two HDMI plug-ins accept independent 1080p60 signals?

**Verified in the model only.** Both OLED55C14LB 03.53.45 plug-ins
reported `GOOD` with 1920×1080 progressive, 2200×1125 totals and 60 Hz
in the [shared manager](#does-one-manager-keep-both-hdmi-receivers-distinct-through-play).
Both startup orders ran 13 observations each. The first input changed
to 50 Hz with 2640×1125 totals and stayed `GOOD`. Zero timing changed
that input to `TRANSITION`. Restoring 60 Hz returned it to `GOOD`.
The other input stayed `GOOD` on its own timing provider throughout.

**Correction to stages 172, 187 and 188.** The previous timing fixture
put 1920×1080 in the totals and the marker 600 in active width. Its
vertical frequency was zero. Replaying those bytes changed the sampled
input to `TRANSITION` too. Retain the earlier evidence for routing,
change detection and lifecycle only. Preserve its original receipts.

- The LG O20 archive (`5a298d94dfe3`, `lg_kdriver/include/hdmi_kapi.h:866–876`)
  places frequencies at bytes 4 and 6, totals at 8 and 10, active size
  at 16 and 18 and scan type at 20. The saved kernel (`10adace3603b`,
  `0x7961c0–0x796210`) translates those fields into the 40-byte reply.
- The HDMI plug-in (`f6b8e5c055b4`, `0x40590–0x4059e`) checked 5 V,
  timing and signal state. Driver `0x34044` requested `0x985908`.
  The kernel at `0x795264–0x7952ac` used that port minus one.
  Validation ran at `0x40144`, state handling at `0x402e0` and the
  saved status formatter at `0x3be2c`.

The model supplied power, mode, timing, UHD and 120 Hz capability
settings. It stopped before infoframes, notifications and display.
No physical receiver lock, visible motion or safe removal follows.

### Does unloading one HDMI receiver restart the other?

**No in four managed C1 03.53.45 simulations.** Both startup orders
and both removals used the [corrected timing model](#can-the-two-hdmi-plug-ins-accept-independent-1080p60-signals).
The saved GIBB unload (`98c22261bab5`, `0x1895c → 0x238b0`) queried
TVRM, closed the selected source and sink and passed the selected
pipeline, jack and video purpose to release (`0x23f5c → 0x28ab4`).
The manager's reconnect site at `0x2416c` never ran.

Only the retiring handle disconnected and closed. Its input and receiver
disappeared from TVRM and the central queue. The surviving client kept
its original input and receiver index. A new timing request on the same
driver handle returned `GOOD` at 60 Hz and detected a change to 50 Hz
on the correct port. No extra open or selection took place.

The guest supplied the unload call, retained the [lookup reference](#when-does-hdmi-unload-drop-the-last-sink-reference)
and passed TVRM calls directly between guests. No real service, client
death or physical signal was tested. Video disconnect was still queued,
so receiver continuity does not establish display continuity or cleanup.

### What do the automatic callbacks send when HDMI timing disappears?

**A zero-size update for that input.** In both C1 03.53.45 orders,
the [timing job](#can-the-two-hdmi-plug-ins-accept-independent-1080p60-signals)
continued through the signal and video notifications. Unlike the
[earlier metadata test](#can-each-hdmi-source-supply-its-own-video-metadata),
the guest did not call changeVideoInfo itself. The saved HDMI plug-in
(`f6b8e5c055b4`, `0x4060a → 0x3e378 → 0x3e3da/0x3e3e2`) called both
methods on the matching source. The connector (`c7cffeb1437f`,
`0x18a78–0x18ab6`) queued five video records per order.

Both initial updates described 1080p60. Only the changing source sent
the next three. At 50 Hz it was ready. With timing removed the width,
height and rate fell to zero and `isRenderingReady` became false.
At 60 Hz all four fields recovered.

Passing the queued payloads directly to saved videooutput changed the
affected size to zero and back. Both windows and sink assignments stayed
in place and neither mute mask changed. The service requested no mute
during those three updates. This covers the handler in isolation.
The guest supplied the two display connections, skipped ancillary HDMI
rules and stopped short of checking delivery by a connected AV worker.
No physical freeze, blank, recovery or release can be inferred.

### Does a timing loss make the connected worker reacquire the scaler?

**No in both simulated startup orders.** On C1 03.53.45 the saved AV
connector (`c7cffeb1437f`) dispatched the video job
(`0x18ab6 → 0x1dbfc → 0x1d940`). All five outbound `setVideoData`
bodies at `0x1227e` matched the [queued records](#what-do-the-automatic-callbacks-send-when-hdmi-timing-disappears),
including the zero-size update. Each job queued a connection check
(`0x171c2 → 0x1bf60`). Running all five added no acquisition or
connection to the two made during startup. The paired receiver grants,
three SUB units for HDMI 1 and MAIN for HDMI 4 remained assigned.

The guest supplied [HDMI 1's secondary role](#does-a-separate-scaler-prevent-a-late-hdmi-start)
before render, dispatched jobs explicitly and supplied successful
service replies. Signal loss after connection cannot serve as a release
signal here. App delivery, hardware blanking and cleanup remain unknown.

### Can one HDMI pane start while the other waits for timing?

**Yes at the level of mute requests in both C1 03.53.45 simulations.**
We started the first input with power present and zero timing. The
[connected worker](#does-a-timing-loss-make-the-connected-worker-reacquire-the-scaler)
requested its scaler and connected before the first timing sample.
The HDMI plug-in reported `TRANSITION` twice, sending one zero-size
record. The second input started with a valid 1080p60 timing.

| Saved videooutput handler input | First pane mask | Second pane mask |
|---|---:|---:|
| First connect and zero-size record | 18 | — |
| First window set | 2 | — |
| Second connect and valid video record | 2 | 16 |
| Second window set | 2 | 0 |
| First input gets 1080p60 | 0 | 0 |

Only the second pane requested unmute when its window was set. The
first requested unmute when its own ready record arrived. Neither
reconnected. Initial absence of timing kept a mute bit set that a
[later loss](#what-do-the-automatic-callbacks-send-when-hdmi-timing-disappears)
did not restore. A muted pane can still occupy a scaler.

The guest supplied HDMI 1's role and foreground before the first timing
sample, then passed worker output to the [display fixture](#can-each-hdmi-source-supply-its-own-video-metadata)
with explicit windows. No AV mute delivery or visible output was tested.

### Which timing survives when signals change before foreground?

**Only the latest per input in both startup orders.** The
[previous cache test](#can-each-hdmi-source-supply-its-own-video-metadata)
covered one early record per source. Here both saved C1 03.53.45 HDMI
plug-ins first reported 1080p60. Before foreground, the first changed to
50 Hz and the second lost timing. All four automatic metadata workers
ran. No scaler request or outbound video record had been sent.

With foreground delivered in reverse startup order, each connection
sent exactly one record. The second sent zero dimensions and readiness
false. The first sent 1080p50. The [display fixture](#can-one-hdmi-pane-start-while-the-other-waits-for-timing)
kept only the second pane muted after setting both windows. No stale
60 Hz record was sent. The guest used the [same connector sites](#does-a-timing-loss-make-the-connected-worker-reacquire-the-scaler),
supplied HDMI 1's role, normal windows and successful service replies.
This establishes no app control over foreground order or physical output.

### Does backgrounding the app release both HDMI paths?

**It released both scalers and retained both receivers in the model.**
The C1 03.53.45 media server (`1f3a45553139`, subscriptions at
`0x5bce4`, app status at `0x4de48`) produced one update per child for
each app event. We passed each status, app type and provider to the
matching [proxy callback](#can-a-stopped-hdmi-pane-still-compete-for-main)
at `0x6cd8`. Both normal windows queued disconnect (`0x170b0 → 0x1ce48`).
After the workers ran, only HDMI_INPUT and VHDMIRX remained assigned.

While backgrounded, both retained pipelines sampled changed timing.
One reported 50 Hz and the other lost timing. Neither forwarded video
data until foreground. Both then reacquired their original scaler indices
and sent their latest records, even the one with zero size. Both startup
orders gave the same result with the [secondary role](#does-a-separate-scaler-prevent-a-late-hdmi-start)
supplied just once.

Do not count background as full cleanup. The guest supplied app events,
retained pipelines, serialized work and successful display replies.
Actual app suspension, physical removal and other clients were outside
this replay.

### Does each browser HDMI player send its own close?

**Yes at the local dispatch boundary.** In the saved OLED55C14LB
03.53.45 browser (`libcbe.so` `2eb542f9011c`), destruction calls
unload at `0x328c61a`. With a nonempty ID, unload invokes
`0x328c334`, builds one `pipelineId` payload and tries UTP stop and
close at `0x328c3d4/0x328c42e` with no intervening reply check.
It clears the ID length at `0x328c576`. Destruction then enters the
client destructor at `0x328c668`.

In 32 saved-code simulations with an ID, either player tried both
commands once. An earlier explicit unload left nothing to send during
destruction. This held with either return supplied at the one-reply
wrapper (`0xb468ac`) and at unregister. The other player's local
object was unchanged. In four cases with no ID, only unregister was
attempted. In two further controls we supplied a successful reply
**after unload while the object still existed**. The handler
(`0x328d25c → 0x328d5aa → 0x328d62e`) restored the ID and loaded
flag. We stopped before notification. A separately invoked destructor
then attempted both commands.

The guest modeled the handles, ID fields, string and JSON helpers,
dispatch results and library boundaries. Actual DOM destruction,
callback scheduling, backend receipt, transport failure handling,
continuous peer playback and hardware release remain unknown.

### Does one browser app imply a shared HDMI caller?

**Separate callers are the better model for this path.** The 03.53.45
browser constructs an embedded client per external-input object at
`0x328c270–74`. It requests an empty-name registration at `0xb46ad8`,
attaches to the default event context at `0xb46c18–28` and sends via
that client's handle at `0xb46942–4a`. Sharing the event context says
nothing about sharing the caller.

- In `libluna-service2.so.3` (`e731f7ab993d`), empty names skip the
  named lookup at `0xb390` and take the new transport path via
  `0xb468 → 0xb716 → 0xb56a → 0xb59a/0xb5c4`.
  The DVB service reads the application ID and sender separately
  (`745ff06f5eef`, `0x562572/0x562584`). The latter uses the transport
  client's unique name (`0x13c30 → 0x2508c`). Use the
  [distinct caller control](#which-hdmi-pipeline-does-the-service-monitor-close)
  when reasoning about two browser players. Actual hub identities
  during the [owner-observed handoff](../device-tests/c1-journal.md#browser-hdmi-pair--40-second-retry)
  remain unknown.
- Unregister (`0xb46424` in the browser) can reach a flush and blocking
  shutdown send on the last handle (`0xc508 → 0xc5ba`,
  `0x1f094/0x1f106` in LS2). Both pass 10 to `0x186e8`.
  The send loop multiplies by 1,000 for a poll (`0x17376–9a`) and can
  poll again on incomplete progress (`0x173c4–c6`). This gives no
  whole-shutdown deadline or evidence of receipt by HDMI.

Private offline replays in `build/phase-2/c1-browser-unload-20261225-001/`
use `python -B unload.py` (`627d074dd174`, `unload.json` `491f2fc99b7a`)
and `python -B sender.py` (`388168fceacc`, `sender.json` `57eb3398b62f`).
The latter checks 40 static LS2/UTP anchors and the two late replies.

### Does losing one caller close both HDMI sessions?

**Two close requests reached two unload entries in the C1 03.53.45
guest.** The [earlier monitor test](#which-hdmi-pipeline-does-the-service-monitor-close)
used different callers. Here both unlocked HDMI sessions belonged to
one synthetic caller. Two adds (`utp-dvb` `745ff06f5eef`, `0x4fef4c`)
issued one monitor subscription. The connected event sent no close.
The disconnect callback (`0x4fedfc → 0x4ff1fc`) matched both sessions.

Each passed `0x4ff3a4 → 0x5c4b1a → 0x5d081c` with its own pipeline ID.
The second call needed no completion of the first in the model. We
copied both JSON bodies and passed them in order to the saved HDMI
parser (`4caec3536b68`, `0x5d5e8`). Both reached their respective
watcher and purpose 32 unload (`7e497c76c377`, `0x7b05c → 0x96424 →
0x36318`). Swapping the two session mappings reversed the unload order.

The guest supplied session records, open success, callback binding,
transport and watcher records. It stopped both backend calls at unload
entry. Creating both sessions, recovery while either is locked, display
teardown and the last hardware read remain unproven.

### Does a busy HDMI session delay the other close?

**The other close proceeded in both modeled port orders.** With the
[first matched session](#does-losing-one-caller-close-both-hdmi-sessions)
locked for a switch, C1 03.53.45 `utp-dvb` (`745ff06f5eef`) took
the busy branch (`0x5c4b56–0x5c4b8a`, error −108). The guest modeled
exception delivery to `0x4ff482`. The monitor registered a wait for
`closeBroadcast` on that session (`0x4ff4d6 → 0x61add2`) and sent
the other pipeline's close while the first remained locked.

The guest cleared the lock and invoked `onRetry` at `0x4ff6a4` using
the saved request key. The monitor erased the pending entry and sent
the remaining close. This checks ordering only. Signal delivery, timeout
and display cleanup were outside this test.

### Does the switch reply trigger the deferred HDMI close?

**Yes for both reply outcomes on each port in the model.** The
[busy-session test](#does-a-busy-hdmi-session-delay-the-other-close)
called retry directly. Here C1 03.53.45 `utp-dvb` (`745ff06f5eef`)
constructed the session signals at `0x619112` and bound the monitor
to the busy session at `0x4ff566`. We supplied a switch completion at
`0x5c7ed6` after the other close was sent.

Success changed the stored port and passed through an intermediate
unlock without notification (`0x5c803e`). A negative provider result
kept the old port. Both paths called unlock with notification
(`0x5c841e → 0x619b4e`). At that point **only one close had been sent**.

The guest dispatched the zero-delay timer registered at `0x4c80f2`.
Its callback (`0x4c813c → 0x61bf50 → 0x619756`) delivered the signal
and ran `onRetry` at `0x4ff6a4`. The outstanding entry cleared.
Both close payloads reached their respective HDMI watcher and unload
entry in all four cases.

This covers a received response. We modeled exception delivery, the
GLib queue, transport and synthetic session records. A missing reply,
completed display shutdown and physical read retirement remain open.

### What bounds the wait for a missing HDMI switch reply?

**No explicit timeout on the tested outgoing call.** The C1 03.53.45
DVB provider configuration (`provider-extinputs.json`, `59ebef35ed88`,
lines 4–7) supplies no timeout for HDMI. The saved `utp-dvb`
(`745ff06f5eef`) initialized the field to zero (`0x5d59c6–0x5d59c8`)
and left it unchanged at `0x5cfeb8–0x5cfee0`.

The guest passed that HDMI row through `TVPlayer::call` (`0x5d0b14`,
`0x5d0b38`) and `LSCaller::CallOneReply` (`0x4b90fe–0x4b910e`).
It sent the modeled non-subscribing switch without calling
`LSCallSetTimeout`. A separate in-memory value of 1234 reached that
setter. This checks only this call site. The replay used simulated
transport and establishes no system-wide deadline or missing-reply
recovery. [Reply-driven cleanup](#does-the-switch-reply-trigger-the-deferred-hdmi-close)
cannot provide a bounded shutdown guarantee by itself.

### Can one caller open two separate HDMI sessions?

**Yes at the C1 DVB manager with an empty boot key.** The
[monitor replay](#does-losing-one-caller-close-both-hdmi-sessions)
assumed two sessions. Here one synthetic caller and app supplied
two different window IDs to `TVExternalManager::open` (`utp-dvb`,
`745ff06f5eef`, 03.53.45, `0x5c3e98`). Its key generator
(`0x5c4034 → 0x61a5ba`) advanced the counter to 1 then 2
(`0x61dbb0–0x61dbb6`). The guest supplied formatting and a fixed
suffix. Both calls added and locked their own session (`0x5c40ba →
0x61a63c → 0x619112`, lock at `0x5c40e6`).

Both records coexisted before either reply. The outgoing HDMI opens
(`0x5c435a → 0x5d2c38 → 0x5d081c`) carried the same app ID, separate
window IDs and `NormalWindow`. Neither specified a sink. Supplying
two distinct backend replies in reverse order at `0x5c72b4 / 0x5c7800`
unlocked each corresponding record. Lookup at `0x61a902 / 0x619378`
returned the intended backend ID for each.

This models transport and lifecycle callbacks. Boot session adoption,
backend creation, permission to open, port selection and picture
placement remain separate questions.

### Do both ordinary requests reach HDMI service creation with separate keys?

**Yes in the C1 backend replay.** One saved `extinput-integration`
instance (`4caec3536b68`, 03.53.45) parsed both [generated open bodies](#can-one-caller-open-two-separate-hdmi-sessions)
at `0x5d5e8` and entered `HdmiService::open` at `0x51008`.
Both used the ordinary key-generation branch at `0x51842`. The
second open found the first candidate in the existing list
(`0x518dc–0x518f2`) and selected another. At `0x51486` the requests
had distinct 16-character keys, mode 0 and service type 1.

The guest supplied time and deterministic draws to exercise that
comparison. It stopped before executing `createService`. This checks
the two requests together. It does not guarantee unique keys under
all conditions or establish separate watchers and output paths.

### Does each backend key get its own HDMI watcher?

**Two keys produced two distinct watchers and pipelines.** The
C1 03.53.45 service manager (`libextinput-service`, `7e497c76c377`)
accepted the [observed creation arguments](#do-both-ordinary-requests-reach-hdmi-service-creation-with-separate-keys)
with two synthetic keys at `0x7b790`. Both took the creation branch
(`0x7b91e → 0x7ae74`), constructed HDMI watchers at `0x85b6c` and
entered `WatchPipeline` at `0x67ebc`.

A second create for each key returned the original watcher and shared
ownership record. The map held two entries throughout those repeats.
Lookup at `0x7b05c` recovered the matching watcher and nested pipeline
for each. An unknown key produced neither. This guest supplied the
keys, worker and startup environment. It did not issue open or switch
calls or allocate hardware.

### Do both generated opens preserve the window and pipeline mapping?

**Yes through both open replies in the C1 03.53.45 replay.** One HDMI
service instance processed both [pending opens](#can-one-caller-open-two-separate-hdmi-sessions).
This time the handler executed [service creation](#does-each-backend-key-get-its-own-hdmi-watcher)
and returned two successful replies. The firmware set app ID, window ID
and window type on each watcher (`4caec3536b68`, `0x51632 / 0x5163c /
0x51646`). After the second open the saved getters (`7e497c76c377`,
`0x8e4c4 / 0x8dfb4 / 0x8e0f8`) returned the shared app, the correct
individual window and `NormalWindow` for both.

The guest compared both request bodies and forwarded the HDMI handler's
actual `returnValue` and `pipelineId` to the DVB callbacks in reverse
order. Both logical records retained their matching backend ID. Each
ID also matched its watcher's nested pipeline. This removes the earlier
assumption of supplied successful backend replies.

The two guests modeled IPC, worker launch, timers, ID generation inputs
and an empty boot key. No physical input was selected. Distinct sessions
still need separate display roles and verified cleanup.

### Do the two switch requests reach their own HDMI watchers?

**Yes up to logical port selection in both assignments.** Using the
[actual open replies](#do-both-generated-opens-preserve-the-window-and-pipeline-mapping)
in the C1 03.53.45 guests, both logical records called
`TVExternalManager::switchExternalInput` (`745ff06f5eef`, `0x5c637c`).
Each outbound body contained the corresponding backend ID and
`portId`. Both logical sessions were still locked pending completion.

One HDMI backend instance parsed both messages (`4caec3536b68`,
`0x4e240`), looked up each service (`0x4e484`) and passed the
requested port to its own watcher (`0x4e52a`). After both calls,
`Watcher::getPort` (`7e497c76c377`, `0x8d71c`) returned 1 and 4
for windows A and B. Reversing the requested ports returned 4 and 1
with the same window order.

The guest skipped callback registration and stopped at `0x4e52c`
after `setPort` (`0x98d04`). The settings adapter, EDID decision
and watcher switch at `0x4e626` had yet to run. This verifies logical
routing only. Neither receiver activity nor a picture follows from it.

### What does each HDMI watcher send to its pipeline?

**Verified offline on C1 03.53.45.** In both assignments of HDMI 1 and
HDMI 4, each switch reached its own `WatcherHDMI::_load` and pipeline.
The load carried the expected port, distinct pipeline and `windowID`,
shared `appID`, `NormalWindow` and the same two elements, `video-hdmi`
and `video-sink`. Neither request named MAIN or SUB0.

The [private replay](../build.md) followed the switch call at
`extinput-integration+0x4e626` through the saved watcher at
`libextinput+0x97678/0x97ab0/0x8706c`. It copied each request at
`+0x87344` before the next switch reused its storage. The replay skipped
callback registration, settings and EDID, supplied initialization guards
and stopped before pipeline load. Receiver grants and live pictures remain unknown.

### Do the watcher window identifiers survive into the video connector?

**Verified offline on C1 03.53.45.** Both assignments reached the
video proxy builder at `+0x57c4` with the shared app, the correct individual
window, the matching pipeline and `HDMI`. The watcher’s `appID` and
`windowID` worked in place of the earlier fixture’s `appId` and `windowId`.
The scaler requests, connection messages, callbacks and video updates
matched the stage 192 replay in both orders.

The [private replay](../build.md) used the generated JSON with only
`pipelineId` relabeled to match each simulated grant. It retained the
earlier load envelope, manager entry and factory setup. HDMI 1 still
required the simulated secondary role before render. This verifies
identifier delivery only. The app cannot yet rely on that role or on
simultaneous hardware operation.

### Does the real manager entry keep both generated HDMI requests separate?

**Verified offline on C1 03.53.45 in two linked simulations.** Both
watchers submitted the shared app and their own pipeline IDs to TVRM.
HDMI 1 requested input `0x006`, HDMI 4 requested `0x306` and both used
watch purpose 32. Reversing the assignments reversed the input codes.

The [replay](../build.md) followed GIBB (`98c22261bab5`) through
`0x16510 → 0x24b68`. The first guest stopped each call at the TVRM
request (`0x295c2`). In the second guest we reconstructed the load fields
including `initialize`, an empty ID slot, `default` country group and
`hdmi` plug-in. The manager parsed both entries from each watcher’s
JSON, used the supplied full resource replies and returned through
normal manager code. Both sources and sinks opened, retaining the stage
206 windows, scaler requests and timing updates in both orders.

This removes the shortcut into the factory at `0x253e2`. The two guests
still use different ID labels. Plug-in loading, successful TVRM calls,
scheduling and HDMI 1's secondary role were supplied. No real service
arbitration, teardown, dual lock or TV picture was tested.

### Which window does the receiver resource manager see?

**Verified offline on C1 03.53.45.** Both video connectors received
the expected individual window, but the TVRM client sent `reserved` for
both auxiliary window IDs. Each `updatePipelineInfo` carried the same
app and a separate pipeline ID. The top-level input selected HDMI 1 or 4
and the watch purpose was 32. The nested auxiliary input and purpose
were zero. Each `requestResource` and `notifyForeground` carried just
the matching pipeline, input and purpose.

The [replay](../build.md) used the manager load in both orders and the
C1 TVRM client (`db04ad77bd0b`, `0x6ea0/0x5d8c/0x6a40`), capturing all
six calls per order before transport at `0x4fd8`. Client initialization,
successful replies, grants and HDMI 1's secondary display role were
supplied. The repeated value alone says nothing about receiver eviction.

### Does sharing the reserved window replace the first receiver?

**No in four C1 03.53.45 simulations.** Both port orders with the
media server app observer flag set and cleared kept two TVRM records,
two HDMI inputs and two VHDMIRX units. After the second foreground
notification we repeated the first one. TVRM changed its latest watch
selection each time. The two allocations stayed unchanged.

TVRM (`82b6ef471b79`) looks up the auxiliary record by pipeline ID at
`0x47646–0x47656 → 0x474a4`. We checked all eight record slots with
`0x47f80` and both allocation tables after each foreground call at
`0x4f0e4`. The [private replay](../build.md) mapped the generated
messages into native update and request arguments, including the same
app, `reserved` window and initially empty nested input and purpose.
The sender, service registration and observer flag were simulated.
This checks receiver allocation only. No scaler, motion or TV test.

### Does the latest watch selection displace a receiver?

**No on the two ordinary loads in the C1 03.53.45 model.** After
the two foreground notifications and a repeat of the first, a TVRM
background notification cleared the latest watch entry. Foregrounding
the other pipeline selected it again. The two receiver allocations
stayed unchanged throughout, in either startup order.

The saved TVRM (`82b6ef471b79`) writes the entry at `0x47a58` from
`0x4f128` and `0x4f2ee`. Its direct reader at `0x44784` lies inside
`_PM_DeterminePmUnitToRelease`. The [private replay](../build.md)
observed no entry to that routine and no getter calls beyond the five
explicit checks in each case. This does not cover a subsequent policy
conflict, a video scaler request or hardware behavior.

### Which owner loss releases both HDMI receivers?

**Verified offline on C1 03.53.45.** With the same app and
`reserved` window, losing a shared auxiliary client released both
receiver grants. Giving HDMI 4 a different request caller alone had
the same outcome. Giving it a distinct auxiliary client instead kept
its input and VHDMIRX grant when HDMI 1's owner disappeared. Both
orders agreed. An unrelated disconnect changed nothing. The latest
watch label survived even when both allocation tables emptied.

In TVRM (`82b6ef471b79`), the incoming handler obtains its caller
at `0x261d4` and passes it into the controller at `0x26304–0x26308`.
The helper checks the message application ID first and then the sender
service name when absent (`0x24780–0x247ca`). The task stores that
string at offset `0x44` (`0x6b0c6/0x6b0ee/0x726ca/0x72224–0x72238`).
The update handler copies it into auxiliary offset `0x104` before
`API_RM_UpdatePipelineInfo` (`0x64a74/0x64a88–0x64a9e`).

The [six-case replay](../build.md) varied those native fields and
invoked `API_RM_NotifyClientDisconnection` at `0x4f714`. It forwarded
release lists to the simulated central allocator and supplied successful
unregistration and destruction. The actual sender of each TVRM update
remains unknown. Losing the foreground app does not by itself establish
loss of that sender. Nothing here proves scaler release or read completion.

### Do both HDMI pipelines use the same TVRM sender?

**Yes at the outbound call in the C1 03.53.45 simulation.** In
each startup order the saved GIBB connector built a process-specific
`gibbs_<pid>` client name (`98c22261bab5`, `0x28d7a–0x28e82`).
The TVRM client (`db04ad77bd0b`) supplied that suffix to the service
registration at `0x3b3a`. All six updates, resource requests and
foreground notifications passed the same registered handle to
`LSCallOneReply` at `0x5040`. Their serialized payloads matched the
[earlier messages](#which-window-does-the-receiver-resource-manager-see)
with two distinct pipeline IDs.

The [private replay](../build.md) used different synthetic process
numbers across orders. It modeled decimal formatting, registration and
replies. This establishes shared outbound transport within the modeled
backend. The identity delivered by Luna and its actual disconnect
notification remain unobserved. App exit alone cannot establish
[receiver owner loss](#which-owner-loss-releases-both-hdmi-receivers)
or physical display cleanup.

### Does a failed second receiver load interrupt the first signal?

**No in either simulated order on C1 03.53.45.** With only the first
receiver granted, the second request received a synthetic error
(`tvcoResult=-1`, empty resource list). GIBB (`98c22261bab5`,
`0x2523e–0x25246`) returned an error from load. Only the first pipeline
reached the element factory. The second sent no foreground notification
and created no video connector. Two pipeline records remained registered
at that point, so the error alone does not establish removal.

The [replay](../build.md) checked both resource tables for the first
input and scaler and changed its simulated 1080p signal from 60 to 50 Hz.
The existing job reported `GOOD` again and sent the new frame rate in
the original display context. No new scaler request was made. HDMI 1's
secondary role and working service replies were supplied. This covers
a received error only. There was no physical signal, missing reply,
retry, watcher destruction or live TV test.

### Can the failed pipeline accept a second receiver request?

**Yes at GIBB load in both simulated orders on C1 03.53.45.**
The second load received the [earlier synthetic refusal](#does-a-failed-second-receiver-load-interrupt-the-first-signal).
The first input reported a new 50 Hz signal. An explicit second call
to `PipelineBase::load` (`98c22261bab5`, `0x16510`) with a fresh request
on the same failed pipeline and controller reached the manager again.
This time TVRM supplied a late grant. The manager still held two records
and created the second source and sink only once.

The [private replay](../build.md) checked all eight TVRM calls against
the successful pair with the second input's update and request repeated.
The first kept its original grants, returned to 60 Hz and the second
changed independently from 60 to 50 Hz in its own display context.
The replay supplied the retry, HDMI 1's secondary role, signal values
and worker dispatch. Whether the watcher sends that retry is a separate
question. No physical frames or device behavior were tested.

### Does a new switch retry the same watcher after a load error?

**Yes for an explicit new request, offline on C1 03.53.45.** A
supplied −1 at the second load call (`libextinput-service+0x87344`)
produced a negative switch reply at `extinput-integration+0x4e240`.
After delivering that result in a simulated completion envelope, only
the second UTP session unlocked (`utp-dvb` `0x5c7ed6 → 0x5c83d4 →
0x5c841e`). A new switch at `0x5c637c` used a fresh request key and
the original pipeline and port. The same watcher reached load with
identical header and JSON in both port orders.

The [replay](../build.md) held the first switch at load, suppressed
notification side effects and stopped at the second load attempt.
The [manager retry](#can-the-failed-pipeline-accept-a-second-receiver-request)
tested recovery separately. Neither test establishes automatic retry,
physical playback or safe teardown.

### Can the still capture command return a secondary frame?

**Unsupported by the sampled image A dispatcher.** In C1 03.53.45
kernel `10adace3603b`, `DE_IO_SetCaptureControl` (`0x6489d0`) emits
command `0x54` with a 48-byte payload. Only the debug control at
`0x63a394` directly called it in the scanned code below `0xd90000`.
Indirect callers remain unknown.

In image A (`87f5f0cf1733`), the listener at `0x116c4c/0x116c57`
validates the header then dispatches the message. The [offline replay](../build.md)
tested those steps separately. The synthetic header passed validation.
With the first word set to 0 or 1, the dispatcher took the invalid IPC
branch at `0xb9c7d → 0xba062` and returned zero with no modeled sends,
calls or I/O writes. This supplies no secondary frame handoff. No
hardware command or capture was attempted.

### Can HDMI 1 keep sampling timing if its video sink is missing?

**Yes in a fault simulation only.** On C1 03.53.45, both watcher
requests still named `video-hdmi` and `video-sink`. The offline guest
returned a registry miss only for HDMI 1's local sink. In both startup
orders, GIBB (`98c22261bab5`, factory `0x1eb34`, result `0x25438`)
returned one element for HDMI 1 and two for HDMI 4. Both load and play
returned zero. Each receiver reported its own 60 → 50 Hz change.
Only HDMI 4 delivered display metadata and requested MAIN. No secondary
role was injected.

The [replay](../build.md) observed the local plug-in lookups at
`libelement-base+0x2a98a` (`951ffed42164`) and ran
`WatchPipeline::_play` (`7e497c76c377`, `0x68db8`). No app-owned sink
was substituted. The [stock configuration](#does-the-stock-switch-offer-an-hdmi-receiver-alone)
always requested both elements. A simulated registry failure is no
app option or reason to change an installed plug-in. It shows receiver
timing can continue independently of the sink in this model. It
provides no pixels, handoff or evidence of hardware cleanup.

### Can the HDMI ready transition stop the display element alone?

**No for the loaded pair on C1 03.53.45.** In both startup
orders, the GIBB play entry (`98c22261bab5`, `0x17288`) ran before
the HDMI 1 ready request (`0x17ee4`). The latter called
`WatchPipeline::_ready` and `ElementController::ready`
(`7e497c76c377`, `0x6903c → 0x604e8`). The stop loop at `0x60532`
visited the HDMI 1 source and then its sink. Both states changed from
`0x31` to `0x41`. The timing loop's run flag cleared on HDMI 1
(`video-hdmi`, `f6b8e5c055b4`, `0x34f38 → 0x3b838`) and stayed set
on HDMI 4. A cleared run flag does not confirm worker exit.

Both scaler grants remained until the [offline replay](../build.md)
dispatched the queued HDMI 1 disconnect. Only the SUB allocation
cleared. HDMI 4 retained MAIN and sent fresh 50 Hz metadata.
The test supplied a purpose 32 ready command, HDMI 1's secondary
role, foreground, replies and scheduling. It stopped before any
further watcher cleanup or hardware verification.

### Does watcher pause preserve HDMI 1 timing?

**Verified offline, no.** On C1 03.53.45 the watcher supplied `play`
with country group `default` and `pause` with an empty group. Both
carried purpose 32, the original port and only `pipelineId` in the
payload. Replaying those fields gave the [same result as ready](#can-the-hdmi-ready-transition-stop-the-display-element-alone)
in both startup orders. HDMI 1 stopped polling and its sink stopped.
HDMI 4 still reported a fresh 50 Hz change. Neither receiver grant
was returned by that transition.

The first guest followed `libextinput-service` (`7e497c76c377`) through
the successful load branch at `+0x87348` with supplied success state,
skipped settings, mute and screensaver work and captured the requests at
`+0x87924` and `+0x97182`. Pause was invoked explicitly. The second guest
reconstructed those fields under local pipeline IDs with a supplied
secondary role and modeled service replies. No end-to-end IPC, hardware
stop or physical cleanup was tested.

### Can a window size event release the HDMI 1 scaler?

**No in the two loaded C1 03.53.45 normal windows.** Both
`libav-connector` instances (`c7cffeb1437f`, `+0x142d2`) registered
`dstRectChangedCallback` at `+0x143dc`. In both startup orders the
[offline guest](../build.md) delivered 960×540, 0×0 and 960×540 to
HDMI 1. Its cached width and height followed every change at `+0x14402`.
The next callback slot at object offset `+0x8c` was empty at `+0x14412`.
The implementor's subscriber slot at `+0xb8` was also empty.
HDMI 4's state stayed unchanged. No worker was queued and neither
allocation changed.

The test supplied the HDMI 1 secondary role, foreground and registration
success. It exercised the library callback directly. Whether the real
compositor ever reports zero dimensions is unknown.

### Does the receiver losing MAIN still report fresh timing?

**Yes in both simulated takeovers on C1 03.53.45.** With both stock
sinks present and neither role changed, the second connector requested
MAIN. The resource manager asked the first child to release it.
The first disconnected and returned MAIN, then the second connected.
Both retained their receiver allocations. Each loaded HDMI element
reported its own new 1080p50 timing and `GOOD` after the transfer.
Only the new MAIN owner forwarded the change to video output.
Neither timing change triggered a scaler request.

The [replay](../build.md) used the [queue policy path](#queue-and-callback-order)
with the two loaded GIBB pipelines. At `libav-connector+0xd8f0`
(`c7cffeb1437f`) it suspended the second request and passed the generated
release list to the first live guest proxy (`bcbd9740e258`, `+0x72c0`).
It dispatched `+0x18cf0` and `+0x1ce48` on the connector, checked
disconnect at `+0x123a6` and release at `+0xd850`, then resumed the
second with the manager's completion. After changing each supplied
timing separately, it checked the original receiver tasks
(`f6b8e5c055b4`, `+0x40574`), the linked metadata and outgoing
`setVideoData` at connector `+0x1227e`.

Activity times, registration, foreground, scheduling, IPC and successful
display replies were modeled. This covers the immediate policy transfer
without a later reactivation or backend unload. It gives one display
connection and two timing reports. Physical frames remain unknown.

### Can the displaced pane use a late secondary role?

**Yes in the C1 03.53.45 model with explicit local delivery.** After
the [MAIN takeover](#does-the-receiver-losing-main-still-report-fresh-timing)
both receivers had reported a new 50 Hz signal. The displaced proxy
then received `setSink` with `sub_video` at `libav-proxy+0x6bc8`
(`bcbd9740e258`). It queued one connector worker
(`c7cffeb1437f`, `+0x1bf60`), acquired SUB units 2, 1 and 0, and sent
a SUB0 connect for the original context and port. Its cached 50 Hz
metadata went out before another receiver poll. The second pane kept
MAIN. Both subsequently sent separate 60 Hz updates with no more
acquisitions. Reversing the ports gave the same sequence.

The [guest](../build.md) called the proxy directly after the release.
No [app-permitted sender](#move-hdmi-1-to-sub0-before-opening-hdmi-4)
was established. This path first used MAIN and cannot satisfy the
single-input test with MAIN idle. It modeled successful service replies,
without physical output or cleanup.

### Does video output reuse the old window on SUB0?

**Yes in all four offline cases on C1 03.53.45.** One registration
per context sufficed. After the first context disconnected and the
second took MAIN, the [returning context](#can-the-displaced-pane-use-a-late-secondary-role)
connected on SUB0 with mute mask 2. Its cached 50 Hz metadata cleared
the mask and requested unmute **before** another window command.
The new MAIN owner stayed unmuted through both later 60 Hz updates.

The old 960×540 rectangle survived. With the first pane centered at
x = 480 and the second starting at x = 960, their stored positions
overlapped by 480 pixels at unmute. Starting the first at x = 0 kept
the two positions separate in both jack orders. For any future managed
transfer, assign the final positions before the handoff. No actual
overlap or visible pictures were measured.

The [replay](../build.md) used the saved video output handler
(`e3f86a398e68`, disconnect `+0x6ec1c`, video data `+0x6cce4`),
read each client's rectangle at `+0x9c` and checked outgoing
`setAvMute` requests. Its adjacent `capture.py` (`adf7a50e54ff`)
checks the full connector payloads (`0a3869d8c88e`) against the paired
guest. Registration and window commands were supplied. This was
one-way replay with modeled hardware and the same local role assumption.

### Which scaler does unload release after the transfer?

**Only the departing pane's scaler in all four C1 03.53.45 simulations.**
After the [late role change](#can-the-displaced-pane-use-a-late-secondary-role)
we unloaded either pane in each startup order. With HDMI 1 returning
on SUB0, unloading it closed its receiver first. At unload return all
three SUB units were **still held**. Dispatching the queued disconnect
then released SUB indices 2, 1 and 0, with each index listed twice.
HDMI 4 kept MAIN and reported a new 1080p50 signal through the same
display context. Unloading MAIN instead released only MAIN. With the
jacks reversed, the release followed the final role in both cases.

The [guest](../build.md) used the [GIBB unload path](#does-unloading-one-hdmi-receiver-restart-the-other)
and delivered `libav-connector` (`c7cffeb1437f`) worker `+0x1ce48`,
disconnect `+0x123a6` and release `+0xd850` to modeled services.
It retained a lookup reference and supplied successful replies, the
HDMI worker wait and the local role. This verifies logical release
order only. Physical removal, final destruction and client loss remain open.

### Can a connected HDMI child move off MAIN before its peer starts?

**Yes with a supplied local role on C1 03.53.45.** The first HDMI
child had already acquired MAIN, connected and sent 1080p60 metadata.
We delivered `sub_video` directly to its proxy. Before the new worker
ran, the connector disconnected the old context from MAIN and the
server returned an empty allocation for that child. The queued worker
acquired all three SUB units and connected the same context to SUB0.
It resent the original timing. The second pipeline started on MAIN
without asking the first to release anything. Both then reported
independent 50 Hz changes. Reversing the ports gave the same result.

The [replay](../build.md) used the [running move path](#move-hdmi-1-to-sub0-before-opening-hdmi-4)
through `libav-proxy` (`bcbd9740e258`, `+0x6bc8`), connector
(`c7cffeb1437f`, release `+0xd850`, worker `+0x1bf60`) and
`media-server` (`1f3a45553139`, `+0x584a8`). Both receiver grants were
staged in advance. The second GIBB pipeline had yet to load at the
move. Modeled replies and direct local delivery do not establish an
app-permitted sender or physical cleanup. This sequence also uses MAIN
first and cannot qualify as a solo SUB0 start.

### Does receiver close require a completed timing worker?

**No in the C1 03.53.45 model.** During [unload after the transfer](#which-scaler-does-unload-release-after-the-transfer)
we suspended receiver close at the worker wait in `video-hdmi`
(`f6b8e5c055b4`, `+0x3b9ce`). A SUB0 disconnect was already queued.
Both startup orders gave the same two outcomes.

- With polling disabled, the worker took the exit branch from
  `+0x40574` through reset at `+0x3ea10`, attempted a sink reset
  at `+0x3a8b4` and set completion at `+0x3b988`. No additional display
  work or metadata appeared before unload returned.
- With completion still clear the wait at `+0x3b84c` built a
  three-second deadline and called timed wait at `+0x3b8dc`.
  Supplying expiry and a clock at that deadline reached receiver
  disconnect and close (`+0x3b9d8`, `+0x3b9e2`) with completion still clear.

Both cases returned success and released SUB only after dispatching the
display worker. The peer kept MAIN and reported a new 50 Hz change.
The [four runs](../build.md) used the same held lookup, supplied role
and simulated replies. No late worker was run after timed-out close.
The deadline is a receiver wait, with no evidence of a GSC1 drain.

### Can the displaced pane stay selected after a completed pause?

**Yes at the modeled receiver, with neither role changed.** In both
C1 03.53.45 orders we applied the [pause fields](#does-watcher-pause-preserve-hdmi-1-timing)
to the child that had [lost MAIN](#does-the-receiver-losing-main-still-report-fresh-timing).
This time the HDMI worker exited while still linked. It reset only
its own context to 0×0 at 0 Hz before marking completion
(`video-hdmi`, `f6b8e5c055b4`, `+0x3a8b4`, `+0x3b988`).
Disconnect and the reset worker ran. Two JSON diagnostics appeared
on the empty disconnect. No new scaler request or outgoing metadata
followed, even after another foreground notification.

The [guest](../build.md) checked both receiver activation bytes at
`+0xea9`. Both stayed set. An explicit timing query on the paused
handle reached the correct simulated port and returned the changed
60 Hz value. The peer on MAIN sent its own 60 Hz update. The receiver
provider at kernel `10adace3603b` `+0x6f7478` was supplied. This checks
selection and request routing. It establishes no autonomous sampling
after pause, physical lock, app access to pause or frame handoff.

### Does the UTP provider translate stop into pause?

**No on the saved C1 03.53.45 DVB route.** Using two opened sessions
and supplied successful switch completions, the [manager and provider
guests](../build.md) followed each logical session to its own backend
pipeline. The app's `stop` request went to `extinputs.hdmi/stop`.
A separate offline `pause` control went to `extinputs.hdmi/pause`.
Neither dispatch set a call timeout. Swapping the ports gave the same
split. This takes the [earlier mismatch](../device-tests/archive/c1-hdmi-preparation-2026-11-14.md)
through provider dispatch.

- `utp-dvb` (`745ff06f5eef`) entered stop at `+0x5c5b80` and pause at
  `+0x5c5384`. We replayed both generated calls through the [configured
  provider](#what-bounds-the-wait-for-a-missing-hdmi-switch-reply)
  at `+0x5d081c` and recorded the URI and body at `+0x485184`.
- The [native request](../../native/phase2-hdmi-picture/session.cpp#L49-L72)
  uses stop, then close. The [four-method grant](../../native/phase2-hdmi-window/policy/hdmiwindow-utp.api.json)
  omits pause. The saved HDMI constructor annotations (`4caec3536b68`,
  `+0x5b742`, `+0x5b7a6`) include pause and close but no stop.

Transport was simulated. No actual stop failure or unregistered method
on the running TV is inferred. The [paused receiver](#can-the-displaced-pane-stay-selected-after-a-completed-pause)
is not an established app-controlled state.

### Can close reach the HDMI watcher after a negative stop reply?

**Yes for an explicit close after a delivered result.** On C1 03.53.45
the [paired guest](../build.md) used the request keys created by the two
stop calls in `utp-dvb` (`745ff06f5eef`, `+0x5c60c4`). We delivered a
negative stop result for the first session and a positive one for the
second. Each completion entered `onBroadcastDone` at `+0x5c83d4`
and unlocked only its own session. The [native sequence](../../native/phase2-hdmi-picture/session.cpp#L173-L184)
then explicitly requests close. In both assignments `+0x5c4b1a`
emitted close for the same backend ID used by that session's switch.

Replaying each message through the original HDMI service
(`4caec3536b68`, `+0x5a288`) reached the matching watcher
(`7e497c76c377`, `+0x96424`) and pipeline unload at `+0x36318`.
Both carried `release`, the original input, purpose 32 and only
`pipelineId` in the payload. We supplied successful load state and
completion envelopes, skipped settings and stopped at unload.
These results cover neither missing replies nor actual teardown.

### Can a pending stop prevent close from reaching HDMI?

**Yes at the C1 03.53.45 manager.** In both port assignments we
withheld the first stop completion. Closing that session reached
the busy exception (−108) before any backend close was sent.
The peer, with no pending request, could close directly. After a
delayed negative completion, a fresh explicit close on the original
session also went through. Each provider message reached only the
matching [watcher unload entry](#can-close-reach-the-hdmi-watcher-after-a-negative-stop-reply).

The [guest](../build.md) used the manager's actual stop lock
(`utp-dvb` `745ff06f5eef`, `+0x5c60d8`) and close check at
`+0x5c4b56 → +0x5c4b74`. It stopped at exception construction.
The [service's separate wait path](#does-the-service-retry-close-after-the-stop-reply)
at `+0x5631c8` was outside that guest.
The [caller's local deadline](../../native/phase2-hdmi-picture/session.h#L65-L66)
does not establish that the provider unlocked. Automatic recovery,
bounded cleanup and physical release remain unknown. Direct close
is a simulation control, with no change to the installed sequence.

### Does the service retry close after the stop reply?

**Yes in all four C1 03.53.45 simulations.** The browser's
[back-to-back calls](#does-each-browser-hdmi-player-send-its-own-close)
make the busy case relevant. We supplied two distinct callers for one
app and switched the two sessions to HDMI 1 and 4 in either order.
The first session's stop held its lock. Its close reached −108.
With no stop completion yet, the guest had sent no backend close.

In `utp-dvb` (`745ff06f5eef`), we modeled exception delivery into the
busy handler. It registered `extinputs.close` at `0x5631c8`, retained
the message, bound the condition and saved the original callback as
its action (`0x5631fc/0x563218/0x563258`). Both positive and negative
stop completions through `0x5c83d4` unlocked the session. Dispatching
the queued notification invoked `LSDelayedMessage::onCondition`
(`0x4b9c78`), then the original `cb_close` (`0x562e54`) with the same
arguments. That retry sent one close for the correct pipeline and
requested monitor removal at `0x56308e`. Only its matching watcher
reached unload (`7e497c76c377`, `0x96424 → 0x36318`).

The guest modeled message parsing and references, transport, timer
scheduling, earlier load success, the stop result and monitor removal.
It exercised the saved wait, signal, callback and backend selection.
No independent retry timer, missing-reply recovery, completed unload
or hardware release was established. Replay with `python -B wait.py`
under `build/phase-2/c1-browser-unload-20261225-001/`
(`bd633af22a2c`, `wait.json` `0d06c3e3a792`).

### Can browser close and caller loss both retry?

**Yes, conditional on both arriving during the same pending stop.**
The [explicit close replay](#does-the-service-retry-close-after-the-stop-reply)
and [disconnect monitor](#does-a-busy-hdmi-session-delay-the-other-close)
were combined in one C1 03.53.45 DVB guest. Two distinct simulated
callers used one app. We registered a monitor for the closing caller.
The disconnect matched only that session.

Both orders of delivery, both jack assignments and both stop reply
outcomes gave the same result. The −108 paths in `utp-dvb`
(`745ff06f5eef`) registered two waits, `extinputs.close` and
`closeBroadcast`, at `0x5631c8` and `0x4ff4d6`. Before the reply,
neither sent a close. One unlock notification ran both callbacks
(`0x562e54` and `0x4ff6a4`). Each sent a close for the same
backend ID. Even when the explicit retry called monitor removal
first (`0x56308e`), the pending monitor retry still ran.

The guest simulated transport, caller loss, parsing of the explicit
request, exceptions, timers and stop replies. We supplied no backend
close result between sends. This ordering is possible in the model.
The TV's actual message order and frequency are unknown.

### Does a duplicate close retry failed pipeline unload?

**No in four sequential backend replays.** Using the matching
[two close requests](#can-browser-close-and-caller-loss-both-retry)
for each port, we supplied either 0 or 1 at `PipelineBase::unload`
(`libextinput-service` `7e497c76c377`, `0x966d6`). In the saved
HDMI handler (`4caec3536b68`), the first call reached watcher
release at `0x59f3e` and removed the record at `0x59f4a` with
either result. The first reply indicated success for 0 and failure
for 1. Both second requests missed the record at `0x59bf0–fa`
and returned false. The peer's original watcher remained discoverable.

The two calls used the same service lock at `0x5a3e4/0x5a47e`.
Threading, mutex operations, load, unload result and transport were
modeled. We did not open a replacement or observe physical release.
A missing record cannot establish cleanup, and a duplicate close
cannot be relied on to finish a failed unload.

Under `build/phase-2/c1-browser-unload-20261225-001/`, use
`python -B overlap.py` (`de94f35546ef`, `overlap.json` `57643d4ad216`)
and `python -B duplicate.py` (`7ec266afd190`, `duplicate.json` `9383107eb5d6`).

### Does the lock notification expire a missing stop?

**No in four paired C1 03.53.45 simulations.** Stages 304 and 305
isolated reply-driven unlock by stubbing lock scheduling and `changeStatus`.
Stage 307 restored both in saved `utp-dvb` (`745ff06f5eef`). Manager
stop at `0x5c5b80` reached `TVPlayerCall::add` (`0x572e4c`), then
lock (`0x619626`). The lock scheduled delay zero at `0x6196cc/0x6196d0`
through `0x61ba30` and called `changeStatus` at `0x61a01e`.
No `TVPlayerWait` constructor, call or timeout path ran
(`0x573148/0x573290/0x573472`).

We dispatched the lock notification either before both close waiters or
after both. In the latter order it woke both while the target remained
locked. Both returned −108 again and renewed their waits, giving four
busy results rather than two. Draining the captured timers before a stop
reply left only the target locked and sent zero backend closes. A supplied
positive or negative stop reply unlocked it and both callbacks still sent
close against the same backend ID. The four cases paired port assignment,
caller order, reply outcome and notification order. They are not a full
cross-product.

Transport was intercepted at `TVPlayer::call`. GLib scheduling, busy unwind,
earlier load and replies were simulated. An empty captured queue establishes
neither a live deadline nor completed teardown. Under
`build/phase-2/c1-browser-unload-20261225-001/`, `python -B timers.py`
(`f119e3829761`) reproduced `timers.json` (`7bd90e33c273`), `PASS 4`
twice. No bus or TV access.

### Does LS2 add a default timeout for stop?

**No default per-call deadline on the saved one-reply path.** Stage 228
sent one distinct HDMI stop wire message across both port assignments
with no explicit `LSCallSetTimeout`. Stage 308 replayed that message
through C1 03.53.45 `libluna-service2.so.3` (`e731f7ab993d`).
`LSCallOneReply` at `0xfe5c` reached `0xda2c → 0xde62 → _CallNew`
at `0xd5b8`. Allocation zeroed 0x58 bytes at `0xd5c8`. The one-reply
flag was set at `0xe432`. On return it was 1, timer source `+0x34`
was absent and timeout `+0x38` was zero.

As a positive control, `LSCallSetTimeout` followed
`0xfebc → 0xfef6 → 0xd888 → 0xd348`. A value of 1234 created a GLib
source, installed its callback and attached it at
`0xd370/0xd380/0xd38e`. Setting zero cleared the timer while the call
remained pending. This does not establish a deadline elsewhere in the
service or transport.

The guest simulated transport, GLib and URI parsing with no real peer or
clock. Under `build/phase-2/c1-browser-unload-20261225-001/`,
`python -B deadline.py` (`9fbc5caab9e7`) reproduced `deadline.json`
(`2a00e4bec755`), `PASS` twice. No live timeout or physical release was
tested. The [native app's report](../../native/phase2-hdmi-picture/session.cpp#L266)
already keeps hardware release unknown after acknowledgments. Resume only for
independent release evidence or a distinct app-permitted secondary caller.

### Does final sink destruction release the scaler before the receiver?

**Yes in all four successful offline closes.** Using the direct close
fields from the [pending stop replay](#can-a-pending-stop-prevent-close-from-reaching-hdmi)
with local pipeline aliases, the guest omitted the extra GIBB lookup at
`0x193f0`. After the supplied role change it closed either pane in
both jack orders. GIBB `98c22261bab5` at `0x1895c` closed the HDMI
source handle first. The receiver grant remained held.

- Sink destruction (`61fcee10303e`, `0x8c88`) reached proxy
  `bcbd9740e258` at `0x5bf6/0x5c04` and connector `c7cffeb1437f`
  at `0x1ca54`. While the modeled join at `0x1cce6` waited, the
  queued disconnect (`0x1ce48 → 0x1bf80 → 0x123a6`) reached the
  media server release at `0x584a8`. Only the closing pane lost
  its scaler. Both receivers still had grants.
- After quit, the inline disconnect at `0x1cc02` found an empty
  allocation. The worker ran twice in total but sent just one
  disconnect and one release. Video unregister at `0x128be` named
  only the retiring context. Proxy destruction (`0x5cd8`) repeated
  finalization without a further release. The connector and video
  destructors ran before the resource client destruction stub at
  proxy `0x5d28` and receiver grant return at `0x23f5c`.
- Unload returned zero. The peer kept both grants and sent fresh
  50 Hz timing on its own context. The empty video resource registration
  remained in the simulated server. IPC success, joins and resource
  client shutdown were modeled. This verifies software ordering only.
  Physical removal and outstanding hardware reads remain unknown.

### Does the video resource destructor retry a lost release?

**No retry in eight offline cases.** The [final sink replay](#does-final-sink-destruction-release-the-scaler-before-the-receiver)
modeled the resource client. For each of its four release lists we
registered an `avconnector` client, seeded a matching grant in the C1
media server and ran the saved client (`5f731199a4af`) with both send
results. Finalize at `0x7910` preserved the ID. Release at `0xa764`
returned 1 even when the modeled send at `0x6918` returned false.

Destruction at `0x7624` reached transport stop, join and transport
destruction (`0x764a/0x7654/0x7660`). No second release or explicit
`unregisterPipeline` went out. With delivery to server `0x584a8` the
registration was empty. Without delivery it still held MAIN or all three
SUB indices at this boundary. Constructor state, thread operations,
callbacks and transport were modeled. No later transport loss notification
was delivered. This result gives no evidence of a permanent leak or a
physical stop. Close the destructor investigation.

### Can the stock dump location select HDMI 1 at startup?

**No in the eight offline selections.** This is a different entry
from the [two VTM initializers](#can-either-installed-vtm-helper-consume-the-secondary-writer).
The C1 HAL `7dfc0463b0f1` checks the device at `0xdf72e` in
`HAL_VT_SetVideoFrameOutputDeviceDumpLocation`. Devices 1, 2 and 3
returned −1 for both locations. Device zero queried source size for
window zero at `0xdf852` or capacity at `0xdf892`. The two
`KADP_DE_CmdVTM` calls (`0xdf786/0xdf78e`) passed device 0 with
location 0 or 1. Region and output state also check zero
(`0xe0418/0xdfe7e`, inspection). The public
[O20 declaration](#what-does-lgs-public-o20-archive-show) separates
window from source/display location (`include/de_kapi.h:1995,2001`).

In adapter `bc5d0041ac15` at `0xd89b0`, command 4 returned −5 at
modeled capacity width 1920 and wrote geometry at 3840. Command 1
stored either location at record +0x64 (`0xd8bd2`). Neither changed
+0x1c, which image A `87f5f0cf1733` reads at `0xb58b0`.
Applying those writes to the saved SetVTM configuration before 0x4d
selected IPP3 tag 0x61, [MAIN feedback](#can-ipp3-select-hdmi-1-while-hdmi-4-keeps-main),
for both jack orders, both capacity values and both locations with the
four-window writer active. Two diagnostic controls substituting 1 at
+0x1c selected display feedback 0x40. No stock command was inferred
from those controls. Initialization, capacity, source size, first
record mapping and scheduling were modeled. No frame or TV access.

### Can a later dump location update switch IPP3 to CVI2?

**No in the modeled callback.** After baseline startup we applied
the [same command writes](#can-the-stock-dump-location-select-hdmi-1-at-startup)
to shared memory. The image A IPP3 manager at `0xa0dc` had applied the
row and returned −16. We called `MCU_DE_IO_RunFrameForWebOS` at
`0xb5bfc` directly with that current row and a synthetic descriptor.

In all eight combinations the callback revisited configuration at
`0xb5c9d → 0xb5798`. Changed records were copied at `0xb57f6`,
including location at +0x64 in the cache at `0x3ffe243c`.
An unchanged record skipped the copy. Neither location reopened
the row. The pending tag stayed 0x61 with distinct MAIN and secondary
selectors. Both +0x1c controls reached `0xbcf5c` and selected 0x40.
This closes the dump-location setter as a source selector in this
path. Automatic callback delivery and working capture remain unknown.

### Does QUAD device 1 track the IPP1 buffer index?

**No in four offline comparisons.** Unlike the dump-location setter,
`HAL_VT_QUAD_GetFrameBufferIndex` (C1 HAL `7dfc0463b0f1`,
`0xe0ce4–0xe0d12`) accepts devices 0 and 1. Adapter `bc5d0041ac15`
sets up four pointers 0x80 apart (`0xd7ec6–0xd7ed6`). The index getter
selects a pointer and reads one word at +0x44 (`0xd813c–0xd8156`).
Distinct word markers put the reads at +0x44/+0xc4 with the layout
value set to 4, and +0xc4/+0x1c4 with value 5. Neither getter wrote
to the mapped records.

Only the first layout was compared to the firmware. For both capacity
values and both jack orders we supplied the [QUAD initialization](#can-either-installed-vtm-helper-consume-the-secondary-writer)
and invoked the [image A callback](#can-a-later-dump-location-update-switch-ipp3-to-cvi2)
with a synthetic descriptor after manager result −16. The callback
wrote two halfwords at +0xc4/+0xc6 from `0x50204848` at
`0xb5d62/0xb5d65`. Seven more IPP1 updates rotated three distinct
pairs without writing the monitored record. Both getter results
stayed fixed. Layout selection on the TV, automatic delivery, capture
with a working manager and real frames remain unknown.

### Does QUAD device 1 return the IPP1 buffer pairs?

**No match in the same four [offline writer comparisons](#does-quad-device-1-track-the-ipp1-buffer-index).**
The C1 HAL `7dfc0463b0f1` sets a count of three at `0xe08c2/0xe08ea`.
`HAL_VT_QUAD_GetFrameBufferProperty` accepts device 1, calls
`KADP_DE_GetVTMStatus` at `0xe0a82` and retries if the first
word of the first pair is −1 (`0xe0a74–0xe0a8e`). An all-ones
control failed after 50 modeled polls. With the callback records,
both devices returned success on the first poll.

Marker controls confirmed that the same adapter layout choice
(`bc5d0041ac15`, `0xd825a–0xd826e`) selects the record. The HAL
copied three pairs from offsets +0x1c/+0x30, +0x20/+0x34 and
+0x24/+0x38 within it (`0xe0ace–0xe0aee`). With layout value 4,
device 1 returned `[0,0], [0,3], [0,0]` before and after the
seven updates. Device 0 returned the seeded base and five −1 words.
No returned word was used as an address. The callback used a simulated
descriptor and the manager had returned −16. Success alone cannot
qualify these results as frames or establish safe ownership.

### Does a successful QUAD wait prove a frame arrived?

**No. The HAL reported success even after a timeout.** For device 0
or 1, `HAL_VT_QUAD_WaitVsync` (`7dfc0463b0f1`, `0xe0e40–0xe0e7e`)
sent the device number to adapter `bc5d0041ac15`. Its GetVTM routine
at `0xd7f90–0xd7fb0` emitted `0x80806159`. C1 kernel `10adace3603b`
copied the 128 bytes and selected wait 2 for device 0 or wait 3 for
device 1 (`0x63e63c–0x63e658`, `0x63f024–0x63f030`). These reached
`VIDEO_WEL_WaitVsync` at `0x6512d0` and `VIDEO_WER_WaitVsync` at
`0x6513d8` respectively.

With the matching flag cleared during the first modeled sleep, both
inner waits returned 0. Without any flag clear, both returned −62
after ten sleeps. All four calls reached the HAL with result 0.
The device 1 branch already zeroed the result at `0x64bbb8`.
No index came back in the request. The simulated flag clears establish
no link to IPP1. The kernel's MCU handlers at `0x650c20/0x650c58`
clear distinct flags and wake separate queues. Their input source
remains to be established. File state, copying, scheduler and wake
delivery were modeled. No frame or live TV was involved.

### Does the O20 interrupt wake QUAD device 1?

**No on the C1 driver path.** The previous [QUAD wait](#does-a-successful-quad-wait-prove-a-frame-arrived)
supplied a flag clear. This time the guest suspended the wait, dispatched
`DE_IPC_interrupt` in kernel `10adace3603b` and ran the functions
from its scheduled tasklet records. LG's [O20 header](#what-does-lgs-public-o20-archive-show)
`include/base_types.h` (`4d8a1ef19231`, lines 185, 189, 196–197)
puts O20 revisions in 0x2400–0x24ff. All exceed the comparison
at `0x652020–0x65202c`.

| Supplied status | Scheduled work with unchanged mute | Queue reached |
|---|---|---|
| Bit 24, revision ≤0x199f | `0x652214 → 0x650c58` | WER, device 1 |
| Bit 24, newer revisions | `0x652030 → 0x651e40` | General VSYNC |
| Bit 25, both branches | `0x652174 → 0x650c20` | WEL, device 0 |

All 36 combinations of six revisions, either waiter and the two bits
alone or together matched. On O20, device 1 always exhausted ten
sleeps even with both bits set. The older control woke on bit 24.
Image A `87f5f0cf1733` posts bit 25 at `0xb5e6e–0xb5e87` in
`RunFrameForWebOS`. The table covers the modeled CPU dispatch.
The status, revision, scheduler, tasklet enqueue, mute responses and
wait primitives were simulated. No physical interrupt was observed.
Close the QUAD device 1 path.

### Which writer completes buffers in the VT source queue?

**MAIN feedback in all four offline runs.** The [earlier manager
failure](#can-a-later-dump-location-update-switch-ipp3-to-cvi2) was
specific to its startup state. In that guest current MAIN +0xc8 was
zero at image A `0x9d4f7–0x9d4fa`. With [both input tasks](#can-both-hdmi-processing-tasks-advance-independently)
running, the field contained 1920×1080. We passed the kernel VTG
location 0 startup record to 0x4d after eight updates. This used
the kernel's VT path, distinct from HAL QUAD.

- MAIN invoked the IPP3 manager at `0x8471 → 0xa0dc` for tag 0x61.
  At `0xa375–0xa381` the guest called `0xb5bfc` with row
  `0x3fffd280` and descriptor `0x3fff2ca8`. The latter supplied
  the index at +0x245. Firmware stored it at shared +0x128
  (`0xb5dfd`) and posted bit 25 at `0xb5e87`.
- Four updates with only MAIN starts produced four posts with IPP1
  stationary. Four with only IPP1 starts rotated all three secondary
  pairs without a post. The three capture bases matched neither
  writer's programmed bases. Both jack and task orders agreed.
- In kernel `10adace3603b`, `vt_capture_thread` waited on WEL
  (`0x670038–0x670048`). The getter read reply +0x90 at `0x66dd94`
  from shared +0x98. With zero queue offset, the lookup at
  `0x66fe68–0x66fe78` delivered 0, 1, 2 four times per run to
  `vb2_buffer_done` and notification at `0x66ff84/0x66ff90`.

The guest passed records between separate firmware and kernel models.
It supplied timing, interrupt schedules, memory, an unused diagnostic
argument, a successful wait per post, and three fresh queued entries
per triplet. It intercepted completion and notification. No DMA,
user buffer release, pixel content or hardware timing was verified.

### Does display feedback complete an IPP1 buffer?

**No in the modeled display branch.** With kernel VTG location 1
the [same queue](#which-writer-completes-buffers-in-the-vt-source-queue)
used tag 0x40. IPP1 alone rotated all three pairs before and after the
display intervals. Neither four-update block produced a capture post.
In between, we withheld both input starts and supplied bit 6 and
bit 14 together at `0xc9014010` every 16667 modeled microseconds.

In image A, `0x20398–0x2039e` and `0x206c0–0x206c6` posted 0x100
and 0x200 on `0x3ffeeab0`. IPP3 took the start at `0x7a6ab` and
entered the manager via `0x7a6d7`. All four jack and task combinations
kept the same IPP3 descriptor at `0xa381` and produced indices
0, 0, 1, 1, 2, 2 with IPP1 stationary. Kernel `0x66fe0c–0x66fe18`
suppressed duplicates. Only 0, 1, 2 reached completion. The interrupt
schedule was synthetic. No real frames or independent HDMI feed were
observed.

### Can CVI3 keep the first HDMI selection when MAIN changes?

**Candidate in image A, with a supplied start mode.** The
[previous VTG test](#can-ipp3-select-hdmi-1-while-hdmi-4-keeps-main)
changed window 3 before or after setup. Instead, we started MAIN alone,
started capture with the saved **location 2 branch control** and
changed only window 0. No second source window or secondary display
was set up. This is a different order from the solo SUB0 milestone.

- With both HDMI orders, the first port was copied from MAIN at
  `0xb591f–0xb5928`. IPP3 ran via `0x7a6d7` with tag 0x13.
  After the new MAIN source, timing and region commands, the current
  MAIN row and CVI0 changed to the second port. The IPP3 row and
  selector at `0xc9000500` bits 14–17 kept the first code
  (6 for HDMI 1, 0 for HDMI 4). The IPP1 address pair and slot 3
  stayed zero.
- Without an intervening disconnect, posts continued. With the
  [MAIN close messages](#can-both-hdmi-processing-tasks-advance-independently)
  and three idle updates, the manager returned −16 and stopped
  posting until the new MAIN was active. In both orders, each of the
  four cases then delivered nine indices in three complete rotations
  to the [modeled VT queue](#which-writer-completes-buffers-in-the-vt-source-queue).
  MAIN rotated four pairs distinct from the three sampled capture bases.

The guest supplied 1080p60 timing blocks on CVI0 and CVI3, interrupts,
coherent memory, modeled queue waits and location 2. It did not route
physical HDMI signals into those blocks. The port code alone cannot
prove which pixels reached capture. A stock start, upstream routing,
continued receiver ownership, real frames and safe teardown are unknown.
No TV trial.

### Does 1080p HDMI request CVI3 automatically?

**No in the two ordinary MAIN starts.** On C1 03.53.45 image A
`87f5f0cf1733`, the [VTG start](#can-ipp3-select-hdmi-1-while-hdmi-4-keeps-main)
can also choose CVI3 through MAIN flags at `0xb58b0–0xb58bd`.
We tracked writes covering mask 0x600 in the pending and current
MAIN rows at +0x10. On HDMI 1 and HDMI 4, every observed value was
zero from setup through eight simulated 1080p60 updates.

The video handler cleared these bits at `0xb483c`. The current row
received the pending flags at `0x1e11f–0x1e12e`. The alternate path
to setting the bits at `0xb47cc–0xb4820` checks mode 9 and dimensions
above 4100 × 2300 at `0xb4744–0xb4762`. Each port reached the flag
check at VT start. Location 0 gave tag 0x61 and location 1 gave 0x40
in separate copies of that state. Neither selected 0x13. This covers
the saved 1080p setup only. No TV test.

### Does the CVI3 clock stay with the first jack?

**No. Close the MAIN transfer idea.** We compared the four
[location 2 simulations](#can-cvi3-keep-the-first-hdmi-selection-when-main-changes)
with two successive MAIN HDMI selections in the saved C1 kernel
`10adace3603b`. Neither selection addressed a secondary window.
The [clock and data mapping](#do-the-hdmi-clock-and-data-selectors-agree)
distinguishes clock index 3 from data code 6 for HDMI 1.

| MAIN change | CVI3 data code | CVI3 clock index | Final source pair |
|---|---|---|---|
| HDMI 1 → HDMI 4 | 6 → 6 | 3 → 0 | HDMI 1 data, HDMI 4 clock |
| HDMI 4 → HDMI 1 | 0 → 0 | 0 → 3 | HDMI 4 data, HDMI 1 clock |

At `0x6815e0 → 0x681278`, revision 0x24af took `0x681530 → 0x681524`
and 0x24b0 took `0x68157c → 0x681430`. Both wrote the clock word at
mux +0x0c. CVI0, CVI1 and CVI3 followed MAIN. CVI2 stayed unchanged.
See [LG O20](#what-does-lgs-public-o20-archive-show)
`chip/o20/sys/o20a0/cvi_syn_o20a0_reg.h:83–98` (`f6b36345275b`).

In all eight comparisons the first four posts had matching selections.
All nine final posts per case had mismatched selections. The timing
supplied to the firmware guest allowed those posts. These were separate
replays joined at settled selections, excluding the idle interval.
No measured clocks, physical lock, pixels or TV test.

### Can a GPS lock hold an IPP1 frame?

**No in the two-writer simulation.** In kernel `10adace3603b`,
`start_streaming` calls `gps_if_control` at `0x67320c`. It fills
the shared address at `0x6770ec` and passes control to
`DE_IO_SetGPSControl` at `0x67720c`. The latter sends 0x58 bytes
as command 0x6d at `0x64b450–0x64b490`. [LG O20](#what-does-lgs-public-o20-archive-show)
`include/de_kapi.h:3143–3162` names the GPS and decoder IDs separately.
We modeled the packet with GPS instance 0 and decoder ID 0 or 3.

- Image A `0xb9f6e → 0xb8008` cached 56 bytes per instance at
  `0xb8082–0xb8091`. It prepared tag 0x21 at `0xb8154–0xb81f7`.
- Kernel `gps_if_lock_buffer` at `0x677270–0x677330` wrote the index
  and flags. Feeding those records to `PQE_CheckLockBuffer4GPS`
  with the pending GPS row reached `0x7ad23–0x7ad91`. The three lock
  bits in the GPS descriptor at `0x50364090` changed through
  1, 3, 7, 6, 4 and 0 as we locked and unlocked each buffer.
- In both HDMI orders and both decoder choices, with all three bits
  set, IPP1 completed three rotations in nine modeled updates. Its
  address pairs were distinct from the supplied GPS destinations.

The lock check ran directly with a simulated shared block, coherent
memory, logging and mutexes. No GPS capture task, actual lock lifetime,
physical frames or TV access.

### Where does the GPS manager get its frame addresses?

**A separate input record in all twelve cases.** On C1 image A
`87f5f0cf1733`, `PQE_TASK_Ipp4GpsManager` took the [GPS command](#can-a-gps-lock-hold-an-ipp1-frame)
row through `0x7b148 → 0x7b257 → 0x16040 → 0x160d2 → 0xa6dec`.
The input helper checks for source tags in the 0x20 group at
`0xa6e19–0xa6e25`. Direct controls with the active HDMI rows
(0x10 and 0x12) both returned −1 there.

GPS tag 0x21 with +0x10 bit 3 set chose index 3 at `0xa649d–0xa64a6`.
The table at `0x3ffe1fbc` pointed to `0xc90262c0`. The input routine
read the record base and update word at +0x20/+0x24
(`0xa6f58–0xa6f5d`). With no base, the sampled address pair stayed
zero. With either synthetic record, `0xa7008–0xa701a` copied 64 bytes.
The pair at `0x5035c638 + 0x20/+0x24` matched the supplied markers,
distinct from every sampled IPP1 pair. Both HDMI orders and decoder
IDs 0 and 3 agreed. See the [LG O20](#what-does-lgs-public-o20-archive-show)
decoder record in `include/de_kapi.h:3128–3139`.

We stopped on return from the first input check. It returned 0x106
in all twelve cases, including those without a base. These markers
identified a data dependency. They supplied no valid decoded video.
Which producer supplies that record, delivery of a finished GPS
buffer and physical operation remain unverified. No TV access.

### Do normal GPS starts change the input record source?

**No across all eight selections and both HDMI orders.** The
[previous input controls](#where-does-the-gps-manager-get-its-frame-addresses)
held GPS instance 0 fixed. In C1 kernel `10adace3603b` the input
method at `0x6758b0 → 0x675964` writes **the same index** to the
GPS instance and decoder ID. We ran that method and `start_streaming`
through `0x67320c → 0x677078 → 0x64b490` for indices 0 through 7.
All eight intercepted 0x6d packets carried the matched IDs.

O20 initialization at `0x67f434–0x67f440` and `0x67f6a4–0x67f718`
mapped four 64-byte banks from `0xc9026200` to `0xc90262c0`
into `gDE_VDEC_O20` at `0x2161cf0`. The fourth bank contains
the base and index read by IPP4. With the kernel packets, all 16
manager runs copied the markers from the same supplied ring.
The results differed from the three sampled IPP1 address pairs.

The guest supplied file and queue objects, input count, output memory,
1080p dimensions, kernel services and one synthetic input record.
No working decoder, completed capture or physical alias was assumed.

### Does the decoder publish a matching GPS ring?

**Yes in the saved decoder code.** The [C1 decoder file](../device-tests/c1-journal.md#decoder-file-for-the-gps-trace)
(`25564df13b36`) contains a matching producer. All addresses below
for the decoder functions are file offsets. The runtime image and
physical connection to the display processor remain unverified.

- `DE_IPC_HAL_Init` at `0x4c8668–0x4c86bd` initialized six banks
  starting at `0xf0001c00` with stride 64. The 4096-byte allocation
  at `0x4c86c0–0x4c86e1` feeds the table at `0x5055b030`.
  Code at `0x4c8750–0x4c876b` installed 64 pointers and index 63.
- For channel 3, `DE_IPC_HAL_SetNewFrame` at `0x4c895c–0x4c89ab`
  incremented the index modulo 64 and wrote the base and index to
  `0xf0001ce0/0xf0001ce4`. Across 65 supplied frames the slots went
  from 0 to 63 and back to 0. The entry received the instance in
  bits 18–22 at `0x4c8abc–0x4c8ae9` and the caller's first two
  words at +0x20/+0x24 via `0x4c89f0–0x4c8a06` and
  `0x4c8b54–0x4c8b7f`. Channels 0, 1, 2, 4 and 5 wrote their pair
  directly and left the ring index at 63.
- For instances 0, 3 and 7 in both HDMI orders, we explicitly copied
  the two producer words to [the display guest](#do-normal-gps-starts-change-the-input-record-source)
  at `0xc90262e0/0xc90262e4` and the first 64-byte record to shared
  memory. The GPS input check read back the instance and both caller
  words in all six cases. No pair matched the secondary HDMI writer.

[LG O20](#what-does-lgs-public-o20-archive-show)
`core/vdec/hal/o20/vdec_base.h:37–45,88–91` (`69a900860531`) and
`chip/o20/os/linux_platform.h:51` (`b481bc1d4f16`) describe the
two address spaces. The copy models their correspondence. It cannot
establish hardware aliasing. Allocation, translation, enabled IPC
and caller records were supplied. Execution stopped after the address
writes and first GPS input check. No picture trial.

### Which caller supplies the decoder ring pair?

**The decoder display queue supplies both words.** In
[`vdec.bin`](../device-tests/c1-journal.md#decoder-file-for-the-gps-trace)
`_vdisp_setnewframe` at `0x4be341–0x4be34d` passed the context's
instance and supplied frame to `DE_IF_SetNewFrame`. The latter
resolved the handler at `0x4c6f8f → 0x4c5dfc`, took the output
channel from its first byte, and stored the instance at +0xa4
of the outgoing record at `0x4c703e`.

After the 208-byte copy at `0x4c72d5`, the slot rotation reached
`0x4c7345 → 0x4c5d34`. The first two frame words went into the
channel record at `0x4c5d4a–0x4c5d54` and from there to the
[display writer](#does-the-decoder-publish-a-matching-gps-ring)
at `0x4c735a`. [LG O20](#what-does-lgs-public-o20-archive-show)
`core/vdec/vds/disp_q.h:49–52` (`0af66430be80`) identifies luma
and chroma. See also `core/vdec/vds/vdisp_drv.h:118–119`
(`e425731759ba`).

In all 36 combinations of three instances, six output channels and
two frame markers, the selected channel received the original pair.
Only channel 3 used the ring. The guest supplied the display state,
handler, empty slots, channel, frame, allocation and copy primitive.
Execution stopped after both address writes. No source acquisition
or hardware access.

### Can write_picture acquire an HDMI frame?

**No acquisition in the traced path.** The decoder has separate
calls to `VDISP_SendNewFrame` from `display_picture` at
`0x4abc7d/0x4abc9a` and `write_picture` at `0x4b2406`.
The latter takes an existing picture. [LG O20](#what-does-lgs-public-o20-archive-show)
`core/vdec/include/vo_kapi.h:50,85–136` (`d5d1e2c89a1f`)
describes the request. In [the saved decoder](../device-tests/c1-journal.md#decoder-file-for-the-gps-trace),
the dispatch at `0x4b2b81–0x4b2b87` leads to `0x4b35a1 → 0x4b2000`.

In all twelve tests, varying the two supplied markers independently
changed just the corresponding word in the pair passed to the display
queue. The copy was at `0x4b2089–0x4b2093`. The guest supplied an
initialized context, no extra data, an available queue, locking and
zero fill. It stopped before submission. This cannot give a client
ownership of [a rotating IPP1 frame](#does-ipp1-completion-give-a-client-one-frame).
Close GPS as a source of HDMI frames. No buffer import or TV command.

### Does the decoder report read completion for channel 3?

**No through this callback.** [The C1 decoder](../device-tests/c1-journal.md#decoder-file-for-the-gps-trace)
registers `DE_IF_NotiVdoReadDone` at `0x4c6140–0x4c6149` through
`0x4c8634–0x4c8641`. Its interrupt handler at `0x4c8598` tests
six status bits, acknowledges each at `0x4c85cb`, then explicitly
skips channel 3 at `0x4c85d4`. Across all 64 masks the dispatcher
cleared every supplied bit. With only bit 3 set, it returned 1
with **no callback**.

The callback scanned the instance table at `0x4c5ec2–0x4c5efa`
and set +0x570 on the first handler with the matching channel at
`0x4c5f88–0x4c5f8d`. A duplicate channel 1 handler was untouched.
In 18 separate tests with the threshold set to 1, the five direct
channels reached the pair write only after their matching event.
Channel 3 always proceeded through `0x4c7310–0x4c7331`, including
when no event was supplied.

These tests modeled interrupt status, clear behavior, channel
assignments and buffer slots. The flag carries no physical read
count or last address. It supplies no lifetime guarantee for HDMI.

### Does either HDMI row send the decoder read event?

**No.** Image A `87f5f0cf1733` labels the event
`VDEC-CH%d ACK` at `0xa655d`. The sender at `0xa64e4` checks the
enabled row and requires a tag in the 0x20 group at
`0xa64f7–0xa6502`. Both HDMI orders with active MAIN and IPP1
had tags 0x10 and 0x12. All four direct checks returned at this
comparison without writing the event.

With decoder tags 0x20 and 0x21 substituted only in guest copies,
the same function used `0xa644c` to choose channels 0 and 1 and
wrote masks 1 and 2 at `0xa6523` to `0xc90263e0`. The actual
GPS setup row from the [kernel replay](#do-normal-gps-starts-change-the-input-record-source)
gave mask 8. Passing each mask to the [decoder dispatcher](#does-the-decoder-report-read-completion-for-channel-3)
flagged the two direct channels and skipped GPS. See
[LG O20](#what-does-lgs-public-o20-archive-show)
`chip/o20/de/de_ipc_reg_o20a0.h:707–731` (`2238c8e93bc3`).

The tests called the sender directly and modeled delivery of the
mask. No interrupt source was sampled on hardware. This channel
notification cannot confirm IPP1 ownership or GSC1 shutdown.

### Does the LNE scheduler take an IPP1 frame?

**The tested scheduler takes a job with its own input address.** In
C1 03.53.45 kernel `10adace3603b`, `_lne_pqe_ipc_run` saves the job at
`0xaf9a90`. The fragment at `0xaf9e4c–0xaf9e8c` copies the low words at
+0x20, +0x38 and +0x50 into a 16-byte slot. Display image A
`87f5f0cf1733` initializes four slots at `0xd4d40`. Its scheduler
checks the addresses at `0xd4e80–0xd4ee0` and writes weights, input
and output at `0xd4f30/3a/44`. The log strings at `0xd4f67/73`
identify the three fields.

All 16 offline cases (two jack orders × four slots × two input
addresses) followed the supplied job. Changing only its input moved
only the input register. The three rotating IPP1 pairs stayed distinct.
The model provided a 2 MiB pool and ready state, stubbed the init log,
copied the kernel slot into the display guest and stopped at the output
address store. No MCU1 execution, physical shared memory, transferred
pixels or completed job was verified.

### Who fills the LNE input buffer?

**The client writes the input bytes. Close LNE as an HDMI acquisition
route.** C1 03.53.45 kernel `10adace3603b` queues an allocated input at
`0xaf8f14/78–90` and copies from the writer at `0xaf8fa0–0xaf8ff0`.
`_lne_have_input` compares the filled count with the requested size at
`0xaf7710–1c`. The worker takes the head at `0xaf8b0c` and moves the
input descriptor into the job at `0xaf8c28–48`, then passes that job at
`0xaf8c7c–84`.

In four offline cases (two allocations × two byte patterns), readiness
was false with an empty queue and after 32 of 64 bytes, true after
the second write and false after removal. Both the [IPC slot](#does-the-lne-scheduler-take-an-ipp1-frame)
and direct programming at `0xaf9580–98` used that same input allocation.
Changing the bytes alone kept the address fixed. These were isolated
kernel fragments with modeled allocations, locks and copy helper.
Neither backend supplied a frame of its own.

### Can the CVI or sub-scaler freeze hold IPP1?

**Neither request reached a freeze handler in the modeled firmware.**
C1 03.53.45 kernel `10adace3603b` sends 0x40 with four bytes at
`0x645b84–90` and 0x44 with eight at `0x6447dc–e8`. Image A
`87f5f0cf1733` takes `0xb9c3a → 0xba062` for both. The optional
diagnostic at `0xba070` says “Invalid DE IPC”. With the fixture’s
logging flags both return zero at `0xba088–8c`.

In both jack orders, the sub-scaler request and three CVI selections
matched the no-command control through six further updates. MAIN
used four pairs and IPP1 reused all three. The [window freeze](#can-freeze-protect-the-rotating-buffers)
control reached `0xb634e` and changed the pending row in both orders.
We stopped that control at dispatch. No physical freeze or safe
release was tested.

### Can the picture enhancement reader isolate CVI2?

**No independent source in the sampled output.** In C1 03.53.45
kernel `10adace3603b`, `PE_INF_O20_GetPixelRead` at `0x87f290` takes
a different path from the [CVI getter](#can-the-cvi-pixel-getter-observe-hdmi-1-passively).
With separate synthetic banks for CVI A–D, VCP DISP and LED RP,
indices 0 through 19 all sampled the latter two banks at
`0x87f2e8–0x87f384`. The branch table at `0x87f41c–30` selected
15 named WCP and LED fields including coordinates, marker settings
and component values. Nonzero selectors 1–3 skipped those reads at
`0x87f2c0`. The guest intercepted formatting and copying.

This output supplies no per-jack frame or indication of IPP1 ownership.
Selecting a new sample position involves writes in the separate setter
(`0x87efd4`, `0x87f018`). Keep it out of passive testing.

### How does the writer find the secondary pool?

**It calculates the address from the window number.** In C1
03.53.45 image A `87f5f0cf1733`, searching for a literal address alone
would miss both observed paths. The two calculations at
`0x953d–0x9552` and `0x9671–0x9688` use
`0x3ffeedb0 + 0x3548 + 620 × window`. Window 1 yields `0x3fff2564`.
In both jack orders, seven of eight modeled starts passed that pointer
to both writer calls at `0x9590/0x95aa` and to `0x1c32c` at `0x9690`.
None took the literal loads at `0x9508/0x963b`.

The bytewise search also found the [encoder branch](#can-the-encoder-use-cvi2-without-a-sub0-display)
at `0x9fac → 0x9fbe` and a field lookup at `0xa7d4c → 0xa7d58`.
In six isolated controls `0x8de3c` used the slot number to fetch
the low two bits at descriptor +0x4c + 40 × slot. The caller labels
this value `fieldId` at `0xa7d9e`. Neither branch ran here.

A separate calculation at `0x793fc–0x79415` can pass the same
descriptor to a callback after the IPP1 wait. None of the sampled
starts reached that call. Literal matches can include misaligned
bytes and the search does not cover every computed address.

### Does the IPP1 wait callback mark a finished frame?

**No. The store is on the missed-wait path.** On C1 03.53.45 image A
`87f5f0cf1733`, the [post-wait call](#how-does-the-writer-find-the-secondary-pool)
at `0x7941a` targets `0x400190b4` (file offset `0x1c2a0`).
It selects bits 7–10 of the descriptor and sets the selected slot’s
top three status bits to 2 at `0x1c2cb`. This is one of the
[status patterns already shown to permit reuse](#does-ipp1-completion-give-a-client-one-frame).

The 16 isolated waits used both jack orders, sampled counter 64,
previous miss counts 9 and 10, a cleared slot status, and two
values each for PIC_END and the guard at `0x3ffe2da4`. PIC_END set
returned success and reset the miss count at `0x79324–32` without
this call. With PIC_END clear, the count incremented at `0x79374–76`.
Only the tenth miss with a synthetic zero guard reached the store
and returned success. The eleventh miss and the observed guard 13
each prevented it at `0x793e6–f9`. This covers firmware state only.

### Does the IPP1 slot history prove a frame finished?

**No. After startup the history advances before either new address
is programmed.** In both jack orders on C1 03.53.45 image A
`87f5f0cf1733`, initialization wrote the first pair before inserting
slot 0. On each of the next six updates, `0x1c300–22` shifted the
history and wrote the selected index at descriptor +0x244.
`0x1c68b` advanced the count. Only then did `0x11ea3/0x11f83`
program the matching luma and chroma addresses.

The eighth write selected slot 1 and shifted slot 0 into second
place in all six controls. This happened with PIC_END set, with
PIC_END clear and counter zero, and with PIC_END clear and the
[synthetic missed-wait branch](#does-the-ipp1-wait-callback-mark-a-finished-frame)
taken. Neither position distinguishes a confirmed end from these
other outcomes. This was CPU instruction order with supplied status,
without a physical transfer.

**Separate lead.** The same registers have readbacks. The branches
at `0x8dc24 → 0x8dc08` and `0x8dd8e → 0x8dd48` read
`0xc901710c/0xc901740c`. Their callers and synchronization remain
unknown. Reading back a programmed address alone cannot establish
completion or prevent reuse.

### Do the IPP1 address getters have another direct caller?

**Only the [known MIF report](#does-ipp4-give-the-app-another-frame-path)
survived the direct-call check.** In C1 03.53.45 image A
`87f5f0cf1733`, `0xad5e7/0xad5ee` call `0x8dbe4/0x8dd24`.
The other apparent CALL8 to the first getter at `0x2e4fd` is part
of a `logo_den_v` format string. We found no aligned absolute entry
pointers in that image. Computed calls remain outside the check.
No additional frame or hold interface surfaced. We did not repeat
the MIF samples.

**Address cache.** A separate path saves the two addresses
programmed at `0x11e08–1a` into indexed tables at
`0x5035bc48/0x5035bc40` via `0x11e1e–3a → 0x11f80`.
The helper called at `0x7d1f0 → 0x8de58` can write nonzero cached
pairs back to `0xc900ae6c/0xc900ae8c` at `0x8df7a/86` and
`0x8dfc7/d1`. The [layout switch check](#can-a-previous-layout-keep-feeding-gsc1)
below identifies these as SRE writer addresses. GSC1 has separate
reader registers.

### Can a previous layout keep feeding GSC1?

**Yes after a direct switch in the model. The cache belongs to
a writer.** In C1 03.53.45 image A `87f5f0cf1733`, distinct markers
in a separate guest isolated two different MIF entries. Across IDs
0–51 the name table at `0x5035837c` and getters at `0x8dbe4/0x8dd24`
identified the following pairs.

| MIF entry | Luma / chroma | Getter branches |
| --- | --- | --- |
| 18, `MIF_W_M0_SRE` | `0xc900ae6c/0xc900ae8c` | `0x8dc1e/0x8dd5e` |
| 20, `MIF_R_M0_OSC1` | `0xc9007c4c/0xc9007e4c` | `0x8dc90/0x8ddac` |

Both jack orders started in picture-by-picture. We ran the ND0 task
at `0x7d5c0` using posts from `0x7d8d/0x9859` with modeled event
delivery and successful waits. At the change to submode 7, either
both posts had been serviced or one pair remained pending. Each
case then received six updates. No direct cache call was supplied.

- With only `0x0c [4]` and `0x5a [7]`, slot 3 survived. All six
  display passes still reached `0xaa90` and programmed GSC1, even
  though IPP1 now rotated three pairs without new ND0 posts.
  A delayed secondary post consumed slot 1, restored the cached SRE
  pair twice at `0x8df7a/86` and `0x8dfc7/d1`, then programmed a new
  pair and forwarded the row at `0x7d071`. GSC1 followed that new pair.
- The full secondary disconnect before the new setup cleared both
  slots and the old allocation. The delayed secondary task took the
  empty-slot exit at `0x7d0cf`. No new GSC1 address stores occurred
  in six passes. **The previous GSC1 addresses remained programmed.**

These eight schedules test order only. The fixture supplies timing,
waits and task service. The [corrected clock replay](#does-main-skip-every-other-input-pulse)
is the reference for cadence. No physical stop, reactivation or
permission to change layouts on the TV was established.

### Does a clean writer join disturb MAIN?

**MAIN matched the control in simulation.** Starting with one 1080p60
HDMI input on C1 03.53.45 image A `87f5f0cf1733`, we waited for
the modeled MAIN dark bit and mute reasons to clear. We then forked
the [corrected clock model](#does-main-skip-every-other-input-pulse) at
416.667 ms. The control kept only MAIN configured. The other branch
added the [submode 7 writer](#can-three-or-four-windows-supply-frames-without-sub0),
disconnected it, added it again and disconnected it again.
Both branches received the same two synthetic input clocks and
120 Hz display events in each jack order.

- All 50 display samples per order agreed on the MAIN writer pair,
  reader pair, dark bit and mute reasons. MAIN cycled through four
  pairs. Its logged luma writes and display selections matched the
  control including their simulated timestamps.
- IPP1 made eight luma stores during the first nine periods and six
  during the next six enabled periods, rotating three pairs each time.
  Slot 3 and the sampled GSC1 addresses stayed zero. We saw no ND0
  posts or GSC1 luma stores.
- The two five-period gaps after disconnect had no IPP1 stores.
  The pool base cleared while the last writer addresses remained
  programmed. The second join reused the original pool base.

This check began with an empty secondary display history. The
[previous layout](#can-a-previous-layout-keep-feeding-gsc1) matters.
No pixel motion, device bandwidth, safe buffer reuse or app-level
acquisition was demonstrated.

### Who requests the quad and triple layouts on the C1?

**No production caller was identified in the saved sample.** We
checked 41 distinct ARM32 ELF inputs, including local test artifacts.
Only the C1 03.53.45 HAL `7dfc0463b0f1` and adapter `bc5d0041ac15`
contained the exact quad-mode names. The manifest and the nine
specific function names checked are in the [private replay](../build.md#c1-dual-processing-replays).

In the HAL, the direct Thumb call at `0xabb26` belongs to
`HAL_VSC_VIDEO_DEBUG_Test`. It reads decimal input at `0xabb1e` and
prints the result at `0xabb32`. The two calls inside
`HAL_VSC_SetQuadWinMode` at `0xaa160/78` select the multi-window and
submode operations. In the adapter, `0x17606e` calls the multi-window
setter. The other callers of that setter included
`KADP_VP_SetOperation` at `0x175a3a/90/ce`. The HAL uses that path
for UD output, while Twin Zoom requests submode 4 or 3 at
`0xaa774–78`. Neither establishes a caller for the combined
layout request. The legacy backend `7d6ed117b10a` entry
`VIDEO_CFG_SetVideoDisplayMultiWindowMode` returns zero immediately
at `0x4d8a34–36`.

The direct scan resolved 2,027 HAL and 3,486 adapter PLT entries.
Other binaries, indirect calls and direct kernel clients remain
outside the check. No debug menu or TV interface was invoked.

### Does quad mode success confirm the whole request?

**No.** In an offline ARM replay, C1 03.53.45 HAL `7dfc0463b0f1`
called the adapter `bc5d0041ac15` twice at `0xaa160/0xaa178`.
The first path requests multi-window operation and updates picture
information. The second selects the submode. The first call’s result
is forced to zero at `0x17609c` even if an earlier operation failed.

| HAL argument | Multi-window request at `0xd10be` | Picture field at `0x1711e4 → 0x171226` | Submode at `0xd3a6c` |
| --- | --- | --- | --- |
| 1 | 4 | 4 | 7 |
| 2 | 4 | 4 | 8 |
| 0 | 0 | 0 | 0 |

All three commands still reached submode selection after a failed
multi-window request or picture update. The HAL returned zero in
those six cases and three success controls. A failed submode call
returned −1 in all three remaining cases. We supplied an open
descriptor and a different initial picture value, modeled locks and
logging, and intercepted the picture and kernel calls. No delivery to
firmware or TV operation was assumed.

### Which layout command stops IPP1 updates?

**Clearing the multi-window setting alone left IPP1 running.** In the
[clean join](#does-a-clean-writer-join-disturb-main) on C1 03.53.45
image A `87f5f0cf1733`, submode 7, five simulated input periods after
`0x0c [0]` produced the same five IPP1 luma stores as no command.
The three pairs continued rotating in both jack orders.

Clearing the submode with `0x5a [0]`, sending both settings in
[HAL order](#does-quad-mode-success-confirm-the-whole-request),
or resetting only the secondary source with `0x52 [1,0,1,0,0]`
each removed the allocation and left the last addresses programmed.
None of those six cases posted another IPP1 start. All ten cases
matched the running control for MAIN luma stores, displayed pairs
and sampled mute state. These were isolated message deliveries.
The absence of a task wake cannot certify hardware retirement.

### Does closing the display engine file clear the writer?

**No layout reset in the file release callback.** On C1 03.53.45
kernel `10adace3603b`, `g_de_fops` at `0x187d1a8` points to
`DE_Open` and `DE_Close` at offsets +0x58 and +0x68.
`DE_Close` at `0x634af8` decremented the open count and called
`DE_IO_ReleaseVTM` at `0x634b24`. The latter compared the task ID
with the list at `0x187e660` and logged a match at `0x6467dc`.

All eight offline cases returned zero. With either one or two
opens and an empty, unrelated, matching or mixed VTM list, the
counter decrement was the only non-stack store. No submode, source
reset or other display message was sent. The guest supplied the
inode, list, task ID helper and logger. This isolates the display
engine descriptor. Other device releases and process-wide cleanup
remain separate. Do not rely on this close for a safe writer stop.

### Does the multi-window source selector route a second HDMI jack?

**No routing in the traced command.** The [LG O20 archive](#what-does-lgs-public-o20-archive-show)
does name `LX_DE_MULTI_IN_HDMI_HDMI` and `LX_DE_MULTI_IN_HDMIA_HDMIB`
in `include/de_kapi.h:1312,1325`. Across 2,949 archived driver source
and header files, we found the two names and `LX_DE_MULTI_SRC_T`
only in that enum declaration. The O20 selector instead takes
`LX_DE_MULTI_WIN_SRC_T` (`chip/o20/de/de_reg_o20.h:169`). Its two
fields are window and input class, with 3 meaning HDMI
(`include/de_kapi.h:1286–92,1333–37`). Neither specifies a jack.

C1 03.53.45 kernel `10adace3603b` sent both words in message 0x46
at `0x645cf4–0x645d08`, matching `core/de/mcu/de_ipc_def.h:183`.
We modeled successful transport and the O20 table entry at
`0x109eae8`. For windows 0–3 and input classes 0 and 3, the O20
callback at `0x682ab0–b8` simply returned zero. Delivering those
eight packets separately in both jack orders took image A’s
[invalid-command branch](#can-the-cvi-or-sub-scaler-freeze-hold-ipp1)
without changing any monitored state. No device operation.

### Can the kernel quad or VSC wrapper start the independent writer?

**Neither wrapper issued submode 7 or 8.** C1 03.53.45 kernel
`10adace3603b` at `0x662be0 → 0x6584d8 → 0x654980` stored the
requested quad mode but sent only multi-window control
`0x40046152` at `0x65b9a4`. Inputs 1, 2 and 0 sent 4, 4 and 0.
This omits the second part of the [userspace request](#does-quad-mode-success-confirm-the-whole-request).

Separately, `vsc_set_sub_mode` at `0x66a618` checked the numeric
fields at `0x66a668–88`. With window 1 and a neutral initial state,
all 63 combinations of 0–6, 0–2 and 0–2 together yielded only
0, 1, 2, 5 and 6 on submode control `0x40046134`. The branch at
`0x66a8a8–0x66a90c` distinguishes the mirror choices. This was
numeric branch coverage, not a list of supported user requests.
The guest intercepted resource, picture and logging calls and
supplied successful replies. No HDMI activation.

### Does IPP1 close check picture end before clearing the pool?

**Neither tested close checked the end status.** We followed
submode off and source reset separately from the active three-window
writer (submode 8) in C1 03.53.45 image A `87f5f0cf1733`.
Both jack orders used counter 64, with PIC_END and the IPP1 end
interrupt status either both set or both clear. Within each command
the instruction and monitored register traces were identical.
None read `0xc90141f4`, `0xc9014654` or `0xc9014110`.

The close path masked new task starts at `0x89515`, changed
`0xc9014100` at `0xf290/0xf2e1`, then wrote bit 4 at `0x130bb`.
It recorded a time at `0x130c3`, using the simulated clock for
`0x21a04`. After the two register updates at `0xd116/0xd14a`
the pool base cleared at `0xba0e9` while the programmed IPP1 pair
remained. This covers eight firmware runs with modeled locks.
No hardware transaction completion follows from these stores.

### Can a late IPP1 end event identify a retired frame?

**The same untagged bit was posted in all three states.** In
C1 03.53.45 image A `87f5f0cf1733`, the optional log at
`0x204b0–0x204da` computes a time difference using `0x50362234`
and formats “IPP1 END”. With the fixture’s normal logging flags,
`0x20472` jumped directly to the post at `0x204dd–e2`. No address,
slot, session or timestamp accompanied bit 0x20.

We supplied the status through the aggregate interrupt handler
after disconnect, after the next configuration before allocation,
and after the writer resumed. In both jack orders the first two
states had zero pool base. All three posted 0x20. At the next
input start `0x792c2` cleared it before `0x792d2` waited. With
PIC_END supplied and no extra end interrupt, the task trace and
selected pair matched the corresponding no-event control in all
six comparisons. These 12 simulated cases establish how the code
handles a supplied event. They cannot establish whether a physical
late event occurs or whether writes have drained.

### Does the adapter send a picture update in quad mode?

**The saved adapter default sent no extra driver request.** On C1
03.53.45, [the HAL and adapter](#does-quad-mode-success-confirm-the-whole-request)
ran with the real picture getter, setter and change checks. The saved
V4L2 flag at `0x45cf34` was 1. For a changed layout,
`0x171226 → 0xef9f8 → 0xefa12–20` returned success before modifying
the cached pictures or calling the picture driver. The six default cases
sent only the two display requests used by the clean join. This step
supplies no extra MAIN or secondary reader command in that model.

In six controls with V4L2 disabled and an open picture descriptor,
the three changed layouts reached `0xefc36` with packet `0xc01`.
Only the mask (8) and layout changed in the 104-byte window 0 record.
The secondary mode remained zero. The other three skipped the setter.
See [LG O20](#what-does-lgs-public-o20-archive-show)
`include/pe_kapi.h:399–408,465,654,5282–5317`. Of the same 41
[saved binaries](#does-quad-mode-success-confirm-the-whole-request),
only the adapter named the V4L2 setter. The two direct references
at `0x121570/96` were debug controls. Runtime flag changes and the
effect of a legacy packet inside the kernel remain unknown.

### Can the layout getters confirm shutdown?

**Both returned zero after a failed submode stop.** On C1 03.53.45
kernel `10adace3603b`, 60 sequences covered user and kernel copies,
kernel setters, previous operation bit 8 clear or set, submodes 7 and 8,
and a failure at each of the four sends or none. Successful dispatch
through `resource_mgr_ioctl` sent exactly `0x0c [4]`, `0x5a [7 or 8]`,
`0x0c [0]`, `0x5a [0]`. No separate picture message appeared.

- `DE_REG_O20_SetMultiWin` wrote `g_QuadWin_O20` at `0x6840ec` only
  after send success. A rejected first stop left it set. The kernel
  wrapper stored the request at `0x65b974` **before** sending. Its
  getter queried source status at `0x65ba20 → 0x683370` but returned
  the wrapper's saved word at `0x65ba68–6c`. With direct requests it
  returned the initial zero even during successful setup.
- The submode getter read `g_win+0x24c` at `0x63e240`. In all three
  paths the resource manager recorded the requested submode before
  the send at `0x64a1ac`. On failure the call returned
  an error and the getter returned the **requested** value.

These are isolated kernel results with O20 callbacks, modeled records,
copies, logging, allocation, time and message returns. No getter here
acknowledges physical retirement.

### Can a later PiP request display the previous writer?

**It can program GSC1 with the old source still selected.** In
C1 03.53.45 image A `87f5f0cf1733`, we delivered successful messages
from the [kernel sequences](#can-the-layout-getters-confirm-shutdown)
after a clean submode 7 join. We treated a failed send as undelivered.
The final two getters read zero for all three shutdown sequences.

| Stop delivery | IPP1 luma stores in five input periods | Later PiP setup without a new source |
| --- | --- | --- |
| Both delivered | 0 | No reader post |
| First missed, submode cleared | 0 | No reader post |
| Last missed, only multi-window cleared | 5 | Slot 3 populated and GSC1 cycled three pairs |

The last case kept writing through two more periods. Sending a separate
source reset during that interval stopped new stores and prevented the
later reader post. All 12 branches in both HDMI orders matched the
control's MAIN address updates and display samples.

We deliberately allowed nine input periods after the two [PiP setup
commands](#does-releasing-the-secondary-scaler-restore-hdmi-1),
withholding the next source request. This demonstrates retained routing
under a delay. Actual service timing, visible pixels and buffer retirement
are unknown. Source reset alone cannot authorize an active trial.

### Can a previous address reach GSC1 after source selection?

**Yes under one tested schedule.** In C1 03.53.45 image A
`87f5f0cf1733` we resumed the [missed final stop](#can-a-later-pip-request-display-the-previous-writer)
in both HDMI orders. We sent the two PiP mode commands, then a different
modeled port index 2 to distinguish the new selection. The new selector
at `0xc9000400` changed to code 4 immediately. The current row at
`0x3fffcd30+0x64` retained its former code until the next input update.

- With zero, one or two old input periods before selection, IPP1
  programmed three luma addresses at `0xc901710c` before the first
  GSC1 luma store at `0xc9007c4c`.
- After three old periods, GSC1 programmed an old pool address **before**
  the first new IPP1 store. A source reset before PiP in the same
  schedule restored the three preceding writer stores.

All ten branches reused the old address set and kept the MAIN selector.
These are register writes with a particular 60 Hz input and 120 Hz
display phase. They do not identify frame content, completed transfers
or a safe delay. Close layout readback and fixed delays as cleanup tests.

### Does startup select distinct interrupt pulse sources?

**Yes for the two indices in image A.** The earlier [interrupt
replay](#does-the-firmware-enable-both-input-interrupts) supplied status
bits with a partially initialized guest. C1 03.53.45 image A
`87f5f0cf1733` has a startup call at `0x117d1a → 0xbd1fc` and
`0xbd3bd → 0xac318` before the sync call at `0xbd3cf`. Running the
initializer separately with four option patterns wrote `0x76543210`
at `0xc901400c` via `0xac43a`. That sets pulse indices 0 and 1 with
both group bits clear. The store at `0xac447` sets a different word,
`0xc901410c`, to `0x11110000`.

[LG O20](#what-does-lgs-public-o20-archive-show)
`chip/o20/de/de_ctr_reg_o20a0.h:2133–39,2158–59,2252–54,2293–95,4166–74`
names the relative IMX fields. Lines 3826–29 explain the same bit layout
in the HDR block. Interpreting the clear group bits as source pulses
S0 and S1 on IMX is an inference across blocks.

Adding the initializer between `0x892a0` and `0x89e8c` reproduced the
[clean join](#does-a-clean-writer-join-disturb-main) records exactly
in both HDMI orders. The pulse routing word stayed fixed. The sync
source indices were 0 and 2 during each join. Shutdown restored the
secondary mux's low byte to `0x43` and masked input 1. Both joins kept GSC1 empty.
The model still supplies the interrupts. This narrows the routing gap
without proving independent electrical signals or completed frames.

### Can HDMI setup override the independent sync selections?

**Neither modeled HDMI sequence set the overrides.** On C1 03.53.45
image A `87f5f0cf1733`, the entry pointer at file +0x44 selects
`0x73718`. We seeded both option words with ones and ran through the
clear loop ending at `0x73780`. The table at file `0x4eaf4` includes
`[0x3ffe3070,0x3ffff370)`. The loop cleared both words and preserved
markers immediately outside that range.

The two identified assignments belong to diagnostics. Table pointers
`0x17a06c/74` identify the VDO debug handler. Its store at
`0x6ab22–30 → 0x6ab50–56` updates bits 15–18 at `0x3fffe518+0x34`.
The random sync handler at table pointer `0x1645dc` stores the low
halfword at +0x48 via `0x5c8f2`. In 21 isolated controls after argument
parsing, a nonzero four-bit field or bit 0 of the halfword sent both
selectors to `0x43` via `0xe7a0–0xe7c2`. Otherwise the HDMI tags
selected 0 and `0x20` (mask `0x73`).

In separate [startup and join](#does-startup-select-distinct-interrupt-pulse-sources)
guests we monitored stores from MAIN selection through two joins and
stops per HDMI order. Neither touched the two fields. This covers the
sampled paths and startup fragments. It cannot exclude intervening
initialization or other callers on a running TV. No diagnostic command
was sent.

### Can the clean writer stay independent as the clocks drift?

**MAIN matched its control for a full relative phase cycle.** In
C1 03.53.45 image A `87f5f0cf1733`, HDMI 4 kept MAIN and HDMI 1
joined in submode 7. We supplied 1080p with independent clocks,
a 120 Hz display and the [corrected MAIN waits](#does-main-skip-every-other-input-pulse).
Each 17-second interval included a full cycle of drift between
60 Hz and 60000/1001 Hz. Timestamps were rounded to microseconds.

| HDMI 4 / HDMI 1 | Supplied secondary pulses | IPP1 luma stores | Matching MAIN samples |
| --- | ---: | ---: | ---: |
| 60 / 59.94 | 1,019 | 1,018 | 2,040 |
| 59.94 / 60 | 1,020 | 1,019 | 2,040 |

Each secondary start after the first programmed the next of three
addresses. Neither run programmed GSC1. Both kernel format messages
used nominal 60 Hz with clock words 148500 and 148352 supplied in the
receiver cache. The follow-up below uses the receiver loop's own
quantization. These checks cover ordering in the guest. The pulses,
CVI measurements and successful waits are modeled.

### Does a small clock change refresh both format messages?

**No replacement in either order.** On C1 kernel `10adace3603b`
we supplied the [receiver loop](#what-tells-the-receiver-about-a-new-rate-at-the-same-clock)
with two locked 1920 × 1080 inputs, totals 2200 × 1125 and unchanged
AVI VIC 16. The PHY clock counts supplied at `0x74e6b4` were 14835
and 14850. At scan 25 both window messages at `0x643988` reported
600 in the upper half of word 22. Word 23 distinguished 148350
from 148500.

Swapping the clocks at scan 38 updated each receiver's +0x100 word.
The stable counts stayed at 24 and +0x6c4 held the previous 59 or
60. None of the ten sampled polls from scan 38 through 70 sent a
replacement format. This isolates a locked clock change with fixed
metadata. It does not model a cable loss or a new format negotiation.

### Do the writers follow a clock change without a new format?

**The interrupt estimates changed independently of the cached format.**
Four C1 image A runs used the [receiver loop's format words](#does-a-small-clock-change-refresh-both-format-messages).
After the 60th start of each port we swapped the input periods between
60 Hz and 60000/1001 Hz. HDMI 4 stayed on MAIN and HDMI 1 used
submode 7. We sent no further format command.

At the first sample after both changes (1017.667 or 1033.367 ms),
the interrupt estimates at row +0x18 had switched to within 0.01 Hz
of the new rates. The CVI estimates at +0x0a switched between 60.00
and 59.95 only when we changed the two synthetic counters. Holding
the old counters produced identical timestamped MAIN and secondary
luma stores and MAIN display samples. MAIN used four addresses and
IPP1 three after the change. GSC1 received no new addresses. The
model supplies the interrupts and cannot establish signal lock.

### Which signal bits let HDMI 1 start writing?

**All three signal detections were necessary in the 1080p guest.**
[LG O20](#what-does-lgs-public-o20-archive-show)
`chip/o20/pe/reg/pe_cvi_reg_o20a0.h:550–601,785–87` lists data enable,
horizontal sync and vertical sync at +0xc8 bits 12–14. Bit 15 is
`source_valid`. With HDMI 4 on MAIN we tested all 16 combinations
on HDMI 1 in submode 7, twice. Only 7 and 15 in that nibble produced
a pool, seven IPP1 luma stores and three different addresses. The other
14 combinations per group produced none. All 32 cases reported 60 Hz
in both CVI estimates. MAIN luma stores matched and GSC1 stayed empty.
Image A checks bits 14, 13 and conditionally 12 at `0x151db–0x151f6`.

The two groups entered CVI initialization with the separate detector
enable (`sd_en`, +0xc0 bit 15) clear or set. The startup call
`0xbd3de → 0x819f4` set bits 26–27 at `0x81bec–0x81c25`. The HDMI
selector at `0xbc49–55` changed bit 23. Both preserved the supplied
enable. We **supplied** status and interrupts even in the disabled
control. This cannot tell us whether the TV initializes the detector
or generates those status values.

### Does the C1 driver enable CVI2 signal detection?

**Unknown.** No direct enable appeared in the sampled C1 paths.
In LG's O20 archive (`5a298d94dfe32b07`), the search for `sd_en`,
the four control addresses and CVI size detector control names found
only declarations in `chip/o20/de/de_cvi_reg_o20a0.h:410` and
`chip/o20/pe/reg/pe_cvi_reg_o20a0.h:550,568`.

The saved C1 kernel (`10adace3603b`) maps `0xc9000200` for `0x3f4`
bytes at `0x67f558–78` and `0xc9000400` for `0xf4` at
`0x825fac–c4`. Of 15 references to the two mapping pairs, eight
manage the mappings. Six in `DE_REG_O20_CviMap` read selectors,
update shadows or set the clock at +0x0c (`0x68149c–534`).
`PE_CSC_HW_O20_GetInputCsc` reads coefficients from +0x24
(`0x83b30c → 0x83b16c`). None sets CVI2 +0xc0.

The kernel search covered `0x630000–0x910000`, following ADRP,
ADD and immediate memory operands linearly to a symbol boundary
or 6,000 bytes. It does not resolve branches or register reuse.
In image A, literals for the table at `0x3ffe1fd8` or the CVI register
range led to five candidate word stores at +0xc0 within 440 instructions
or the first return or decode failure. All five are the [known
updates](#which-signal-bits-let-hdmi-1-start-writing). Indirect
initialization, other images and hardware reset values remain open.

### Does the second CVI table set the enable?

**No additional direct store found.** Image A at `0x17a530`
loads into `0x50357b14` with four pointers in descending CVI
order. Of 39 candidate references, nine name the CVI2 slot
`0x50357b18` directly. Three lead to writes at +0, +4 and +8
(`0xbdc6`, `0xbfc8`, `0xc1ae`). Five sample +0xc8
(`0x20350`, `0x204aa`, `0x79301`, `0x79b8a`, `0x7aaa8`).
The last, `0x81acb`, is in `0x819f4`. Applying the [same linear
search](#does-the-c1-driver-enable-cvi2-signal-detection) to all 39
found only that routine's four known +0xc0 stores. Stop searching
these two tables for a direct enable.

### Can HDMI 1 resume writing without another format message?

**Yes in the guest, even after the pool has gone quiet.** With
HDMI 4 on MAIN, keep HDMI 1 geometry, +0xc8 = `0x7000` and both
60 Hz pulse trains fixed. Change only CVI2 +0xc4 and +0xcc.
Image A reads the low half of +0xc4 first and consults +0xcc
only on zero (`0x14ead–0x14efe`, estimate at `0x14f3b`).
See [LG O20](#what-does-lgs-public-o20-archive-show)
`chip/o20/pe/reg/pe_cvi_reg_o20a0.h:580–609`.

| Supplied +0xc4 / +0xcc | Estimated Hz | IPP1 luma addresses programmed |
|---|---:|---:|
| 0 / 0 at join | 0.04 | None, no pool |
| 0 / 6,666,667 | 60 | Three |
| 0 / 0 after startup, twice | 0.04 | None, previous pool and address retained |
| Restore either working counter alone | 60 | Three, same pool |
| 0 / 13,333,333 | 30 | Three |
| 3,255 / 13,333,333 | 60 | Three |

The separate pulse estimate stayed within 0.01 Hz of 60. MAIN used
four luma addresses in every interval. GSC1 stayed empty. No new
format, source or layout message was required to resume. Absent
address updates do not establish that the last buffer is safe to reuse.
Physical timing, DMA activity and recovery remain unknown.

### Can a temporary stall look like a closed writer?

**Yes.** After [counter loss](#can-hdmi-1-resume-writing-without-another-format-message)
image A cleared bits 20 and 23 at `0xc9014100` via `0xf290/0xf2e1`.
The same word stayed at `0xffff` through all five command sequences
while timing was absent. The subsequent close did not repeat those
two stores. Restoring +0xc4 to 3,255 gave different results.

| Commands during gap | Interrupt mask bit 1 | Selector low byte | Pool | Luma stores after recovery |
|---|---:|---:|---|---:|
| None or layout off alone | 0 | 0x20 | Retained | 8 |
| Layout and submode off, source reset alone, or layout off and source reset | 1 | 0x43 | Cleared | 0 |

The mask at `0xc9014014` and selector at `0xc901402c` changed
at `0x89515` and `0xe861`. All five retained the same programmed
pair during the gap. MAIN luma traces matched and GSC1 received no
new luma address. These are **guest state differences**, without
a hardware completion or drain indication. They cannot authorize
buffer release.

### Does the debug getter expose the writer mask?

**No.** In the C1 kernel `DE_IO_GetDebug` passes 48 bytes to
`DE_HAL_GetDebug` at `0x645f60` or `0x646000`. The latter returns
zero immediately (`0x64d580–84`). Three payloads each through the
modeled user copy, resume and internal paths all returned success
with identical input and output. The general status printer also
calls `DE_IO_Resume(1)` at `0x637b00` and `0x637488`, so skip
that printer under the [passive rules](../safety.md#standing-read-only-permission).
Its system status selector 4 reads the [decoder banks](#do-normal-gps-starts-change-the-input-record-source)
at `0x2161cf0` (`0x6831d0–0x683248`).

In image A the sampled mask and selector loads via `0x50357924`
were in sync control, interrupt dispatch or mask setup. The direct
mask read at `0x89a17` feeds the aggregate interrupt mask at
`0x89a35`. No diagnostic report was identified. The scan used
up to 55 linear instructions per literal and stopped at returns,
unconditional jumps or decode failures. Register reuse can add
false matches, as at `0x200c8` which uses the adjacent bank.

### Can kernel error reporting identify a stalled HDMI 1 writer?

**The CVI error check sampled MAIN.** C1 image A supplied three
equal-length runs with HDMI 4 on MAIN. Continuing, losing the HDMI 1
counters and full stop all gave the same two firmware words at
`0xc9012228/2c` (`0x7e757/5f`). The upper half of `0xc900d8fc`
at `0x1981e` instead gave mute reasons `0x0d`, `0x86` and `0x2bc`.

The C1 kernel mapped the words at `0x67f71c–48`, `0x67f7a0`.
The O20 getters at `0x6801a8` and `0x680178` returned the two
firmware words and the selected mute half respectively. With
picture enhancement ready and the O20 callback modeled,
`vsc_check_cvi_err` (`0x66cb0c–48`) either skipped the call or
asked for window 0. None of the three runs reported an error.
Moving reason `0x86` to the low half as a control triggered a CVI
error on the enabled branch. The separate window 1 notification
path at `0x666e18–5c` skips the callback for all three nonzero
reasons. No on-device status query.

### Can the full mute and firmware readings confirm a stop?

**No.** During a [timing gap](#can-a-temporary-stall-look-like-a-closed-writer)
we sent layout off and varied delivery of submode off, source
reset and zero geometry independently. In all four cases with
zero geometry the complete sequence of 16 stores to the [three
status words](#can-kernel-error-reporting-identify-a-stalled-hdmi-1-writer)
matched, including mute reason `0x2bc`. The time of each store
was outside the comparison. When neither submode off nor reset
arrived the pool survived and IPP1 issued eight luma stores to
three addresses on recovery. The other three cleared the pool
and issued none.

Without a geometry clear, layout off alone and layout off with
source reset also produced identical sequences, this time with
reason `0x86`. Only the first resumed. These eight simulations
rule out a shutdown decision based on those readings, even if a
client could obtain every update. Physical cleanup remains unknown.

### Does source sync deliver an IPP1 frame?

**The built-in callback records time.** In C1 kernel
`10adace3603b`, `de_sync_init` registers `_srcsync_call`
for “srcsync” at `0x64bab8–c8` and `test_src_sync` at
`0x64bb10–24`. The latter was the sole direct B or BL to
`de_srcsync_register` below `0xd00000`. The symbol is exported.
This check does not cover indirect calls or modules.

We replayed both registrations and invoked
`VIDEO_CPU_SRCSYNC_Tasklet` (`0x652300`) six times with modeled
clock, string comparison and logging. Dispatch through `0x64b730`
reached `0x64b648`. Each run stored two timestamps and a callback
counter outside the stack. With logging enabled we also saw the
16 and 17 tick intervals. There was no frame address or completed
slot. We supplied the tasklet calls, so the physical pulse source
and timing remain unknown.

### What does the MCU DMA notification acknowledge?

**It wakes the sender waiting on the command channel.** With
interrupt bit 28 supplied, the C1 kernel at `0x651ec0 → 0x6520d0`
requested clear 3 and scheduled `Video_DMA_tasklet` at `0x187e8d0`.
A zero interrupt scheduled nothing. We ran its handler separately.
`VIDEO_CPU_DMA_FROM_MCU` at `0x650d70–a0` cleared
`de_wakeup_send2mcu_timeout` at `0x2151f18` and woke
`wqAckFrMCU_0` at `0x187e748`. The same queue and flag are used
by `VIDEO_CPU_Send2MCU` at `0x64fd6c–80`, `0x64fdd8–0x64fe08`
and `0x64fe68–74`.

The guest supplied interrupt status, clear, tasklet availability,
scheduling and wake. Nothing in that wake identifies an IPP1 frame,
command number or hardware drain. When the firmware signals relative
to command execution remains unknown.

### Does the MCU acknowledge a stop after processing it?

**It signals before validation.** C1 image A's loop at
`0x7be44–83` calls `0x116bb8` via `0x7be56–59` when bit 31
of `0xc9026088` is clear. The image maps `0x50357a54` to
`0xc9026000`, also mapped in the kernel at `0x67f48c–a0`.
We replayed the kernel packet builder at `0x64f708–0x64f7c8`,
intercepted queue insertion, then supplied each packet separately
to that listener with input bit 21 set.

| Order in the listener | Observation |
|---|---|
| `0x116bfd–0x116c0a` | Copy the packet from `0xc9026100`, clear its first word and check for zero. |
| `0x116c1b` | Set [bit 28](#what-does-the-mcu-dma-notification-acknowledge) at `0xc9026008`. Pool, start mask and programmed pair still matched the active writer. |
| `0x116c4c/57` | Validate then dispatch the command. |
| `0x89515 → 0x130bb → 0xba0e9` | Submode off or source reset masked starts and cleared the pool. Layout off alone did neither. |
| `0x116c5a → 0x116b91` | Dispatcher returned, then the listener copied the command into history. |

All 12 runs covered both HDMI orders, submodes 7 and 8 and
commands 0x5a, 0x52 and 0x0c. None returned a separate reply.
The model supplies byte copies and lock behavior. The order of
firmware instructions gives no guarantee of interrupt delivery time,
command acceptance, writer completion or buffer safety.

### Can a window reply follow a stop already in progress?

**Yes, in two successive calls to the listener.** For both jack
orders we put a window 1 request (0x69) into the input mailbox
at the [first acknowledgment store](#does-the-mcu-acknowledge-a-stop-after-processing-it).
Image A still dispatched the original command from its copy at
`0x50361ee4` and recorded it in history. The second packet remained
intact in the mailbox when the first call returned. We then supplied
the next input interrupt without an intervening display or writer task.

This time we ran the reply packer at `0xb6e6d → 0x116aa4`.
It wrote the 32-byte payload to `0xc9026184`, the header
`0x02020020` to `0xc9026180` and set bit 21 at `0x116b19`.
After submode off and source reset the pool was clear. After layout
off alone it was still allocated. All six replies matched the active
window control byte for byte. Sequential processing is possible,
but the reply carries no prior command result or frame identifier.
Arrival ordering, scheduling and an empty reply slot were supplied.

### How does the kernel select a queued window reply?

**In arrival order.** Two valid window replies from image A went
through the C1 receive tasklet at `0x650a80`, queue insertion at
`0x650b2c → 0x64f5d0` and the wake at `0x650b10`.
`DE_KIPC_GetData` compared the byte count at `0x6505ec–f4`
and copied the result at `0x650604`. The queue reader advanced
one slot at `0x64fa18–28`. With a 32-byte destination seeded for
window 1, the four supplied sequences [1], [0,1], [1,0] and [1,1]
returned those same IDs in order, all with success. Each simulated
one-tick wait expired before the queue read.

This checks the lower receive path with copies, locking, allocation
and waits modeled. It assumes queued replies and does not establish
whether overlapping requests occur on the C1. Even the [correct
window reply](#can-a-window-reply-follow-a-stop-already-in-progress)
does not certify shutdown. Leave this getter closed.

### What if the stop arrives inside the IPP1 picture wait?

**A final address update can follow the stop in the model.** We
delivered a [packet](#does-the-mcu-acknowledge-a-stop-after-processing-it)
on a separate guest stack at the inner wait `0x792d2`, after the
writer had begun a cycle. This differs from [a queued start](#sub0-buffer-use-and-close)
that has yet to run. The inner wait requested flag 0x10 with a
timeout argument of 10. We supplied no matching event.

In 16 cases with submode off or source reset, the listener cleared the
pool at `0xba0e9` and returned. The resumed task then set **both**
address pairs to the descriptor default `0x60000000` via
`0x11ea3/0x11f83` and `0x11e45/0x11e4f`. Subsequent supplied
starts produced no more luma stores through step 255. In 16 controls
with layout off alone or no command, rotation continued. Both HDMI
orders, submodes 7 and 8, and PIC_END clear and set gave the same
distinction. GSC1 stayed empty. This test imposed the order. The
stores do not establish that the hardware used those addresses.

### Can the scheduler select the command loop inside the wait?

**Yes under the supplied ready states.** Image A registers
IPP1 at priority 13 and LOOP at 1 (`0x739ad–ca`, `0x73af0–b0d`,
`0x11885c–6c`). We replaced the [inner wait](#what-if-the-stop-arrives-inside-the-ipp1-picture-wait)
stub with `0x73b24 → 0x21dd8`. At the sampled cycle, argument
10 and the clock constant at `0x7387f–8b` gave 7,920,000 counter
ticks. With flag 0x10 absent, IPP1 joined the event wait list
at `0x2216e`. The scheduler selected the highest remaining ready
priority at `0x2204a–5b`. When LOOP was the only other ready task
it was selected. A ready priority 12 task took precedence. With
0x10 already set, the wait returned without a switch.

For both HDMI orders and submodes 7 and 8 we ran six controls each.
For a queued stop on the selected loop, we executed `0x7be44`
through the listener return, then invoked the recorded timeout
callback (`0x21bf0 → 0x221c0`). IPP1 became ready again with
`0xffff0018`. Its next luma store still used the default after
submode off or source reset. We modeled ready lists, processor
state, counter, arithmetic helpers, context switches and timeout
delivery. The experiment establishes a possible choice under those
conditions. Actual task readiness, elapsed time and DMA are unknown.

### Can a complete window reply precede the last IPP1 writes?

**Yes under the [modeled wait schedule](#can-the-scheduler-select-the-command-loop-inside-the-wait).**
For both HDMI orders and submodes 7 and 8 we supplied the next
window request on the first acknowledgment. The command loop ran
through `0x7be7a–83`, including maintenance at `0x117cc0` and
`0xbd83c`, and handled the next packet. In all 12 cases image A
posted the window reply at `0x116b19` before the timeout callback.

After submode off or source reset the resumed IPP1 task programmed
four default address words and zeroed the adjacent words at
`0xc9017108/7408/71a8/74a8`. The start mask remained set.
Layout off alone retained the pool and issued the next normal
pair. All three commands produced the same window reply per mode
and jack order. This assumes another input ready on the next loop,
an empty reply slot and both passes before timeout. It establishes
firmware store ordering in the guest. Host receipt time, physical
transfer and completion remain unknown.

**Follow-up resolved offline, 2026-12-25.** The
[initialized event-group control](#does-the-next-input-start-wake-the-waiting-writer)
now wakes IPP1. The earlier scratch result came from incomplete modeled
event state. The original stage 294 receipt remains unchanged.

### Does the next input start wake the waiting writer?

**Yes in the corrected running control.** C1 image A
`87f5f0cf1733` initializes IPP1's event group at
`0x738a4–ae → 0x118274` with allowed bits `0xfffff` and options
zero. Stage 293 supplied a wait list and flags but left that allowed-bit
mask zero. The real post at `0x21a74–7e` masks incoming bits before
storing them. The firmware scheduler also enables scheduling at
`0x118aa8`. The new replay supplies that state and retains the two
ready tasks from stage 293.

The first input starts the writer and consumes 0x10 at its outer wait.
At the inner wait, the guest selects LOOP. A second supplied 16,667 µs
input interval runs the complete aggregate interrupt entry
`0x214bc–0x21918`, including time update and scheduler exit. Bit 1
reaches `0x20304 → 0x1f938`, posts 0x10 at `0x20312` and makes
IPP1 ready through `0x21ac1 → 0x221c0`. The resumed wait returns
success and the writer advances its pair before the timeout.

Twenty cases cover both jack orders and submodes 7 and 8. Leaving the
allowed-bit mask zero reproduces the missed wake. A separate end event
posts 0x20 but cannot satisfy this 0x10 wait. A 4,000 µs interval fails
the rate filter at `0x2030a`; 4,001 µs passes. Unwoken controls use
the recorded timer callback and return `0xffff0018`.

The replay models cycle counts, arithmetic helpers, interrupt
acknowledgment, PS, ready queues, task switches and timer delivery. It
runs neither pixel transfers nor physical clocks. The mask correction
resolves the scratch discrepancy without establishing TV behavior.

### Can a stop prevent the write already waiting for an input?

**Neither tested stop guarantees it.** With the corrected running
control, we deliver submode off or secondary source reset on LOOP
inside IPP1's inner wait. Both mask new starts and clear the pool.
The following supplied input no longer posts 0x10. The timeout still
makes IPP1 ready. With PIC_END set, or PIC_END clear and the sampled
counter zero, the resumed task programs all four address words to
`0x60000000` at `0x11ea3/0x11f83/0x11e45/0x11e4f`.
With PIC_END clear and counter 64, it skips those stores.

The 60 cases cover both jack orders, submodes 7 and 8, three status
controls and five commands, including no command, layout off, both
stops and window freeze. Layout off matches the running control.
Freeze delivered during the wait also permits that iteration's address
update. The next iteration applies freeze at `0x1758d` and skips
writing at `0x9dfa`. This extends the earlier freeze check to a
request arriving during a wait. It supplies no protected frame handoff.

These are modeled register stores and scheduling choices. Actual DMA,
completion and safe pool reuse remain unknown. Keep writer shutdown
**unsafe_to_test**. A fixed delay, stop acknowledgment or quiet register
sample cannot close the lifetime gap.

### Does the corrected control still allow a reply before the last stores?

**Yes in all 12 supplied schedules.** The initialized running control
now includes stage 294's second window packet and full reply packer.
Both jack orders and submodes 7 and 8 run layout off, submode off and
source reset. On the first acknowledgment store we supply window 1
request 0x69. LOOP processes both packets before the next supplied input
interrupt. The reply header `0x02020020`, eight payload words and
notification at `0x116b19` precede all four later address stores.

After either stop the corrected input handler supplies no wake. The
modeled timeout resumes IPP1 and the four stores use `0x60000000`.
Layout off retains the normal wake and next pool pair. All three commands
produce the same window reply for each mode and jack order. This integrates
the earlier reply experiment with the repaired control. Mailbox arrival,
an empty reply slot, command-loop availability and the two-pass ordering
remain supplied. No host receipt time, physical transfer or drain follows.

### Can a secondary frame-delay readback establish a hold?

**No in the traced C1 path.** Kernel `10adace3603b`
`vsc_set_frame_delay` stores the per-window request at
`0x66b1dc–e8` before dispatch. Its getter reads that cache at
`0x66b190–94`. A shared delay at `0x214c444`, compared at
`0x649e9c–a8` and stored at `0x649ef0`, suppresses another
request with the same value.

Eight kernel sequences covered modeled chip revisions 0x24af/0x24b0,
MAIN or SUB first, and delays 1/2. Both readbacks matched the request,
while only the first sent the blank/delay/unblank packets. Image A
rejects window 1 at `0xb64a6–a8 → 0xb6538`. The accepted MAIN path
loads `0x3fffca88` at `0xb64cc`. Sixteen firmware branches plus
four no-command controls left all seven sampled IPP1 pairs equal to
the rotating control. A SUB request followed by the same MAIN request
can therefore produce matching readbacks without an accepted SUB hold.

The guest supplied initial host state, transport, waits, timing and
interrupts. Dispatch stopped at its return before error handling.
No physical frame or lifetime guarantee follows from these readbacks.

### Do the system and source status getters confirm completion?

**No completion contract in these callbacks.** In kernel
`10adace3603b`, `DE_REG_O20_GetSystemStatus`
(`0x682ff8–0x683190`) reads cached host fields or returns zero for
its selectors 0–6. `DE_REG_O20_GetSourceStatus` selectors 0–3
(`0x683190–0x6833fc`) read source metadata. Selector 4 follows one
of four CVI pointers at `0x2161cf0`, reading offsets +4, +8 and
+0x10 to derive detection and timing fields (`0x6831d0–244`).
It carries no completed slot or frame-release token.

Thirty offline cases cover those selectors with two host seeds and
all four supplied CVI banks. Every data read and write was checked.
The callbacks wrote only their output and stack. This does not trace
the cached fields' producers or prove live getter admission.
`DE_IO_GetSharedMem` is excluded as passive evidence. Its selectors
1 and 3 call `DE_HAL_SetVTM` and `DE_HAL_SetGeneralCapturePath`
at `0x64b2d8/0x64b2f0`. A getter name does not authorize either
operation. No TV access or frame acquisition occurred.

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

### Can the TV Enhancer inset leave MAIN free?

**No active HDMI 1 client survived with MAIN free in the OLED55C14LB
03.53.45 display replay, 2026-12-25.** The [inset helper](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/app/system/pip.sh#L88-L123)
reuses the HDMI context, selects port 3 and supplies a 1920×1080 crop
and output rectangle. It polls signal without sending fresh video data.
We used the [Starfish display fixture](#does-releasing-main-suppress-sub0)
with one client, initially on MAIN, and no secondary role change.

The original SUB0 request omitted [`outputMode`](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/app/system/pip.sh#L120).
Adding `DISPLAY` to match all five fields in the ordinary same-app order
left every recorded reply, AV request and display state unchanged. The
handler read `context`, `source`, `sourcePort`, `sink` and `attribute`.
The replay omitted layer stacking and audio routing.

| Delivered to video output | HDMI 1 result |
|---|---|
| Attach SUB0, set the window by context, unblank SUB0 | Both sinks stayed connected. The client pointed to SUB0. Cached 1080p60 dimensions left SUB0 waiting for video data with mute mask 2. |
| Deliver 60 Hz again, 50 Hz instead, or the first valid format after attachment | SUB0 cleared its mask and requested unmute. MAIN remained connected even when only SUB0 received the first format. |
| Disconnect the original MAIN by sink and context | MAIN cleared. SUB0 still named HDMI 1 but the client became inactive. A clear mask became 1 and requested mute. Pending mask 2 became 3. Later metadata reduced 3 to 1. |
| HDMI 4 connects on MAIN port 0, receives 60 Hz, then disconnects | After the original disconnect, SUB0 kept mask 1 or 3. Direct replacement of occupied MAIN also deactivated the client but left mask 0 or 2. Neither exit reactivated HDMI 1. |

Even after MAIN disconnected, a [corner change](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/app/system/pip.sh#L137-L141)
reached the SUB0 window callback and updated the cached rectangle.
[Stage 221](#does-the-receiver-losing-main-still-report-fresh-timing)
emitted the matching MAIN disconnect before release and peer connect.
[Stage 223](#does-video-output-reuse-the-old-window-on-sub0) imposed
that delivery order. Actual service processing order remains unknown.

With fresh 50 Hz data on SUB0, delaying HDMI 1's original disconnect
until just after HDMI 4 connected returned error 69 (`Not connected client`).
It sent no AV request and left HDMI 4 active on MAIN. After HDMI 4 exited,
HDMI 1 was inactive with SUB0 mask 0, as in direct replacement. Processing
the disconnect first left mask 1. Giving both contexts one app ID changed
neither result. The display replay did not simulate app lifecycle events.

The [offline checks](../build.md#c1-shared-hdmi-context) measured
display flags, callbacks and AV requests only. They establish no scaler
grant, effective unmute, layer order or moving picture. The separate
VDEC control stopped at provider connect for both modeled responses to
the outgoing `Rgb444` setting. Decoder replacement remains untested.

### Which target gets the mute when HDMI 1 leaves MAIN?

**SUB0, offline on OLED55C14LB firmware 03.53.45.** The [AV manager](#can-the-same-video-mute-caller-control-both-panes-independently)
replaced HDMI 1's single video mute target from scaler 0 to 1 without a
driver write. With fresh 50 Hz data before departure, the original MAIN
disconnect requested SUB0 mute before removing the target. With cached
data alone, the mute request was already in effect in the model.
The direct replacement control omitted that
disconnect and kept the target. HDMI 4's exit changed only its own target.

The [ten cases](../build.md#c1-shared-hdmi-context) delivered the saved
requests in order with registered contexts and one modeled caller.
The host treated assignment of identical `scaler` strings as a no-op.
These simulated video controls leave speaker volume untouched. They
establish no actual delivery, live picture, secondary role or grant release.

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

### Does the same app get MAIN back when the second player leaves?

**Yes in the simulated allocator, conditional on delivery.** On 2026-12-25
both [same-app variants](#which-child-receives-foreground) matched the saved
OLED55C14LB 03.53.45 fixture through HDMI 4 taking MAIN[0] at distinct
activity ticks (35000, 40000, 50000, 60000). We then supplied only HDMI 4's
presentation release, before the foreground controls. Both scaler rows
were empty. The server published one `resourcesStatus_video` offer for
MAIN[0] to HDMI 1. Both synthetic receiver allocations stayed unchanged.

The [queue fixture](#does-the-queue-close-hdmi-1-or-give-it-main-back)
first supplied the policy reply and release. A second pass checked the
child's actual reply and release against those inputs, then forwarded
the server's offer. The child requested one MAIN scaler. The harness
forwarded activity at the unchanged final tick and submitted that request.
Only then did the queue grant HDMI 1 MAIN[0] again with no waiter.
This matched the ungrouped `later` outcome despite different clocks.
We stopped at server `acquireComplete`. The child fixture intercepts
acquisition before completion delivery. No reconnect, SUB role, pixels
or restoration were verified.

**Separate saved observations.** In the [November 18 capture](#does-the-stock-hdmi-caller-supply-a-registered-parent),
the video child linked to the VDEC requester asked for MAIN_SCALER at
623/628. Completion messages at 650/651 preceded MAIN connect 653/661.
The projection retained neither grant indices nor releases. In the mixed
SMP/NDL log (`5877ce431de7`), B's presentation was empty at lines 4063/4071
and A held MAIN again at 4090/4096. Neither record shows that stopping
a decoder or Twitch stream triggers an offer to HDMI.

**Reproduce offline** under ignored `build/phase-2/`. Run `python -B order.py`
and `python -B compare.py 0 distinct` in `c1-presentation-order-20261225-001/`,
then `python -B delivery.py 0 distinct` in `c1-presentation-delivery-20261225-001/`.
Repeat both flagged commands with `1`. SHA-256 prefixes for the runners
in order are `e08a5a9a94c6`, `12174802fea0`, `a049fbc5150d`. Saved
`order.json` is `815f0179a43d`. The two directories' `status0.json` and
`status1.json` pairs are `99be2e52506a` / `942a6ebdde34` and
`73597876cc35` / `6dc870807ca1`. Receipts include source hashes.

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

### Physical HDMI at managed load

**Closed for the saved material, 2026-12-21.** On LG OLED55C14LB
03.53.45, no reviewed app caller passed a selectable physical HDMI port
to a managed load that created its own secondary picture. This static
check starts before the [earlier proxy replay](#where-the-player-chooses-its-source).
Whether the C1 can show two physical inputs remains **unknown**.

**What the load actually reads.** In `libplayerAPIs.so.1` (SHA-256 prefix
`0b0f665415e6`), follow `Load` through `LoadCommon` at
`0x442d8 → 0x44272 → 0x4421c`. Both normal load (`0x43e84`) and preload
(`0x43c64`) call `parseLoadMessage`. The parser reads `mediaTransportType`
at `0x40df2` and `option.avSink.videoSink.type` at `0x416ac`.
`sub_video` selects role 4 at `0x42a46–0x42a5c`.

Two fields looked like possible input selectors. Neither supplied the
physical jack on this path.

| Field | First use and destination |
|---|---|
| `option.mediaFormat.sourceAttribute` | Read as a string and saved at +0x1bc (`0x4144c–0x41484`). The display request copies it as `sourceAttribute` (`0x44ebc–0x44ed8`). |
| `sourcePort` | Written by `setRenderReady` alongside `VDEC` from the decoder port at +0x160 (`0x44cc4–0x44cfe`). The other two writes are for `AMIXER` and `ADEC` (`0x44a9e–0x44ad8`, `0x44da8–0x44de0`). |

**Caller check.** Screened 124 distinct loose ARM32 executables and
shared objects under `build/phase-1` and `build/phase-2` (excluding G4)
for Starfish, NDL and uMedia load imports and input/sink strings. Followed
the browser's direct Thumb calls through the import table and branch stubs.

- In `libcbe.so` (`2eb542f9011c`), the two Starfish callers build
  `DIRECTMEDIA-ES-PLAYER` (`0x8d0e18–0x8d0e3a`, load `0x8d1934`) and
  `BUFFERSTREAM` (`0x8d1aa6–0x8d1ab6`, load `0x8d2986`). The three
  uMedia calls are camera (`0x3289c8a`), [ordinary media](#file-sink-at-first-load)
  (`0x32a2d3e`) and HbbTV (`0x32bfa10`). The [physical port](#can-javascript-select-the-hdmi-sink)
  goes to the separate external player. The [native connector](#what-does-the-native-callers-fixed-port-5-select)
  still selects literal 5.
- The installed 202608 SDK exposes payloads in `StarfishMediaAPIs.h:48–49`
  and `uMediaClient.h:373–376`. `dto_types.h:165–170` classifies
  `HDMI_INPUT` and `VHDMIRX` as video resources. The NDL load takes
  audio/video format data (`NDL_directmedia_v2.h:75`,
  `NDL_directmedia_types.h:190–203`). Compare the [NDL caller](../../native/phase1-ndl/directmedia.c#L18-L23)
  and [secondary load](../../native/phase1/smp-session.h#L74-L94).

**OSE comparison only.** The pinned [camera calls](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/media_client/uMediaClient.cpp#L1065-L1145)
target an existing media ID and specify a file destination for recording or
snapshots. The [`videoFrame` event](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/server/uMediaserver.cpp#L838)
reports validity and media ID. The [client callback](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/media_client/uMediaClient.cpp#L559-L560)
receives no buffer, and [recording stop](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/pipeline/Pipeline.cpp#L1780-L1803)
queues or sends a command without a completion callback. These interfaces
establish neither a physical HDMI selector for the C1 camera load above
nor ownership of a completed frame with bounded cleanup on client loss.

This leaves indirect or uncollected callers open. The missing
[pipeline executable](#file-sink-at-first-load) alone supplies no caller.
Stop before any new replay, prototype or TV work. Reopen for a real
call site that passes a physical port into that same managed presentation.

Host checks passed with `npm run lint`, `npm test` (rerun with Git for
Windows AWK available) and `git diff --check`. No build or TV access.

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
starts the same dispatcher [before SDL](../../native/phase2-hdmi-sub0/main.cpp#L168)
and [joins it after SDL quits](../../native/phase2-hdmi-sub0/main.cpp#L298).
The worker owns the GLib context, LS2 send, reply and cancellation.
It publishes a copied reply to the main thread. The one-second reply
deadline allows up to 100 ms more for worker completion. A failed join
exits before unregister. The reader has one request slot and [only calls
getStatus](../../native/phase2-hdmi-sub0/main.cpp#L332). The 28-second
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
that same app. Keep the existing public [display handle](../../native/phase2-hdmi-sub0/main.cpp#L159)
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

**Bounds and limits.** The [application](../../native/phase2-hdmi-sub0/main.cpp#L270-L283)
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

**OSE comparison.** In [com.webos.media, release](https://www.webosose.org/docs/reference/ls2-api/com-webos-media/#release),
an unmanaged pipeline tells the server it has already stopped using the
resources. [com.webos.service.videooutput, disconnect](https://www.webosose.org/docs/reference/ls2-api/com-webos-service-videooutput/#disconnect)
reports whether the sink operation succeeded. Neither reply guarantees
that all SUB0 reads finished before reassignment. LG [does not guarantee
OSE API compatibility with retail TVs](https://www.webosose.org/docs/reference/).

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

**Unsafe to test on TV.** On unresolved presentation, [exit 85](../../native/phase2-hdmi-sub0/main.cpp#L320-L328)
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
[display handle](../../native/phase2-hdmi-sub0/main.cpp#L159) and a private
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

* **Display.** The [public app name](../../native/phase2-hdmi-sub0/main.cpp#L159)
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

### Can a system service protect SUB0?

**No verified holder on OLED55C14LB 03.53.45, 2026-12-21.** The completed
[provider lookup](../device-tests/c1-journal.md#video-sink-provider-lookup)
found only known candidates. The registered legacy name ends in
`legacybroadcast.videosink`. The exact `com.webos.service.videosinkmanager`
name matched neither the filtered registration files nor the running list.
The lookup found no file at `/usr/sbin/videosinkmanager` or under
`/usr/lib/` for `libmedia_display_controller.so.1`, `libmdc_client.so.1`
or `libmdc_content_provider.so.1`. This closes the checked names and
paths. It cannot exclude a differently named or embedded provider.

**Could an existing resource indirectly block SUB?** The saved C1
`libresource_mgr` (`241500b9b1ad`) tests for `MUTUALLY_EXCLUSIVE` at
`0x18db0–0x18dd0` and reads the nested list at `0x18f02`. Acquire calls
`allocated_mutexes` at `0x16632` via `0xe374` (slot `0x4bd6c`).
Compare the pinned [group parser](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/resource_manager/ResourceManager.cpp#L86-L113)
and [conflict check](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/resource_manager/ResourceManager.cpp#L284-L304).
The saved `build/phase-1/firmware-inspection/umediaserver_resource_config.txt`
(`50609323ba9e`, lines 18–318) has 50 individual resources and no
such group. SUB (284–286) and VT_CAPTURE (308–310) are independent
entries. That file gives no basis for treating the display service's
capture grant as a lock on the three SUB units. No runtime policy change.

**Receiver ownership, verified offline.** The saved TV resource manager
(`tvrm.elf`, SHA-256 prefix `82b6ef471b79`) acquired HDMI 1 video, purpose
32. A separate media client with the same synthetic app ID held all
three SUB units in `media-server.elf` (`1f3a45553139`). MAIN remained free.
We entered `API_RM_NotifyClientDisconnection` at `0x4f714`.

| Reported peer loss | TVRM release sent to media | Separate inset holding |
|---|---|---|
| Unrelated name | None | SUB indices 2, 1, 0 |
| Matching HDMI peer | `HDMI_INPUT[0]` and `VHDMIRX[0]` | SUB indices 2, 1, 0 |

On match at `0x4f75e`, release ran through `0x4f7b6 → 0x4c6e8 → 0x3a5dc`
before the final-release check at `0x4c498 → 0x4c42c`. The bridge passed
the packet to the saved server at `0x584a8`. We stopped at the receiver
unregister import in `0x39b08` with its row empty. TVRM had no scaler
grant to protect here. The guest modeled transport and peer loss.
No display was simulated. Loss of the inset holder itself remains
[a separate failure](#does-reassignment-wait-for-display-cleanup).

**Why TVRM cannot confirm removal from its SUB flag.** Its subscriber
references `/private/isConnectedToUms` and `/private/getSinkInfo` at
`0x4037a/0x404ce`. The sink update handler at `0x6e640` reads
`sinkInfoList`, `sinkType`, `context` and `status`. Replaying the SUB
branch from `0x6e870` with modeled string comparisons gave the following
values at offset `+0x8c` before context assignment at `+0x90`.

| Supplied status | Connected byte |
|---|---|
| `logical` | 1 |
| `physical` | 1 |
| Synthetic unmatched string | 0 |

The SUB getter at `0x27044–0x27052` uses that byte to decide whether to
copy the context. A zero cannot identify a completed hardware teardown.
These are branch inputs only. The provider's actual status transitions
and whether it owns any units remain unknown.

**Other leads closed for these inputs.** The saved DVB and ATSC backends
(`aca6401ce435`, `7d6ed117b10a`) return immediately from
`videosinkmanager_releaseSubScaler` at `0x68f2d0/0x4d9440`. Their
disconnect and connection-state functions just return zero at
`0x68f2a8/0x68f2b0` and `0x4d9418/0x4d9420`. The stock QML wrappers
(`hdmi-discovery-20261111/route-{3,4}.qml:7`) name the service as a
destination. Neither wrappers nor [permission entries](../device-tests/c1-journal.md#live-tuner-and-secondary-output-read-only-checks)
identify its provider.

The pinned OSE server [unregisters the pipeline first](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/server/uMediaserver.cpp#L138-L142).
Its [pre-release loop](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/resource_manager/ResourceManager.cpp#L460-L467)
only [calls back for IDs containing DISP](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/resource_manager/ResourceManager.cpp#L1048-L1060).
That excludes `SUB_SCALER`. The [connector](https://github.com/webosose/umediaserver/blob/af89f8ac3355027a90d7b299a78fb6fab9b6ffca/src/media_display_controller/VideooutputConnector.cpp#L219-L236)
clears bookkeeping without waiting for physical removal. This is a source
comparison only. Neither the saved C1 server nor `libresource_mgr`
(`241500b9b1ad`) lists `libmedia_display_controller` as a dependency.

**Reproduction.** In private `build/phase-2/c1-sub0-services-20261221-001/`,
`python -B owner.py --record` created `owner.json` (`ed3ee8dc433e`).
`python -B owner.py` (`5950b8b0654e`) reproduced it byte for byte.
`python -B sink.py` (`bb18b72df31c`) passed all three status cases.
Hashes are SHA-256 prefixes. Neither replay contacts the TV.

#### Does the window callback report removal?

**No verified removal signal. Close this candidate.** On OLED55C14LB
03.53.45, the two saved processor images posted changes to the MAIN
rectangle without a close. Only a supplied window 1 record selected SUB0
in the host replay. Actual SUB0 event production remains unknown.

In the saved C1 `videooutput.elf` (`e3f86a398e68`),
`getApplyDoneWindowRegion` reads `context` and `subscribe` at
`0x33c9a/0x33cf6`. The sender at `0x4e42c` reads `wId`, `delayTime`
and `displayOutput` at `0x4e4b8/0x4e4f0/0x4e53a`. It references
`MAIN` and `SUB0` at `0x4e740/0x4e8a4` and builds a reply with
context, delay and output at `0x4e7e6–0x4e834`.

In `val-starfish.elf` (`344afde92a52`), callback registration and
dispatch reference event `0x982922` at `0x1d400–0x1d41a` and
`0x1cd64–0x1cd6c`. The handler checks the window ID at `0x1c7d6`
and builds the delay and rectangle fields at `0x1c83a–0x1c8d8`.

In `kernel.Image` (`10adace3603b`), `vsc_update_win_thread` at
`0x6647a0` takes the zero return from `0x64bb68(4)` to the read at
`0x664880–0x664890`. Request `0x8014610e` selects `DE_IO_GetVideoDelay`
at `0x640994 → 0x6412d0 → 0x647660` (name at `0x136f580`).
On success the thread copies 11 bytes into the event and calls the
installed callback at `0x664894–0x6648c0`.

**Processor comparison, 2026-12-21.** In [images A and B](#sub0-buffer-use-and-close)
the GSC0 code compares four 16-bit rectangle fields at
`0x469e → 0x1d150` and `0x402c → 0x1cf30`. A difference returns zero.
Both writers store that zero as the window ID along with the new
rectangle and delay, then set bit 20 (`0x46ce–0x46eb`, `0x4055–0x4077`).
The replay entered after pointer validation with a synthetic previous
ID of 1. No close or display read was required in these slices.

| Input to the offline comparison | Both images | Host routing with modeled wake |
|---|---|---|
| Same rectangle | No write to the signal register | No event supplied |
| Resize, move or zero rectangle | Bit 20 set, ID 0 | MAIN in all three cases |
| Supplied ID 1 control | Processor bypassed | SUB0 |
| Failed record mapping | Processor bypassed | Zero payload, MAIN |
| No wake | Processor bypassed | Four waits, no callback |

**Wake and delivery.** Bit 20 at `0x651edc` selects the queued work
at `0x651ef4–0x651f18 → 0x652260`. Its callback slot `0x187ea70`
points to `0x650c90`, which clears `0x215210c` and wakes the queue at
`0x187e7c0`. The thread tests that flag at `0x6515a4`. For modeled revision
0x24b0 the kernel selects row 4 at `0x64bd98–0x64bdd0` and installs
`0x6845e8` at `0x64c050`. The delay getter at `0x64e058` dispatches there.
It copies a 16-byte mapped record. On mapping failure it returned −5
at `0x68465c`. The internal caller had zeroed the temporary record and
returned success at `0x647734–0x64774c`. Even a zero rectangle is
ambiguous. VAL checks the window ID at `0x1c7d6`. Videooutput selects
MAIN for zero and SUB0 for one at `0x4e728–0x4e744/0x4e89a–0x4e8aa`.

**Limits and reproduction.** The guest modeled record mapping, interrupt
delivery, scheduling and the parsed ID between VAL and videooutput.
The host consumed the processor results through a synthetic record.
Only the GSC0 sites paired the bit mask and register pointer literals
within 32 bytes in this screen. Other instruction sequences and a
different SUB writer remain possible. No physical buffer activity,
TV subscription or on-device driver call was tested. Nothing ties this
event to the last read of a specific owner's buffers.

In private `build/phase-2/c1-sub0-window-event-20261221-001/`,
`python -B window.py --record` saved `events.json` (SHA-256 prefix
`59765332158f`). `python -B window.py` (`3cf17991e7f2`) reproduced it
byte for byte. Eight processor cases and six host cases passed.

### Can two holders protect SUB0?

**No for the tested split, OLED55C14LB 03.53.45, 2026-12-21.**
The [previous child](#video-child-ownership-on-parent-loss) held the whole
grant. This time two independent media peers held one and two units.
The [offline runs](../build.md#direct-cleanup-checks) used separate
registrations and subscriptions without a parent link. Both obtained
their units via `tryAcquire` before the simulated HDMI 1 connection.

| Holder lost with SUB0 active | Another client waiting for three | Smaller request in a separate run |
|---|---|---|
| Holder of index 2 | Stayed queued | Received index 2 |
| Holder of indices 1 and 0 | Stayed queued | Received indices 1 and 0 |
| Sole three-unit holder with `reserved:true` in registration | Received all three | Not tested |

In all five runs the original display context and lower video layer
remained connected. The survivor kept its units. A one-unit request
exists in the [saved player](#which-registration-needs-the-grant).
Partial reuse breaks exclusive ownership even though no waiter attempted
to display a picture.

The guest passed registration to `media-server.elf` (`1f3a45553139`)
at `0x54f64`, subscription to `0x3110c`, holder requests to `0x576c0`
and the waiter to `0x562b8`. A matching [private peer loss](#does-reassignment-wait-for-display-cleanup)
reached pool release at `0x12680`. We checked queue depth, allocation
rows and outgoing completions before any display cleanup. MAIN stayed
idle. The guest modeled transport, peers and scheduling. Supplying the
reservation field establishes no special admission or retention contract.
No claim about physical reads, display takeover or actual TV ordering.

### Native cleanup time budget

**Host verified, 2026-12-21.** The old 14-second work deadline left
eight seconds before the alarm. One in-flight display exchange can take
1.1 seconds including worker settlement. [Ordered cleanup](../../native/phase2-hdmi-sub0/session.cpp#L224-L280)
can need another six display exchanges and seven 500 ms media exchanges
(three ownership checks, release, empty row, unregister and absence).
That totals 11.2 seconds before local overhead.

The [lab](../../native/phase2-hdmi-sub0/main.cpp#L113-L119) now starts
its ten-second work clock before arming the same 22-second alarm. Late
startup can shorten the observation. In the [timed host comparison](../build.md#direct-cleanup-checks),
the old process reached media removal at 21.840 s and died before the
absence check. The new one confirmed absence at 18.501 s and closed at
18.506 s with exit 26 (cancelled). This covers responsive services only.
Blocking calls, process death and [physical buffer retirement](#sub0-buffer-use-and-close)
remain outside that result. **Unsafe to test on TV.**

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

#### Can the C1 reuse G4 HDMI cleanup?

**No verified cleanup guarantee to reuse, 2026-12-21.** The [G4
OLED77G4WUA 03.11.20 comparison](prior-art.md#retail-g4-comparison)
continued from the close request. [Separate offline replays](../build.md#g4-hdmi-cleanup)
tested the watcher, video sink, resource release and loss callback.
No live G4 or C1 run. We did not observe a single session across those
processes or establish when the hardware stopped reading.

**What the controller acknowledges.** In `libmultiviewclient`
(`0f371c8ea2d8`), a matching `OnMultiviewCloseRequested` at
`0x14686–0x146be` selects watcher slot +0x34. In `libav-connector`
(`8da8f83352d6`), entry `0x5058c → 0x2e674 → 0x2e4a4` schedules
an idle callback at `0x2e600 → 0x1e8dc`. With that callback held
pending, the client returned to `0x146c0` and called `AckEvent` at
`0x14236`. Its `ackProcess` payload identifies the event, processing
state, app and watcher role (`0xe128–0xe406`). The guest stopped at
the call. No message was sent.

The G4 controller (`2b9b904115d4`) checks both client lists at
`0x10ab0 → 0x10c76 → 0x10c7e/0x10cec` and sets its flag at `0x10d02`.
The watcher check at `0x45f04` returned false for one pending watcher
and true after explicit removal at `0x45ddc`. Automatic removal on
crash is unknown. This check covers current membership.

**HDMI close.** The G4 service monitor's disconnect handler in
`utp-atsc` (`6f1a2bcb2a9e`) calls `closeBroadcast` at `0x16af3a`.
Its external branch calls `TVExternalManager::close` at `0x16b03c`
and builds a close request with a pipeline ID (`0x272868–0x272a1e`).
The following links are static, conditional on delivery and object type.

| Saved G4 component and SHA-256 prefix | Shutdown path |
|---|---|
| `extinput-integration` · `ec5745f5d7eb` | HDMI close reads the pipeline ID at `0x5bbb4`, calls `_close` at `0x5bd36` and dispatches slot +0x28 at `0x5b504` before service removal at `0x5b56a`. |
| `libextinput-service` · `70ff932a26c0` and `libgibb-pipeline` · `8007c9f309dc` | HDMI watcher entry `0xbda9c` selects release. Its unload call at `0x8a1bc` reaches GIBB `0x14070 → 0x13a96`. WatchPipeline entry `0xbd004` selects `0x5f22c`. Controller dispatch at `0x5f42a` with HDMI entry `0xbce54` reaches unload and `doStop` at `0x57438`. |
| `libelement-base` · `a7c565f6a56b` and `libelement-video-sink` · `d85348af8d11` | When plug-in stop runs, slot +0x1c at `0x12174` and sink entry `0x1ebcc` select `0x6ee4`. The sink builds a MAIN label at `0x6ff0`. The release test below supplies SUB0 separately. |

**Three boundaries tested.**

1. **Stop return.** The sink requests render-ready false at `0x7058–0x705a`
   through `libav-proxy` (`557358160368`, `0x5dc2`) and connector
   `0x26f68`. With initialized status supplied, the connector queued
   `0x24408` at `0x21b8a` and the proxy returned 1. Without it, the
   proxy returned 1008 and queued nothing. Sink stop returned zero in both.
2. **Release request.** For one modeled connected video entry, slot
   `0x50178` at `0x23550` called `VideoConnector::_disconnect`. The
   modeled display send at `0x17f70` took both the failure and success
   branches (`0x17fac/0x17fc4`). The caller continued at `0x23552`
   without testing that return. Both reached `ResourceManagerClient::release`
   at `0x23714` with the supplied SUB_SCALER[0]. An empty list skipped
   release at `0x236f8`. Actual grant transfer remains unknown.
3. **Resource client loss.** G4 `umediaserver` (`d58de0b4e81f`) registers
   a watcher at `0x54d94–0x54dae`. Entering its callback at
   `0x1a558 → 0x1a40c → 0x1a434` selected `libresource_mgr`
   (`dd9d2334e09c`) slot `0x54820`. Unregister called reset at
   `0x1fe48`. With a synthetic connection and no dependents, a nonempty
   list reached pool release at `0x1c938` without display dispatch.
   The empty control branched away at `0x1c92c`. The guest stopped
   before pool mutation. Losing the foreground app alone need not lose
   the resource client.

**C1 decision.** G4's connector depends on `libmultiviewclient.so.1`.
The C1 03.53.45 connector (`c7cffeb1437f`) has no such dependency or
Multi View dynamic symbols. The [C1 controller lookup](#can-the-compositor-or-multi-view-assign-sub0-before-playback)
also found no matching registration at the checked path. The shared
[sink stop pattern](#does-gibb-stop-the-sink-it-loaded) already exists
on C1. Neither path establishes physical removal or protects all three
units [through client loss](#does-reassignment-wait-for-display-cleanup).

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

#### Can GSC1 confirm the last SUB0 read?

**Unknown on OLED55C14LB 03.53.45, 2026-12-21.** The saved firmware
programs the [SUB buffer addresses](#sub0-buffer-use-and-close) on the
GSC1 path. None of the three observations below proves that all reads
have finished and the reader cannot issue another one. The [21 offline
cases](../build.md#sub0-reader-checks) used simulated state. No TV access.

**Luma and chroma.** In [LG's O20 archive](#what-does-lgs-public-o20-archive-show),
`chip/o20/pe/reg/pe_gsc_reg_o20a0.h:446–466,1079–1099`
(`d87a3b6ae841`) names bit 0 of `0xc90075a4` and `0xc90077a4`
`reg_mif_rd_on_g1`. We seeded both bits high before setup and masked
the GSC1 end interrupt. Image A preserved them through setup at
`0x8391c–0x83927`, `0x83bd9–0x83bf5`, `0x83a2f–0x83a43`,
`0x84232–0x84244` and `0x84496–0x844a8`. Neither control was read or
written during any tested close sequence and following display pass.

| Image A with both read bits seeded | SUB slot 3 | OSC1 gate bits 4 and 5 |
|---|---|---|
| Close delivered | Empty | Both set |
| Both close messages omitted | Occupied | Both clear |
| Close delivered, gate suppressed in guest | Empty | Both clear |
| Both omitted, gate requested in guest | Occupied | Both set |

The last two rows isolate the override branches at `0x80fc2–0x80fd7`
using guest-only bit 8 at `0x3fffe518 + 0x2c/+0x28`. All rows retained
the same plane addresses and control values `0x80000021/0x80000039`.
These results describe software writes. They do not model hardware
latching, power domains or actual transfers.

**GSC1 END.** Image A/B handlers at `0x20b38/0x20684` copy status
back to `0xc9007010` before testing bit 12 and its mask. The conditional
log is at `0x20bfb/0x20747`. With logging disabled and the mode flag
clear, the unmasked event only wrote back the status. With the mode
flag set at `0x50362210/0x503564ac`, the same interrupt called
`0x154b8/0x15a1c`. Both wrote new addresses to `0xc9007c4c`,
`0xc9007e4c` and `0xc9007e8c` at `0x155b4–0x155ca/0x15b18–0x15b2e`.
A second supplied interrupt selected a different pair. This mode is a
counterexample to treating END alone as permanent retirement. Its use
during actual HDMI playback is unknown.

**GSC1 bus traffic.** Kernel `10adace3603b` selects the O20 table for
chip family 0x24 at `0xa288ec–0xa28994 → 0xa29e38 → 0xa29b80`.
The GSC1 entry at `0x1025aa8` has six nonzero read-counter addresses
across M0, M1 and M2. See `core/lgbus/lgbus_hw.h:66–78,128–130`
(`a056d0eb41a3`) for original and dummy traffic. With both included,
the formatter uses four times the original value plus the dummy value
per channel (`0xa29454–0xa29538`, `0xa2966c–0xa296b8`).

| Supplied values on each channel | Displayed read value |
|---|---|
| Original 0 or 24,999, dummy 0 | 0.0 |
| Original 25,000, dummy 0 | 0.1 |
| Original 24,999, dummy 4 | 0.1 |
| Original 0, dummy 100,000 | 0.1 |
| Failed counter mappings | 0.0 |

The mapping helper returned −5 at `0x5fd7c0–0x5fd7d0`. The formatter
used the zeroed output anyway. An inactive monitor reported invalid
status without sampling. The live path can wait for an interrupt
(`0xa29878 → 0xa292e0–0xa292f8 → 0xa296cc`). Leave it untouched.

The public raw data type in `include/lgbus_kapi.h:122–141`
(`77cdbca901a3`) names bandwidth, requests and latency. It supplies
no per-buffer completion identity. The saved O20 operation table ends
with a return-only procedure at `0x1d35c18 → 0xa29ae8`. Header declarations
alone establish no working passive counter interface. A positive sample
can flag traffic on that bus client. Even exact zero over a quiet interval
cannot establish that earlier requests have completed or that the old
buffers cannot be selected again.

#### Does a frame buffer flush retire SUB0?

**No usable acknowledgment found on OLED55C14LB 03.53.45, 2026-12-21.**
Physical completion remains unknown. The following checks used saved
files and a [private offline replay](../build.md#sub0-flush-replay).

**Hardware scope.** In [LG's O20 archive](#what-does-lgs-public-o20-archive-show),
`chip/o20/de/de_ctr_reg_o20a0.h:441–450,4022` (`56f9e1c3f61f`) assigns
both `SUB_BUS_AXI_FLUSH` done bits to CVD MD and VD. The register
belongs to CVC. `chip/o20/de/de_reg_def_o20.h:53,57,64` (`470f9572fd43`)
places CVC and GSC at separate offsets. Neither bit identifies GSC1.
Separately, the GSC1 manual reset branch in saved kernel `10adace3603b`
issues a store and returns zero without testing completion (image A
`0x5b201 → 0x5b1f1 → 0x5b255`, B `0x57bb5 → 0x57ba5 → 0x57c09`).
Static inspection only. No reset performed.

**Firmware scope.** We invoked `PQE_FBUF_Flush` directly for record 11,
bank 1 in the [SUB0 model](#sub0-buffer-use-and-close). This does
not establish that HDMI close calls it. Image A used its active
descriptor. Image B used its own initial RAM with A's descriptor
copied in and the flag seeded to zero. Both returned zero with no
hardware register reads or writes. Both changed the counters at
`+0xc/+0x10` from 12/12 to 1/1 and retained all three address pairs.

| Saved image | Entry and identifying log reference | Flag store and return | Flag before → after |
|---|---|---|---|
| A | `0x1b290`, `0x1b388` | `0x1b3b4`, `0x1b3e4` | 1 → 1 |
| B | `0x1b1a0`, `0x1b298` | `0x1b2c4`, `0x1b2f4` | 0 → 1 |

Image A already set the flag during initialization at `0xba200–0xba208`.
With no further inputs, we flushed before the next interrupt, with
input work queued, and after the task ran. In each case six display
passes retained the last address words without rewriting them. With
input continuing, the first two updates produced no address writes.
The second display pass of update three programmed old pair 1, then
updates four and five reached pairs 2 and 0 at `0x12d7e/0x12d8e/0x12d9b`.
These writes establish address reuse in the guest. Neither schedule
observes physical requests or their replies.

#### Do we have a GSC1 transaction trace?

**No qualifying evidence found for OLED55C14LB 03.53.45, 2026-12-21.**
Physical completion remains unknown. No TV access. Close the search
on these inputs until a [different trace or O20 specification](../device-tests/current-plan.md#sub0-reader-shutdown)
can show both a stop covering queued work and completion of earlier reads.

**Saved records.** The [offline audit](../build.md#sub0-trace-audit)
checked 2,892 files for trace formats, read address and response
labels, bus names and completion events. Only the kernel symbol index
matched both address and response patterns. It lists names and offsets.
The three other bus matches were C++ constructor names ending in
`SettingsC1Ev`. This search cannot exclude an unlabelled binary format.

**Kernel events.** In saved kernel `10adace3603b`, all 665 pointers in
`[0x14701d0, 0x1471698)` resolved to the expected tracepoint names.
The 1,334 ftrace registrations in `[0x1793df8, 0x17967a8)` overlap
that set. Neither table identified a GSC1 stop or transaction event.

| Candidate | What the saved kernel establishes |
|---|---|
| `fence_signaled` at pointer slot `0x1470e48` | No direct branch to `fence_init` at `0x41f5f0`. Nine direct branches to the signal helpers at `0x41f710/0x41f898` came from generic fence and reservation code. No verified GSC1 producer or release guarantee. This check excludes indirect calls and separate modules. |
| `vb2_buf_done` at pointer slot `0x1470f78` | VT and GPS stop routines pass state 7 at `0x66eb0c → 0x66eb18` and `0x672f9c → 0x672fa8`. Both 6 and 7 reach the same tracepoint check at `0x55714c–0x557164 → 0x557208 → 0x557230–0x557240` for an active buffer. [LG's archive](#what-does-lgs-public-o20-archive-show) names 6 DONE and 7 ERROR in `include/media/videobuf2-core.h:192–200` (`7655008a792f`). Neither `include/trace/events/vb2.h:15–20,42` nor `v4l2.h:184–198,243` identifies the last GSC1 read. |
| GSC1 memory protection (MPRO) | `drivers/lg_kdriver/chip/o20/lgbus/lgbus_o20_mpro.h:17–46,63–88` (`f59706c84a42`) identifies port 28 relative to CORE and protected ranges. The O20 table entry at `0x1d35df8 + 28 × 0x78` points to `GSC1` at `0x1412af8`. Its interrupt handler branches at `0xa2a724 → 0xa2a840` to a read violation report (`0x1412698`). This can identify a faulting address. It supplies no account of successful read replies. |

#### Can the kernel own SUB0 until reuse is safe?

**No guarantee in the two paths tested.** [Offline replay](../build.md#c1-sub0-ownership-replay)
on saved OLED55C14LB 03.53.45 code, 2026-12-21. We tested file release
and firmware close separately. The second test supplied the full close
sequence explicitly. App loss reaching either path remains unknown.

**File lifetime.** Kernel `10adace3603b` routes VSC open and release
through slots `0x1880b70/78` to `0x667db0/0x665ae8`. For modeled minor
31, open saved the handle at `0x667ea8` and marked window 1 open at
`0x668008`. As a positive control, `vsc_set_input` at `0x669fb8`
submitted one HDMI 1 request `[1,6,1,3,3]` at `0x66a0c0 → 0x6407a0`
and stored the descriptor at `0x66a0cc–0x66a0e4`.

Release stopped any modeled workers at `0x665b64/0x665bc4/0x665c04`,
freed private state, cleared the handle at `0x665c50` and entered
generic release at `0x665ca4 → 0x547358`. The final
`0x665cc4 → 0x669f88 → 0x669fac` cleared only the open word of the
window record, leaving `[0,3,3,1]`. No second source request or
confirmed GSC1 wait appeared with zero workers, three workers or three
workers plus black bar history. MAIN returned `[0,3,3,0]`. The guest
modeled a single file, an existing driver thread, allocation, worker
stops, signaling, event helpers and successful request transport.
Actual worker execution and service shutdown were outside this test.
File close cannot establish that [reassignment waits](#does-reassignment-wait-for-display-cleanup).

**Separate buffers for the next session.** The [earlier synthetic pool](#sub0-buffer-use-and-close)
let us observe descriptor and display selection. Its input address
check at `0x11b94–0x11bbf` skipped the writer stores. This time image A
initialized its own layout at `0xba5b4`, including record 11 via
`0xba6f9 → 0xba33c` and `0xba6fc → 0xba430`. The resulting bounds
were `0x60000000–0xb6200000`. These are guest defaults. The installed
layout is unknown.

We closed on each of the three display selections, then reopened
once with no display service between input updates and once with two
display passes after close and after each update. Slot 3 cleared in
all six cases. In the serviced cases the window went dark before reopen.
The first input update restored all three old descriptors at `0x1b778`.
Across the first three updates, `0x9e7c → 0x948c → 0x11ad0` programmed
both copies of each pair at `0x11ea3/0x11f83/0x11e45/0x11e4f`.

| Last GSC1 luma / chroma selection before close | First matching IPP1 update after reopen |
|---|---|
| `0xa1390000 / 0x62790000` | 1 |
| `0xa1515000 / 0x62853000` | 2 |
| `0xa169a000 / 0x62916000` | 3 |

The display address words still held the old selection at each match.
All three continuous playback controls also matched. This rules out
automatic separation of the two sessions' addresses in this model.
It tells us nothing about whether a physical read was in flight at
the match. No DMA, physical timing or TV behavior was measured.

#### Can SUB0 have a permanent exclusive pool?

**Candidate for process-independent reservation. Exclusive SUB0 ownership
remains unverified.** Saved OLED55C14LB 03.53.45 kernel and image A,
2026-12-21. The [private replay](../build.md#c1-sub0-pool-replay) follows
boot reservation and firmware allocation. It sends no close, reopen or
client-loss event. The [earlier lifetime result](#can-the-kernel-own-sub0-until-reuse-is-safe)
already covers close.

**Kernel lifetime.** Kernel `10adace3603b` lists `gMemCfgO20` at
`0x187cab0`. Entries 1 and 2 are `DE_FRM_M0/M1`, with sizes
`0xd600000/0xd200000`. The platform descriptor rows at
`0x186d1c0/0x186d500` associate them with `DE_FRM1_cma/DE_FRM2_cma`
and type `0x4e434d41`. `BASE_PLT_Init` at `0x5ff308` calls
`BASE_PLT_Setup_3_0_GB_ADV` and `BASE_DEVMEM_InitDevMem`. Its
`0x5ff3e8 → 0x5ff41c → 0x5ff64c` branch registers each region
with type 1 at `0x5ff658 → hma_pool_register_type`. On successful
registration it asks for the entire region at `0x5ff684 → hma_alloc`,
aligned to 4096. There is no app or scaler-client identity on this path.

With the saved configuration, the boot guest produced
`0x62200000 + 0xd600000` and `0xab000000 + 0xd200000`, with zero
layout errors. The test modeled chip revision `0x2400`, string
comparison, logging and successful HMA calls. A failed registration
skipped that region's allocation. A failed allocation also reached
the end of this reservation loop. Successful reservation on the
running TV is unknown.

We passed the kernel-generated memory tag to image A's layout
initializer. `_set_tag_info` copies the frame region pairs at
`0x67dfa0–0x67dfc4` into tag offsets `0x18–0x24`, then copies the
tag at `0x67e1b8/0x67e1cc`. The replay populated the configuration
pointers directly and modeled memory copies and an unavailable
optional HMA pool lookup. It executed neither firmware download nor
register mapping. The independent firmware-default layout served as
the second case.

**Ownership inside the region.** Image A's record table at
`0x3ffe2714` uses 24-byte rows. Initialization at
`0xba33c/0xba430` lays out records 6, 11 and 12 within the larger
regions. Its names table labels them `M0_CAP`, `M1_CAP` and `S0_CAP`.
The existing SUB0 fixture reaches record 11 bank 1. Its name alone
does not identify a physical window or establish exclusive ownership.

After that fixture allocated three pairs, we called
`PQE_FBUF_AllocPrew` at `0x1b8b0` with guest-only selector changes.
The existing record 11 bank 1 descriptors stayed allocated throughout.

| Second allocation | Firmware result in both layouts |
|---|---|
| Selector 1, bank 0 | `0x1b9ab–0x1b9e3` selected record 11's range. `0x1bfdd → 0x1b3e8` returned success and placed the original SUB0 pair in bank 0 too. |
| Selector 0, bank 0, both tested expansion bits clear | Record 6 used a different pair. |
| Selector 0, bank 0, descriptor +0x10 set to 0x200 or 0x400 | `0x1c1b4–0x1c1bf → 0x1b920–0x1b949` expanded record 6 into the original SUB0 ranges. The accepted first pair used those same bases with the planes exchanged. |

All eight calls returned success and preserved the original SUB0
descriptors. The default SUB0 first pair was
`0xa1390000/0x62790000`. With the generated kernel tag it became
`0xad790000/0x64990000`. This is allocator evidence for shared
addresses. We did not program a second physical input, measure
simultaneous DMA or establish that a stock host can reach these
selector combinations. The meanings and runtime guards for the
expansion bits remain unknown.

**Decision.** A whole-region reservation could survive app loss while
its internal firmware users still share addresses. The saved code
supplies no verified app-owned reservation that excludes those users
after scaler-client loss. An enforced exclusion covering both banks
and expansion paths would be needed to qualify permanent ownership.
Allocating an app buffer or keeping an application running does not
supply that evidence. Keep the physical HDMI trial parked.

#### Does firmware block a new SUB0 owner after client loss?

**No effective block in the tested handoff.** Offline on saved
OLED55C14LB 03.53.45 code, 2026-12-22. A distinct waiting client
obtained the old addresses through the ordinary source command path
in the model. This extends the [occupied connection](#does-sub0-reject-an-occupied-connection)
past its previous stop. It uses no direct allocator calls or changes to
firmware selectors. [Private replay and hashes](../build.md#c1-sub0-handoff-replay).

**Service and driver.** We modeled [media loss first](#does-reassignment-wait-for-display-cleanup).
The waiter held all three units while the old display client was still
connected. In `videooutput.elf` (`e3f86a398e68`) the occupied path at
`0x702d0` continued through the connected flag clear at `0x65330`,
provider disconnect at `0x65344`, connect at `0x6fdea` and assignment
at `0x6ff30`. The new context received plane 45 in all three cases.
MAIN stayed vacant with no watched writes.

The kernel guest submitted reset `0x52 [1,0,1,0,0]`, a zero region
`0x68 [1,0,0,0,0,0,0,0]`, then `0x52 [1,6,1,p,p]` for port 0
(HDMI 4) or 3 (HDMI 1). In two cases we returned −1 for the reset
send at `0x6490b4` and omitted that command from firmware delivery.
The zero region succeeded and [replaced the error](#sub0-source-and-reset-at-the-processor-mailbox)
at `0x64927c–0x649280`. The third case delivered all three commands
for HDMI 4. The mode and window helpers retained the service fixture's
stubs. This tests the captured command subset.

**Firmware.** We fed the resulting commands to a separate image A
guest (`87f5f0cf1733`) with HDMI 1 active on SUB0. We started at each
of the three last GSC1 selections. No display pass, new video data,
unblank or new geometry was supplied between handoff and the next
three IPP1 updates. Modeled input timing remained available.

| Commands delivered | State before the first update | Input address programming |
|---|---|---|
| Zero region only, control | Slot 3, descriptors and picture count remained intact | Continued the previous rotation from counts 12, 13 or 14 |
| Zero region then HDMI 1 or HDMI 4 | Old slot 3 pointer and descriptor count survived. Opening reset the picture count to zero | Restarted at the first old pair, then used the second and third |
| Reset, zero region, HDMI 4 | Reset cleared slot 3 and the descriptor count | Same restart on the old three pairs |

The source handler at `0xb9eda → 0xb75c4` reached
`0xb7c4b → 0xbcf5c`. The store at `0xbcfa6` cleared the picture
count. With reset absent the close routine at `0xbcb60` never ran.
The task reached `0x9e30 → 0x1b8b0 → 0x1bfdd → 0x1b3e8` and
programmed both copies of each pair at
`0x11ea3/0x11f83/0x11e45/0x11e4f`. The three GSC1 address words
remained unchanged. The two later starting positions distinguish the
restart from ordinary rotation.

**Decision.** The next connection cannot guarantee address protection
after loss. Even a successful reset did not separate the buffer sets.
The replay supplies an ordering and a transport outcome. It does not
establish what the installed firmware runs, whether another receiver
was producing pixels or whether old DMA reads were still outstanding.
There is no evidence of a physical collision. This result is limited to
the tested path and leaves [reader shutdown](../device-tests/current-plan.md#sub0-reader-shutdown)
and independent resource protection required.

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

**2026-12-24 update.** A [connected move in the paired guest](#can-a-connected-hdmi-child-move-off-main-before-its-peer-starts)
now verifies logical MAIN release with a supplied local command.
The missing sender below still prevents app use.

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

#### Can InputCommon assign a secondary HDMI role at launch?

**Verified in saved code, OLED55C14LB 03.53.45.** The stock client selects
the physical port. Neither launch form registers a secondary HDMI role
before the window callback or supplies one to the [open or switch request](#does-the-stock-hdmi-caller-supply-a-registered-parent).
The [two C1 reads](../device-tests/c1-journal.md#inputcommon-launch-handler)
collected source only. The inventory SHA-256 prefixes are `83129c0fc1e2`
for the bindings and `4a3e2b583d27` for the handler.

**Launch order.** In `build/phase-2/hdmi-discovery-20261111/`, InputCommon's
`main.qml` (`qml-0.txt:48–63,210–211`) delegates to `MainView.qml`
(`policy-7.txt:53–71,83–108,618–619`). The latter selects the app ID,
including an optional nested `changeRunningAppId`, then dispatches either
`parameters` or the direct object to the same handler. It requests window
registration next. The callback passes only the window ID to
`displayVideo.openFirstLaunch`. In the binding capture, `Model/GlobalVars.qml`
maps the app ID to HDMI 1–4 (8–18) and directly creates `DisplayVideoModel`
and `LaunchParamDelegator` (29, 33).

**What the handler controls.** `Model/LaunchParamDelegator.qml:136–238`
handles startup settings and dispatches by command ID. The Miracast
overlay (223–230, 678–685) has its own component. The separate app
registration callback (82–84, 395–410) checks live-menu PiP inside the
TV channel branch (431–449). Guide mute is also TV-only (741–750).
A non-TV input can request a channel by number (183–184, 466–467 and
331–332). That request supplies no placement. Restart from active standby
calls `startVideo` without a role argument (764–766).

Both `launchApp` branches (232–234, 687–689) queue parameters in the
display model. A five-second timer clears any pending payload
(`route-5.qml:1308–1311,1359–1366`). On HDMI, the model requests the port
switch (1323–1328, 495–497) before passing any queued launch to the foreground
app model (1331–1333). This establishes local call order only. The reply
and first scaler timing remain unknown. The switch carries only the
pipeline and port (`route-1.qml:163–168`). The model reads
`globalVars.launchParam` for channel selection and the TV banner
(`route-5.qml:693–698,1341–1346`). The existing-context connect wrappers
specify `MAIN` (`route-3.qml:21–23`, `route-4.qml:29–32`).

**G4 comparison only, OLED77G4WUA 03.11.20.** Quick Settings maps Dual PC
Monitor to side-by-side plus `usageType` in the controller's `launchMode`
request (`MultiViewInterfaces/Interfaces.qml:168–177` and
`AppServices.qml:24–28`). The saved `com.webos.app.multiviewsettings/main.js`
(SHA-256 prefix `c08c9d50171f`, zero-based byte offsets 716739 and 717114)
pairs each app ID with its list position for `launchApps` (705704).
G4 InputCommon queues an app launch (`DeepLinkHandler.qml:441–444`).
It sends the external start request, then dispatches the queued launch
without waiting for the reply (`DisplayInterfaces.qml:449–459,724–739`).
`SystemInfoInterfaces.qml:372–396` reads controller status and flags live PiP
only for its own secondary slot in PiP App View. It assigns no HDMI role.
The [controller's first role assignment](prior-art.md#retail-g4-comparison)
depends on timing. Its [descriptor was absent at the checked C1 path](../device-tests/c1-journal.md#c1-compositor-and-multi-view-controller--read-only-lookup).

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

##### Can the older ACB selector reach the C1 HDMI player?

**No implementation identified in the checked paths, 2026-12-25.**
The [SDK declarations and stub](prior-art.md#public-sources-for-the-comparison) include external input
and a MAIN/SUB setter. The [build target](https://github.com/webosbrew/webos-userland/blob/00a5f8721e15d5c10030b99b2f3e73e0c527bcce/CMakeLists.txt#L34-L36)
names `AcbAPI` with major version 1. Its [setter](https://github.com/webosbrew/webos-userland/blob/00a5f8721e15d5c10030b99b2f3e73e0c527bcce/src/AcbAPI.lds#L23)
resolves to `dummy`. The [C1 lookup](../device-tests/c1-journal.md#app-switching-library-lookup)
checked `libAcb*.so*` and `libAppSwitch*.so*` with case variants in
`/usr/lib`, `/lib`, `/bsp/usr/lib`, `/bsp/lib` and `/usr/local/lib`.
Only the first two directories passed the read and search checks.

On the saved 03.53.45 files, all five ELF dependency tables together
contained 46 needed entries and 979 imports. None named AcbAPI,
libacb or appswitching. The HDMI video sink imported the proxy's
`setWindowId` and `setRenderReady`. The proxy imported the connector's
`setSink`. These checks leave static linking, dynamic lookup and other
files unknown. The SDK name alone gives us no managed C1 route.

| C1 file | SHA-256 prefix | REA dependency evidence prefix |
|---|---|---|
| AV connector | `c7cffeb1437f` | `ev_294337746972` |
| AV proxy | `bcbd9740e258` | `ev_895500c69e61` |
| External-input service library | `7e497c76c377` | `ev_8f13c5154276` |
| External-input integration | `4caec3536b68` | `ev_c69c52cf54bb` |
| Video sink | `61fcee10303e` | `ev_18f0c56a3a35` |

##### What writes the HDMI video role during startup?

**Verified in six isolated C1 ARM replays.** We watched the actual video
object's role field through the [window constructors](#can-the-app-select-sub0-directly-on-the-video-child)
and first resource request. We supplied HDMI 1's hardware index 3,
session, window, readiness, scheduling and any child command.
Every constructor wrote 0 then 2 at `0x12008` and `0x12094`.
All three untreated starts requested MAIN. With the local secondary
command, `NormalWindow` wrote 4 at `0x19bd8`. Both `NoWindow` and
`InitialWindow` wrote 4 at `0x1a0a4`. Each then requested three SUB
units. No grant, physical input or app command delivery was simulated.

Of 26 direct non-stack store candidates overlapping bytes 60–63 in
the saved Thumb listing, five lie in words referenced as literals.
The setter write at `0x1d17e` follows the **audio** lookup. The other
three in that routine write zero to video, surface and audio respectively
(`0x1d2a4/0x1d302/0x1d366`). No additional secondary video writer
emerged. This scan does not cover arbitrary aliases or indirect addressing.

Offline replay for both checks under `build/phase-2/c1-acb-20261225-001/`
uses `python -B role.py` (`25af4664d821`), `role.json` (`c9028d407ba0`)
and `native-evidence.json` (`8b2a29a77e1c`). The REA bundle retains
the five ELF tables and a failed decompilation request. The instruction
checks use the saved listing, Capstone and the ARM guest.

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
