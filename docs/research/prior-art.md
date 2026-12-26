# Prior-art audit

> Research/tool record. [Current status](../../STATUS.md) · [Documentation index](../README.md). Earlier next steps and untested labels describe that stage; use Status and later device records for current results.

Historical upstream audit, retained for provenance and licensing boundaries.
For subsequent work, see the [research history](c1-hdmi-evidence-ledger.md#research-history) and [trial readiness](../../STATUS.md#c1-trial-readiness).

Audit date: 2026-11-09 UTC. Default branches were downloaded as shallow trees and
pinned below. This is static source/documentation research, **not TV testing**.
No source, proprietary headers, binaries or artwork from these projects is copied
into this repository. Repository guidance was supplied by the user in the ZIP.

`verified` below means the narrow fact is directly visible in the cited source;
upstream hardware reports are attributed reports, not our verification. C1
model, firmware, backend and logs were **unknown at this initial audit**;
later consented device results are recorded in the linked Phase 1 record.
No public dual-HDMI demonstration was found in this bounded set of sources;
that is not a proof of hardware impossibility.

## Snapshot and reuse decisions

| Upstream | Commit | License observation / reuse boundary |
|---|---|---|
| [webosbrew/samples](https://github.com/webosbrew/samples/tree/e95eed3afa7896894f811b84d8e9e277e9e2b74c) | `e95eed3afa7896894f811b84d8e9e277e9e2b74c` | No LICENSE found in tracked tree; no reuse permission established. |
| [webosbrew/hyperion-webos](https://github.com/webosbrew/hyperion-webos/tree/00c932f092084b234b3f619b060a98fa134c12bd) | `00c932f092084b234b3f619b060a98fa134c12bd` | MIT (LICENSE); preserve notice if reused. |
| [sharktie/lg-iptv](https://github.com/sharktie/lg-iptv/tree/37776484ebc340b7cc0b7a674254b60c2f2bd8c6) | `37776484ebc340b7cc0b7a674254b60c2f2bd8c6` | package.json declares ISC; no root LICENSE found; bundled third-party assets need separate review. |
| [angelcode1/webos-HomeBack](https://github.com/angelcode1/webos-HomeBack/tree/27e5f4543a39a50484a3f184fe36a92cea565368) | `27e5f4543a39a50484a3f184fe36a92cea565368` | GPL-2.0-only lineage stated in README; native hooks have separate GPL-3.0 obligations. Do not copy application/native code into an unreviewed license combination. |
| [iDaddyCz/ha-lg-webos-pip](https://github.com/iDaddyCz/ha-lg-webos-pip/tree/c9e22766b7e045810cda7aafe63f4f732d0f5f18) | `c9e22766b7e045810cda7aafe63f4f732d0f5f18` | MIT (LICENSE); preserve notice if reused. |
| [webosbrew/webosbrew.org](https://github.com/webosbrew/webosbrew.org/tree/fc4b8aaa23cbb4784f8eabc540a778d44965b3ab) | `fc4b8aaa23cbb4784f8eabc540a778d44965b3ab` | Documentation research only; no redistribution/license conclusion. |
| [webosbrew/webos-userland](https://github.com/webosbrew/webos-userland/tree/00a5f8721e15d5c10030b99b2f3e73e0c527bcce) | `00a5f8721e15d5c10030b99b2f3e73e0c527bcce` | Repository LICENSE is Unlicense; individual headers can retain vendor restrictions. The DILE VT header is declaration research only; see the [C1 map's licensing note](archive/c1-hdmi-investigation-2026-11-12.md#pinned-upstream-boundaries-and-licensing). ABI declarations are not vendor guarantees. |

## SMP, NDL, video-plane ownership and ABI

- **verified/source:** the samples feed elementary streams into hardware media
  APIs; they do not select physical HDMI inputs. SMP uses `libplayerAPIs` and a
  window ID. NDL owns the media plane through its API. See [sample inventory](https://github.com/webosbrew/samples/blob/e95eed3afa7896894f811b84d8e9e277e9e2b74c/README.md#L5-L190),
  [SMP payload](https://github.com/webosbrew/samples/blob/e95eed3afa7896894f811b84d8e9e277e9e2b74c/media/smp/common/smp_payload.c#L19-L137), [NDL v2 implementation](https://github.com/webosbrew/samples/blob/e95eed3afa7896894f811b84d8e9e277e9e2b74c/media/ndl/directmedia/directmedia_v2.c#L1-L110).
- **verified/source:** the modern SMP path calls
  `SDL_webOSCreateExportedWindow(SDL_WEBOS_EXPORED_WINDOW_TYPE_VIDEO)`, stores its
  returned ID, supplies `windowId` to the pipeline, sets source/destination
  rectangles with `SDL_webOSSetExportedWindow`, and destroys the exported window
  on teardown: [exported_window.c](https://github.com/webosbrew/samples/blob/e95eed3afa7896894f811b84d8e9e277e9e2b74c/media/smp/webos5/exported_window.c#L11-L109). It creates **one** exported window;
  there is no dual-input session demonstrated by this code.
- **verified/source:** older ACB samples attach a media pipeline to an ACB owner,
  order lifecycle transitions and request a display window: [acb_plane.c](https://github.com/webosbrew/samples/blob/e95eed3afa7896894f811b84d8e9e277e9e2b74c/media/smp/acb/acb_plane.c#L25-L155).
  This is media/plane ownership; no HDMI receiver allocation is established.
- **candidate/C1:** SMP exported windows are the most relevant later presentation
  route for the webOS 6 generation. The [README ABI/status tables](https://github.com/webosbrew/samples/blob/e95eed3afa7896894f811b84d8e9e277e9e2b74c/README.md#L5-L190)
  distinguish SMP C++ constructor/Load/string ABI variants across webOS 1–5+,
  ACB on 2–4 and exported windows on 5+. It attributes modern sample tests to
  **65UP7560/webOS 6.5.2** and **OLED77C5/webOS 10.3.1**, with reruns pending after
  ordering changes. Those claims do not verify C1, two simultaneous planes, or
  HDMI ingress. Exact firmware is not supplied for all sample runs.
- **verified/source:** NDL v2's sample explicitly uses a single global player and
  has a policy resource-release callback. Its API v1/v2 differences and PCM audio
  restrictions make cross-generation assumptions inappropriate ([NDL](https://github.com/webosbrew/samples/blob/e95eed3afa7896894f811b84d8e9e277e9e2b74c/media/ndl/directmedia/directmedia_v2.c#L1-L110)).
  A second decoder session, scaler count, plane reservation and shared audio
  ownership are all **unknown** on C1.
- **verified/source:** link-time stubs and `-verify` symbol dumps can catch missing
  exports but cannot establish behavior. The sample README gives LGNC on webOS 5
  as a symbol-present but nonworking example. The probe therefore does not use
  symbol/file presence to mark playback or concurrency verified.

## HDMI routing and capture boundaries

- **verified/source:** HomeBack inventories inputs via
  `com.webos.service.eim/getAllInputStatus`, maps returned `device.appId` to launch
  points ([input provider](https://github.com/angelcode1/webos-HomeBack/blob/27e5f4543a39a50484a3f184fe36a92cea565368/packages/app/src/shared/services/launcher/providers/input-manager/input-manager.provider.ts#L9-L52)), and delegates launches to the application
  manager ([launcher](https://github.com/angelcode1/webos-HomeBack/blob/27e5f4543a39a50484a3f184fe36a92cea565368/packages/app/src/shared/services/launcher/model/launcher.service.ts#L96-L126)). Its README gives `com.webos.app.hdmi1` as a launch
  example. This establishes a **selection/launch route**, not a frame surface or
  session per port. The underlying C1 HDMI owner, receiver mux, resource policy,
  port arbitration and per-port surface interface are **unknown**. This probe
  does not enumerate attached-device labels or launch any input app.
- **verified/source:** Hyperion calls `DILE_VT_Create(0)` / `CreateEx(0,1)` and
  chooses `DILE_VT_DISPLAY_OUTPUT`, falling back to `DILE_VT_SCALER_OUTPUT`
  ([libdile_vt.c](https://github.com/webosbrew/hyperion-webos/blob/00c932f092084b234b3f619b060a98fa134c12bd/unicapture/backends/libdile_vt.c#L30-L180)). Its capture setup changes region/state and opens
  `/dev/mem` with `O_RDWR`, then maps frame buffers. It is **active**, not a
  passive query. Numeric handles are not demonstrated HDMI port selectors.
- **verified/source:** the higher-level backend sets a dump tap among scaler
  input/output, display, blended and OSD output; its default is DISPLAY_OUTPUT
  ([libvtcapture.cpp](https://github.com/webosbrew/hyperion-webos/blob/00c932f092084b234b3f619b060a98fa134c12bd/unicapture/backends/libvtcapture.cpp#L32-L180)). No independent HDMI 1/HDMI 2 selector is present in
  the audited backend. It captures the output path represented by that tap;
  this is not evidence of an inactive physical port being simultaneously live.
- **unsafe_to_test in Phase 0:** Hyperion's force-capture kernel-module quirk and
  low-level memory/capture operations are excluded. The [README quirks table](https://github.com/webosbrew/hyperion-webos/blob/00c932f092084b234b3f619b060a98fa134c12bd/README.md#L1-L73)
  describes them; we neither ship nor invoke them. No HDCP/DRM behavior is tested
  or bypassed. No protected content is needed for future experiments.

## Network playback and app lifecycle prior art

The camera overlay illustrates a way to avoid contention with primary video.
The project reports that its default MJPEG mode draws successive camera
images over the current picture on a G4. That approach uses an independently
available network feed. The C1 local-clip candidate instead has evidence for
a native decoded secondary video plane. LG's web-app FAQ lists simultaneous
HTML video elements as outside official support.
[Camera overlay stream modes](https://github.com/iDaddyCz/ha-lg-webos-pip#stream-modes) · [LG media FAQ](https://webostv.developer.lge.com/faq?ccm_paging_p=2&faqCategoryID=Technical+FAQ) · [C1 clip evidence](c1-smp-ndl-resource-path.md#hdmi-4-with-a-secondary-local-clip)

- **verified/source:** lg-iptv's [multiview implementation](https://github.com/sharktie/lg-iptv/blob/37776484ebc340b7cc0b7a674254b60c2f2bd8c6/js/livetv/multiview.js#L1-L83) manages a grid
  of network channel players, staggers startup, and stops the main player to
  avoid decoder contention. [boot.js](https://github.com/sharktie/lg-iptv/blob/37776484ebc340b7cc0b7a674254b60c2f2bd8c6/assets/boot.js#L37-L80) derives `maxDecoders` as 2 or 4 from
  legacy/browser heuristics. These values are **not measured C1 hardware limits**
  and must not be copied into a capability registry as facts. No physical-input
  concurrency follows from network multiview. Audited files provide no C1
  firmware plus dual-HDMI logs.
- **verified/source:** HomeBack uses
  `com.webos.service.multiviewcontroller/launchApps` with main/sub app roles and
  `setAppCoordinate`; it checks foreground surfaces for `mvpip` admission and
  handles a separate camera CARD app ([manual-camera-pip.ts](https://github.com/angelcode1/webos-HomeBack/blob/27e5f4543a39a50484a3f184fe36a92cea565368/packages/service/src/manual-camera-pip.ts#L1-L260)). Its
  [README](https://github.com/angelcode1/webos-HomeBack/blob/27e5f4543a39a50484a3f184fe36a92cea565368/README.md#L70-L104) reports **C5**, webOS SDK **10.0.0**, firmware **33.00.71**
  testing and says automatic PiP may interrupt video and transfer D-pad focus.
  Its declared webOS 6+ target is not a C1 PiP test. Root input hooks/injection
  and boot modifications elsewhere in that project are excluded from this work.
  An open [installation report](https://github.com/angelcode1/webos-HomeBack/issues/75)
  describes package verification failing before playback on a C1 with firmware
  03.53.45. It provides no runtime PiP result for that firmware.
- **verified/source:** ha-lg-webos-pip declares a transparent `overlay` window
  ([appinfo](https://github.com/iDaddyCz/ha-lg-webos-pip/blob/c9e22766b7e045810cda7aafe63f4f732d0f5f18/webos-app/app/appinfo.json#L1-L17)), draws camera/network video, and attributes testing to an
  **OLED G4 / webOS 24 / firmware 43.21.73** ([README](https://github.com/iDaddyCz/ha-lg-webos-pip/blob/c9e22766b7e045810cda7aafe63f4f732d0f5f18/README.md#L18-L33)). Focus stays
  with the overlay while visible. This supplies app-overlay precedent, not a
  second HDMI receiver or arbitrary existing-app surface embedding on C1.
- **unknown/C1:** foreground policy, background suspension, input focus,
  protected surfaces, audio focus and teardown when combining apps. A Wayland
  window, a video plane, a decoded pipeline and an HDMI session are different
  resources. More windows cannot establish more receiver pipelines.

## Community proposal and official documentation

- [apps-repo #87](https://github.com/webosbrew/apps-repo/issues/87) was open,
  labeled `idea`, unassigned when fetched. It asks for arbitrary-source PiP;
  it is not an implementation. [mariotaku's comment](https://github.com/webosbrew/apps-repo/issues/87#issuecomment-2563482634)
  reports webOS **8/9** allowlist editing and notes video failures for some apps;
  a [follow-up](https://github.com/webosbrew/apps-repo/issues/87#issuecomment-2568651814)
  confirms the list was modified by the author, not an LG default. Persistent
  config edits in the comment are outside Phase 0 and are not probe actions.
- The live [Homebrew Multi-View guide](https://www.webosbrew.org/guides/customize/multiview/)
  returned HTTP **403**. Its [pinned source](https://github.com/webosbrew/webosbrew.org/blob/fc4b8aaa23cbb4784f8eabc540a778d44965b3ab/src/views/guides/customize/multiview.md#L1-L17) says “some models running
  webOS 7 and above,” pre-defined apps/layouts, and warns apps may break. This
  supplies no claim that C1 has built-in Multi-View or arbitrary HDMI+HDMI.
- The roadmap's [LG Multi-View support article](https://www.lg.com/us/support/help-library/lg-tv-how-to-use-multiview--20153280988637)
  returned HTTP **403**. No model/combination claim is attributed to its unread
  contents. Its current combination table remains **unverified** here.
- **verified/documented:** LG's [TV Device Information / getSystemInfo](https://webostv.developer.lge.com/develop/references/tv-device-information#getsysteminfo)
  documents `modelName`, `sdkVersion`, `firmwareVersion`, `boardType` and
  one-shot `subscribe:false`. Some keys require user agreements; missing keys
  are possible. The web probe requests **only the first three**, exports C1
  family plus validated numeric versions, and never requests a unique device ID.
  Denial/missing metadata stays unknown. Board family is deliberately deferred.
- **verified/documented:** LG's [webOS.deviceInfo reference](https://webostv.developer.lge.com/develop/references/webostvjs-webos#deviceinfo)
  exposes model/version/SDK information, but this project uses the narrower
  one-shot service request rather than bundling a library that may query more.
  A small original `PalmServiceBridge` adapter performed the metadata query
  on firmware 03.53.45. In-flight cancellation on the C1 remains **unknown**.
  [Phase 0 C1 result](../device-tests/c1-journal.md#phase-0)
- **verified/documented:** LG's [ACG guide](https://webostv.developer.lge.com/develop/guides/acg-guide)
  maps `getSystemInfo` to `systemconfig.query` on current ACG platforms. The
  manifest declares precisely that group. This contemporary declaration is not
  evidence that webOS 6 uses the newer ACG mechanism.
- LG's [CLI guide](https://webostv.developer.lge.com/develop/tools/cli-dev-guide)
  documents `ares-package`, install/launch/remove and device information queries.
  CLI packaging is separate from native NDK compilation and TV installation.
  No public API inspected here documents acquiring concurrent independent HDMI
  frames or an exclusive-input bypass for C1. webOS OSE and commercial Signage
  APIs must not be treated as consumer C1 contracts.

## Stock LG Multi View and physical HDMI

Checked 2026-11-17. LG documents two distinct HDMI sources in **Dual PC
Monitor** on supported webOS 23 models, and simultaneous HDMI in **Dual
Screen** on supported webOS 24 models. LG Italy lists no stock Multi View
feature for 2020/2021 webOS 5/6 TVs. This bounds the stock UI on the C1
generation. Its independently live HDMI capability remains **unknown**.
[LG model and mode notes](https://www.lg.com/it/supporto/supporto-prodotto/risoluzione-anomalie/help-library/cs-CT20154005-20152532939115/)

| Lead | Evidence and limit |
|---|---|
| 77-inch G4 (OLED77G4WUA, webOS 24) | **Verified/documented:** LG specifies Multi View with up to two HDMI inputs for this exact model. The saved 03.11.20 package identifies the HDMI loader and a conditional secondary route. [Product specifications](https://www.lg.com/us/tvs/lg-oled77g4wua-oled-4k-tv) · [Retail comparison](#retail-g4-comparison) |
| `com.webos.app.multiview` and `com.webos.app.multiviewsettings` | **Identity leads:** the older ID appears in the public SAM configuration and a first-person webOS 3.8 report names a native executable with that basename. A later owner report identifies the second ID as the Multi View settings entry. These reports identify earlier entry points. [SAM configuration](https://github.com/webosose/sam/blob/master/files/conf/sam-conf.json.in) · [Older executable report](https://gist.github.com/Informatic/1983f2e501444cf1cbd182e50820d6c1) · [Settings entry report](https://community.openhab.org/t/lg-web-os-issue-with-multiview-after-recent-major-webos-update/156098) |
| `com.webos.service.multiviewcontroller` | **Reported from stock QML:** Glasshouse's G3 / webOS 9.2.2 source inspection follows LG Home's single-HDMI recent-input preview through App View. Its request carries the HDMI guest and a layout. The guest opens UTP with app/window IDs and selects the port. That evidence ends at one HDMI preview. The Dual PC Monitor request and the controller's sink assignment are **unknown**. [Stock G3 App View source report](https://rorygallagher2024.github.io/glasshouse/development/TV-RESEARCH/#lgs-recent-input-preview-g3-webos-922) |

The saved C1 review covered selected HDMI clients, media and input backends
and registration files. An app-owned secondary-first physical HDMI route
remains **unknown** on that device.
[Saved C1 findings](c1-hdmi-interface-map.md#independent-second-path-research)

**LG monitors and signage, 2026-12-25.** Neither example shows how a foreground
C1 app can assign its own HDMI input to SUB0 before the first scaler request.
The [40WP95C and 40BP95C monitor menu, p. 18](https://gscs-b2c.lge.com/open/downloadFile?fileId=qQ5IXdgS0Z28AzclcXpRg#page=18)
allows HDMI 1 and HDMI 2 side by side in either order. Separately, webOS 6.0
Digital Signage uses [PC-to-display RS-232C control, p. 84](https://gscs-b2c.lge.com/open/downloadFile?fileId=JBmCvLSuL8MPkrXyvtoIaA#page=84).
[Multi Screen command 61, p. 104](https://gscs-b2c.lge.com/open/downloadFile?fileId=JBmCvLSuL8MPkrXyvtoIaA#page=104)
assigns Main and Sub1 inputs on supported models. Its HDMI list ends at port 3.
[LG Greece’s OLED55C14LB connectivity table](https://www.lg.com/gr/products/MD07523740.page)
lists RS-232C (Control / SVC) as Όχι (No).
LG restricts [Signage](https://webossignage.developer.lge.com/) and
[Pro:Centric](https://procentric.developer.lge.com/)
SDK guides to partners. Their public summaries document no equivalent C1 app API.

### Retail G4 comparison

LG documents stock Multi View with two HDMI inputs on the OLED77G4WUA.
[LG product specifications](https://www.lg.com/us/tvs/lg-oled77g4wua-oled-4k-tv)

**Verified in saved G4 03.11.20 code.** The stock controller associates the
HDMI session with its window. A side-by-side status that identifies HDMI 2
as secondary can apply the secondary type before scaler preparation.
The first status reply can also arrive before the HDMI 2 slot is recorded.
A reply with no current participants can release the readiness gate with the
connector's default type, allowing `MAIN_SCALER` once its other readiness
conditions are met.
A later secondary descriptor leaves the first request unknown.

The first reply and scaler request on a live fresh start were **unobserved**.
The G4 result is a comparison for the separate C1 app-owned route.
[C1 readiness finding](c1-hdmi-interface-map.md#can-the-app-wait-for-hdmi-2-to-confirm-sub0)

### Public sources for the comparison

| Repository | What it establishes for this app |
|---|---|
| webos-userland | ACB declares an external-input player type, a media ID setter and a MAIN/SUB setter. Its linker script maps the setter to `dummy`. The names are useful when inspecting a real client. The header does not map SUB to HDMI 2's `SUB0` or establish call order. [ACB header](https://github.com/webosbrew/webos-userland/blob/00a5f8721e15d5c10030b99b2f3e73e0c527bcce/include/appswitching-control-block/AcbAPI.h#L10-L56) · [Linker stub](https://github.com/webosbrew/webos-userland/blob/00a5f8721e15d5c10030b99b2f3e73e0c527bcce/src/AcbAPI.lds#L18-L24) |
| starfish-media-pipeline-api | The ACB sample selects MAIN. Its direct-media sample supplies elementary-stream data. Neither sample loads a second physical HDMI port. [ACB sample](https://github.com/webosbrew/starfish-media-pipeline-api/blob/3287b9a97268f931ee8e820aecf35f13b8cf202f/sample/src/acb_sample.cpp#L32-L45) · [Stream payload](https://github.com/webosbrew/starfish-media-pipeline-api/blob/3287b9a97268f931ee8e820aecf35f13b8cf202f/sample/src/StarfishDirectMediaPlayer.cpp#L72-L88) |
| SDL-webOS | The SDL2 Wayland backend exports an existing surface and receives its compositor-assigned window ID. The prototype already uses transparent export and rectangle placement. The export and generic property calls contain no physical-port acquisition or first-scaler selection. [SDL implementation](https://github.com/webosbrew/SDL-webOS/blob/aa478daf3fc38fc70a3da8ddc0e09fb1ab367459/src/video/wayland/SDL_waylandwebos_foreign.c#L123-L159) · [Protocol](https://github.com/webosbrew/SDL-webOS/blob/aa478daf3fc38fc70a3da8ddc0e09fb1ab367459/wayland-protocols/webos-foreign.xml#L53-L80) |
| native-toolchain | Its CMake recipe imports a Buildroot SDK sysroot for cross-compiling native apps. It provides the compiler-side environment for headers and libraries. Its inputs do not identify an installed G4 image or either stock component. The project's existing WSL SDK remains the build path. [Sysroot recipe](https://github.com/webosbrew/native-toolchain/blob/730dbd680cc319935655b1b04c2d80fcb62fdb22/sysroot/CMakeLists.txt#L1-L21) · [Project build guide](../build.md) |

An older LG Chromium 53 external-input client provides a readable comparison.
It binds the external-input ID to ACB and waits for the matching ACB load task
before switching the port. Its switch request carries input and port identifiers.
That client shows no sink setter, and the callback reports ACB state.
[Initialization](https://github.com/webosose/chromium53/blob/54c144dac6d3d0744792b18629f19a313df797c4/src/media/blink/webos/extinput_pipeline.cc#L82-L115) · [Switch payload](https://github.com/webosose/chromium53/blob/54c144dac6d3d0744792b18629f19a313df797c4/src/media/blink/webos/extinput_pipeline.cc#L151-L183) · [Callback](https://github.com/webosose/chromium53/blob/54c144dac6d3d0744792b18629f19a313df797c4/src/media/blink/webos/extinput_pipeline.cc#L319-L326)

## SDK boundary for the C1 investigation

Checked 2026-11-11 after the owner's SDK question. LG's public
[TV SDK tools](https://webostv.developer.lge.com/develop/tools/sdk-introduction)
cover app development, packaging, installation and debugging. Its
[public TV Luna API inventory](https://webostv.developer.lge.com/develop/references/luna-service-introduction)
does not list IWC or a simultaneous-HDMI acquisition API. This is a bounded
documentation finding, not proof that no partner/private SDK exists.

LG also supplies an [OSE native development kit](https://www.webosose.org/docs/guides/setup/setting-up-native-development-kit/)
and LS2 library documentation. These are useful reusable foundations, but LG
explicitly does not guarantee [OSE APIs on retail TV products](https://www.webosose.org/docs/reference/).
The [OSE bus query documentation](https://www.webosose.org/docs/reference/ls2-api/com-webos-service-bus/#iscallallowed)
corroborates our admission-query route; the exact C1 binary verifies availability.
Reuse documented LS2 mechanics rather than reconstructing them unnecessarily.

The project already uses the community Linux ARM SDK recorded in the build
guide. [Homebrew native guidance](https://www.webosbrew.org/pages/native-development.html)
provides toolchain and reverse-engineered API leads; compilation support alone
does not supply LG's proprietary HDMI ownership/recovery contract. LG's newer
[Flutter SDK announcement](https://webostv.developer.lge.com/news/flutter-for-webos-tv-is-now-available-for-developers)
requires webOS TV 26 Re:New or later, outside the recorded C1 webOS 6.5.3 runtime.
None of these sources establishes independently live HDMI 1 + HDMI 2 on C1.

## GitHub and Reddit follow-up, 2026-11-28

- **Verified in source, single input.** Current Glasshouse uses one `pvVideo`
  element and replaces its source when the selected input changes. The fork
  linked from r/webos places the element in its tile before starting playback.
  Its maintainer reports a working preview on OLED55CX, firmware 04.64.00.
  The change addresses a blank tile after moving the element. Receiver and
  scaler allocation are outside the change. The C1 pair probe already placed
  both elements in fixed panes and observed the inputs taking turns.
  [Current caller](https://github.com/rorygallagher2024/glasshouse/blob/7a4775fcb52953119754bd2b66cca406003ec2b7/server/assets/home.html#L3374-L3410) · [r/webos thread](https://www.reddit.com/r/webos/comments/1xow13s/glass_house_with_hearth_themes_support/) · [Fork change](https://github.com/quzopl/glasshouse/commit/edae3199ebfdabddb25797fb31ee93a671b9f346) · [CX test report](https://github.com/quzopl/glasshouse/blob/edcfbfc0a8fdc2dfc119d287c9e6e9c008660670/README.md#L149-L153) · [C1 pair result](../device-tests/c1-journal.md#browser-hdmi-pair--40-second-retry)
- **Candidate comparison, stock C2.** A C2 owner reports showing an Apple TV
  and PC together in Dual PC Monitor. An OLED42C2AUA owner reports gaining
  the mode after upgrading from webOS 22 to 23. LG confirms the C2 platform
  upgrade and documents Dual PC Monitor for supported webOS 23 models. LG
  identifies the C2 family as O22 and our OLED55C14LB as O20. A C2 stock
  launch trace could show what changes when enabling dual HDMI on one model.
  C1 receiver capacity and the C1 caller contract remain unknown.
  [r/webos model discussion](https://www.reddit.com/r/webos/comments/1aeafyf/multiviewdual_pc_which_models_of_lg_tvs/) · [C2 owner reports](https://www.reddit.com/r/LGOLED/comments/1bp597t/lg_c2_044090_multi_view_enhancement_dual_pc/) · [LG upgrade](https://www.lg.com/it/supporto/supporto-prodotto/risoluzione-anomalie/help-library/cs-CT52001071-20153720858738/) · [LG Dual PC Monitor](https://www.lg.com/it/supporto/guide-soluzioni/tv/webos-23/) · [LG C2 service manual, Multi View support table](https://research.encompass.com/ZEN/sm/OLED65C2AUA.pdf) · [LG C1 specifications](https://www.lg.com/gr/products/MD07523740.page)
- **Verified in source, media updates.** The November `webosbrew/samples`
  change fixes NDL DirectMedia coordinates for decoded clips. PLX Native's
  open URI-mode issue concerns binding a video plane for a media URL.
  HomeBack, lg-iptv and Hyperion's default-branch heads still match the
  pinned snapshots above. The arbitrary-source PiP request is still open.
  The reviewed updates supply no physical HDMI acquisition path.
  [NDL change](https://github.com/webosbrew/samples/pull/2) · [PLX Native issue](https://github.com/plxnative/plx-native/issues/1064) · [PiP request](https://github.com/webosbrew/apps-repo/issues/87)

The public C1 kernel archive adds per-port receiver declarations. The next
hardware question is whether two of those receivers can feed separately owned
display paths. The [saved G4 comparison](c1-hdmi-interface-map.md#saved-g4-receiver-and-scaler-comparison)
now identifies the resource request and conditional secondary selection.
A recorded stock dual-HDMI launch would establish which branch ran if it
captures both receiver grants and the second connector's first scaler request.
The C1 reopening condition still requires that evidence for an app-owned
HDMI 2 path on 03.53.45. [C1 archive findings](c1-hdmi-interface-map.md#what-does-lgs-public-o20-archive-show) · [Parked HDMI 1 + HDMI 2 design](../device-tests/archive/c1-dual-hdmi-design.md#required-before-a-runnable-proposal)

## C1 HDMI and Twitch follow-up, 2026-12-15

**External report.** João's [webos-tv-enhancer](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/README.md#L41-L56)
lists OLED48C1PSA, webOS 6.5.3, firmware 03.53.45. Our OLED55C14LB
has the same firmware version. His [November 21 PiP notes](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/docs/specs/004-pip.md#L8-L24)
report a game and a Twitch stream with either source in the inset.
The launcher plays the stream itself. This pairing uses one physical HDMI
receiver. The [source picker](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/app/pip/pip.js#L352-L357)
explicitly rejects two HDMI inputs. That documents an app restriction.
It cannot establish a hardware limit.

**Verified in source, 2026-12-25.** The [HDMI inset helper](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/app/system/pip.sh#L88-L134)
selects the requested jack on the open UTP player. It separately takes
the app's first HDMI display client without matching the port or session.
It requests SUB0 for that context with `sourcePort` fixed at 3. On our C1,
[HDMI 1 used 3 and HDMI 4 used 0](c1-hdmi-interface-map.md#what-does-the-native-callers-fixed-port-5-select).
It checks the player's signal but discards the display replies. The resulting
sink, fresh video metadata and release of MAIN remain unverified.
We [replayed the display sequence offline](c1-hdmi-interface-map.md#can-a-second-display-connection-keep-hdmi-1-on-sub0)
without running or copying upstream code.

**Playback order.** The [inset runs first](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/app/pip/core.js#L34-L41).
After HDMI setup returns, the app [waits 800 ms](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/app/pip/pip.js#L160-L168)
without checking for a frame. If the [main stream URL lookup fails](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/app/pip/pip.js#L119-L132),
the decoder may never start. [Step 6 of the author's plan](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/docs/superpowers/plans/2026-11-21-pip-fase-1.md#L236-L238)
proposes checking whether HDMI keeps playing when a Twitch channel is
offline. The plan records no outcome or confirmation that HDMI stayed in the inset.
A [Twitch error retry](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/app/pip/pip.js#L215-L227)
resolves a replacement URL before [clearing and reloading the same element](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/app/pip/pip.js#L75-L90).

[Moving or resizing the inset](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/app/pip/pip.js#L206-L211)
keeps HDMI open and [addresses the window by saved context alone](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/app/system/pip.sh#L137-L141).
[Swapping panes](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/app/pip/pip.js#L262-L267)
or [changing sources](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/app/pip/pip.js#L352-L363)
[tears both players down before rebuilding](https://github.com/joaowatanabe/webos-tv-enhancer/blob/9230bc5bbeec8e4717d582cd3d3793dde7372de8/app/pip/pip.js#L135-L166).
The [open question](https://github.com/joaowatanabe/webos-tv-enhancer/issues/1)
is whether the original HDMI picture kept moving when only the stream closed.
Motion before a stalled stream lookup completed would also help.
To establish an [HDMI 1 move after startup](../device-tests/current-plan.md#hdmi-1-move-after-startup),
match that same HDMI context to SUB0 and all three SUB units and
independently confirm MAIN stayed free throughout the observed motion.

**When the main stream closes.** The [C1 two-clip record](../device-tests/archive/lg-c1-phase-1.md#retained-log-ownership-attribution-2026-11-11)
shows B's presentation allocation empty, A holding MAIN again, then B's
decoder allocation empty (`c1-phase1-load-only-attribution-0.1.0.json`,
source lines 4063, 4096 and 4194). These snapshots establish observation
order only. In the [two-HDMI simulation](c1-hdmi-interface-map.md#does-the-queue-close-hdmi-1-or-give-it-main-back),
HDMI 1 reclaimed MAIN after HDMI 4 released it and the model delivered
the availability notice. Whether the HDMI inset receives that notice
when a decoded stream releases MAIN remains unknown.

**Provenance.** Excluded `tpapaz/webos-multiview` as an external result.
GitHub lists the [other repository](https://github.com/joaowatanabe/webos-tv-enhancer)
as a non-fork. Searches of its indexed code and commit messages found no
`tpapaz` or `webos-multiview` reference. Its [PiP release commit](https://github.com/joaowatanabe/webos-tv-enhancer/commit/9230bc5bbeec8e4717d582cd3d3793dde7372de8)
describes HDMI plus Twitch. Whether either project informed the other
before this review remains unknown.

**Other leads.** No simultaneous C1 HDMI pair surfaced in these sources.

- The [AVF catalog](https://github.com/ohmybahgosh/WEBOS-LUNA-SEND-ATLAS/blob/67a7d8d0a28d9733f8650694b9fcc782eb89b233/docs/services/com.webos.service.avf.md#L490-L507)
  infers the method from a webOS 7 permission list. It adds no handler to the
  [C1 AVF lookup](c1-hdmi-interface-map.md#can-avf-select-hdmi-1-for-pip).
  The [Home Launcher preview](https://github.com/mbsintegrations/LG-TV-HA-Home-Launcher/blob/6b7b18cb645f787c017097db3d732dc87eedece1/app/hdmi.js#L5-L17)
  creates an external video element for one source. The [homebrew PiP request](https://github.com/webosbrew/apps-repo/issues/87)
  remains a proposal.
- [r/webos](https://www.reddit.com/r/webos/comments/1xsr6w8/picture_in_picture/)
  asks about HDMI plus Crunchyroll on a G4. [r/LGOLED](https://www.reddit.com/r/LGOLED/comments/1vxndwd/multi_view_hdmi_x_2/)
  points to Dual PC Monitor with mixed availability by model.
  [LG Italy](https://www.lg.com/it/supporto/supporto-prodotto/risoluzione-anomalie/help-library/cs-CT20154005-20152532939115/)
  describes side-by-side HDMI 1 and 2 for supported webOS 2023 models and
  wider multi-HDMI combinations from 2024. The article gives no C1 procedure.

## Community reports, 2026-12-25

[Homebrew #50](https://github.com/webosbrew/apps-repo/issues/50) requests two HDMI ports with selectable audio.
In [#87](https://github.com/webosbrew/apps-repo/issues/87), the [webOS 8/9 report](https://github.com/webosbrew/apps-repo/issues/87#issuecomment-2563482634)
describes Moonlight video trouble. The [reply](https://github.com/webosbrew/apps-repo/issues/87#issuecomment-2568651814)
confirms the author added Kodi to the list and leaves [Kodi playback](https://github.com/webosbrew/apps-repo/issues/87#issuecomment-2567179721)
unanswered. [Moonlight #400](https://github.com/mariotaku/moonlight-tv/issues/400#issuecomment-2567173242)
points back to that report. Our [C1 test](../device-tests/archive/lg-c1-phase-1.md#current-conclusion-and-handoff)
showed two local clips in one app. We did not test either app.

[Splitview](https://github.com/imcynic/splitview/blob/9271f2974c9d4d4599d7087ebf3a8f6e523cddf4/README.md#L7-L15)
reports testing on an unspecified webOS 24 LG OLED. Its [stock controller example](https://github.com/imcynic/splitview/blob/9271f2974c9d4d4599d7087ebf3a8f6e523cddf4/README.md#L30-L31)
pairs HDMI 3 and 4 without demonstrating simultaneous motion or C1 support.
A [C1 owner](https://www.reddit.com/r/LGOLED/comments/xf9r3w/comment/jfi0z68/) reported a phone-cast inset
and no success with two HDMI inputs. In a C3 thread, a [PC and MacBook owner](https://www.reddit.com/r/LGOLED/comments/12lqixf/comment/kglqb5d/)
reported two 1080p60 pictures and [confirmed HDMI to HDMI, side by side only](https://www.reddit.com/r/LGOLED/comments/12lqixf/comment/npqf8t3/).
The commenter did not specify the TV model or ports.
On December 16, 2024, a [G4 owner](https://www.reddit.com/r/LGOLED/comments/1fukgpl/g4_multi_view/)
reported displaying a cable box and an Xbox simultaneously over HDMI.
The report did not identify the ports or verify independent motion in both pictures.

## Physical-input research gaps

| C1 capability | Status | Evidence needed |
|---|---|---|
| Concurrent HDMI activation and per-port frames | **Unknown** | Evidence of an independently addressable receiver path, then two distinct live HDMI clocks advancing in the same view without switching. |
| Selected HDMI viewport and overlay | **Unknown** | Verify ownership and placement of the selected HDMI surface while a separate overlay remains visible. |
| Capture of active HDMI | **Unknown** | An authorized output-capture test with unprotected input would address only the selected output. Forced capture and `/dev/mem` are **unsafe to test**. |
| HDMI plus tuner or app | **Unknown** | Verify each source stays live on the exact firmware, including foreground policy, input focus and cleanup. |
| Decoder, scaler and plane counts, 4K120/HDR/VRR, audio focus | **Unknown** | Allocation and teardown evidence for each claimed combination. |
| Built-in Multi View on C1 | **Unsupported as a stock feature** | LG's feature list excludes the 2021 webOS 6 generation. An app-owned route remains unknown. [Stock feature and model evidence](#stock-lg-multi-view-and-physical-hdmi) |

Seek C1-specific documentation for input ownership and video resource policy.
Use observed interfaces and bounded probes. [C1 playback evidence](../device-tests/c1-journal.md#phase-1)
