# Build and validate the current prototype

[Status](../STATUS.md) · [Contract](../native/phase2-hdmi-candidate-0.1.12/README.md) · [Layout](README.md#repository-layout)

## Offline host checks

`npm run test:hdmi-evidence` runs the HDMI 1 receiver monitor, receiver
decoder, HDMI 4 switch replay and fresh-session scaler checker. The HDMI 4
collector accepts raw log lines on stdin with `--replay`. Its
`first_retained_request` identifies the earliest matched scaler request in
that stream. The separate checker needs a fresh open, accepted ownership
and continuous request coverage to establish the first request of a session.
The synthetic HDMI 4 fixture exercises both. The real stock switch still
has an unidentified requester. [Replay fixture](../tests/host/collect-stock-hdmi4.test.cjs) · [Stock receipt](device-tests/c1-journal.md#stock-hdmi-4-switch-and-first-scaler-request)

The [offline receiver decoder](research/c1-receiver-decoder.md#offline-receiver-decoder) runs with stock Node.js. It reads one capture of HDMI backend, TVRM and media-server JSONL events from standard input, with optional ordered TVRM slot diagnostics. Its host acceptance tests run in `npm test` or separately with `node --test tests/host/hdmi-receiver-decoder.test.cjs`.

The [stock HDMI 1 replay tests](research/c1-receiver-decoder.md#stock-hdmi-1-filter-replay) also run the saved monitor’s AWK selector against synthetic input. On Windows they use the AWK executable bundled with Git for Windows.

`npm test` includes the [bounded monitor acceptance tests](../tests/host/stock-hdmi1-monitor.test.cjs). Run them separately with `node --test tests/host/stock-hdmi1-monitor.test.cjs`. They use an in-memory SSH substitute and a local Bash pipeline with a synthetic producer. On Windows the shell test uses Git Bash.

From the repository root in PowerShell:

~~~powershell
npm test
npm run lint
npm run test:controls
~~~

The default suite exercises the current prototype, both browser probes, the
silent-clip runner and the HDMI evidence suite with simulated transports. The
optional controls cover the retained passive and local-media code.

<details>
<summary>Reproduce host checks for the completed read-only collectors</summary>

Run in a normal Windows user context for the owner-only file and directory ACL checks. The tests use synthetic transports or local loopback. The plan commands validate local pins. The original scopes and receipts are in the [collection archive](device-tests/archive/c1-hdmi-collection-2026-11-15-to-17.md).

~~~powershell
node tests/host/hdmi-element-collector.test.cjs
node scripts/collect-hdmi-elements.cjs --plan
node tests/host/hdmi-host-key-check.test.cjs
node scripts/check-hdmi-host-key.cjs --plan
node tests/host/resource-client-collector.test.cjs
node scripts/collect-resource-client.cjs --plan
node tests/host/videooutput-collector.test.cjs
node scripts/collect-videooutput.cjs --plan
node tests/host/val-library-reader.test.cjs
node scripts/collect-val-library.cjs --plan
node tests/host/val-capability-reader.test.cjs
node scripts/collect-val-capability.cjs --plan
~~~

</details>

Native acceptance requires CMake/Ninja, json-c and GLib in the existing Ubuntu
WSL environment. Use fresh output directories for the entry/trace/witness and
adapter/core acceptance projects:

~~~powershell
wsl -d Ubuntu --exec cmake -S /mnt/d/Development/webos-multiview/native/phase2-hdmi-candidate-0.1.12 -B /mnt/d/Development/webos-multiview/build/check-prototype -G Ninja -DCMAKE_BUILD_TYPE=Debug
wsl -d Ubuntu --exec cmake --build /mnt/d/Development/webos-multiview/build/check-prototype
wsl -d Ubuntu --exec ctest --test-dir /mnt/d/Development/webos-multiview/build/check-prototype --output-on-failure
wsl -d Ubuntu --exec cmake -S /mnt/d/Development/webos-multiview/native/phase2-hdmi-dispatch -B /mnt/d/Development/webos-multiview/build/check-adapter -G Ninja -DCMAKE_BUILD_TYPE=Debug
wsl -d Ubuntu --exec cmake --build /mnt/d/Development/webos-multiview/build/check-adapter
wsl -d Ubuntu --exec ctest --test-dir /mnt/d/Development/webos-multiview/build/check-adapter --output-on-failure
~~~

If json-c headers are not on the host search path, supply
-DJSON_C_INCLUDE_DIR=<existing-json-c-include-directory>. The current workspace
retains its validated header input at
build/phase-2/entry-diagnostic-host-0.1.11/include. That is a local dependency,
not another installed app. Do not delete all build evidence as a cache cleanup.

The 2026-11-23 consolidation passed `npm test`, `npm run lint` and
`npm run test:controls`. Fresh Release builds with Ninja in Ubuntu WSL
passed all five CTest cases across the repository root and the
`native/phase2-hdmi-clip` project. The earlier 2026-11-18 review also passed
the six collector suites and their plan commands, the 0.1.12 and dispatch
native checks, the ABI version and report schema tests, and the 0.1.12
package hash checks.

On 2026-11-29, `npm test`, `npm run test:controls` and `npm run lint`
passed on Windows. A fresh repository-root Release build in Ubuntu WSL
passed four CTest cases (ownership lifetime, inventory, progress watch and
veto error). SHA-256 checks matched all seven November 29 scaler receipts
and the retained native 0.1.12/0.1.13, browser preview 0.1.0 and browser
pair 0.1.2/0.1.5 IPKs to the earlier records. The browser pair 0.1.5 digest
is in `build/phase-2/c1-tuner-placement-20261123-001/tuner-install.json`.

## Browser HDMI preview

~~~powershell
npm run test:hdmi-browser
npm run package:hdmi-preview
npm run package:hdmi-pair
~~~

The browser apps use the existing webOS CLI and require no ARM compilation. The default output is `dist/`. Packaging refuses to overwrite an existing IPK. For a verification rebuild, pass a fresh output directory, for example `npm run package:hdmi-preview -- build/preview-rebuild`. Each package stages its manifest, HTML, JS, CSS and shared icon.

| App | Package and behavior |
|---|---|
| Single HDMI preview | `io.github.tpapaz.multiview.hdmipreview_0.1.0_all.ipk`. Explicit opt-in opens HDMI 4 for a bounded observation. [TV result](device-tests/c1-journal.md#browser-hdmi-4--moving-picture-and-sound) |
| Browser pair probe | `io.github.tpapaz.multiview.hdmipair_0.1.5_all.ipk`. A fresh owner-armed relaunch starts HDMI 4. A separate OK opens the requested tuner preview or HDMI 1. Version 0.1.5 was TV-tested with the tuner and produced a picture handoff. The HDMI 1 evidence is from 0.1.2 and 0.1.3. [Tuner trial](device-tests/c1-journal.md#hdmi-4-and-live-tuner-playback) |

## ARM build and saved ABI inputs

The existing extracted SDK is
/home/tasos/.cache/webos-multiview/202608/arm-webos-linux-gnueabi_sdk-buildroot.
Use its share/buildroot/toolchainfile.cmake with the current candidate CMake
project in a fresh build directory. Retail C1 uses ARM32 soft-float and
/lib/ld-linux.so.3. Supply the retained C1 LS2/json-c/rt/pthread libraries used
by the existing build rather than inventing or downloading replacement providers.
The sources must not bundle those firmware libraries.

The current ELF is already built and direct-ABI checked:118 imports/10 exact
saved providers,112,020 bytes. scripts/verify-hdmi-window-abi.py checks a specified
local ELF using retained provider inventories. Native/ASan/UBSan acceptance and
the one actual lifecycle/physical TV result are recorded with the artifact;
build success alone never establishes firmware runtime behavior or dual HDMI.
ThreadSanitizer could not start in the tested host environment; no pass is claimed.

## Native media registration helper

Build the [registration helper](../native/phase2-media-registration/main.cpp) from the repository root with the existing WSL SDK and an existing local output directory.

~~~powershell
wsl -d Ubuntu --exec /home/tasos/.cache/webos-multiview/202608/arm-webos-linux-gnueabi_sdk-buildroot/bin/arm-webos-linux-gnueabi-g++ -std=c++14 -Wall -Wextra -Werror -Os native/phase2-media-registration/main.cpp -lplayerAPIs -o build/phase-2/c1-helper-media-registration.elf
~~~

The local build produced an 8,368-byte ELF32 ARM executable, SHA-256 `cc55a6296d8cb9571f902a430a136657194515d08c2f60af8929b48e454924b8`. The helper checks whether the SDK returns a nonempty pre-load media ID. Its eight-second alarm covers player construction, the getter and destruction. Its own output reports only presence or absence. This artifact has no HDMI open, selection or ownership calls. Packaging, target execution and runtime registration are unverified.

## HDMI 1 on SUB0

The [source](../native/phase2-hdmi-sub0/main.cpp) builds four ARM targets.
`multiview-hdmi-sub0` contains only the status check. The separate
[`sub0-registration` target](#sub0-registration-014) checks the resource
client without acquisition. [`sub0-resource`](#sub0-resource-015)
adds a single scaler transaction without a video path. `sub0-picture-lab`
uses the [direct resource and display clients](#direct-picture-lab). It
has no package or launch procedure. See the [device gates](device-tests/current-plan.md#hdmi-1-alone-on-sub0).

Run from the root in PowerShell with the existing WSL SDK. These are the
0.1.2 build commands. Preserve the versioned directories and IPKs. For
a fresh comparison use a separate `$probe` through the ABI step. The
packager always reads the versioned directory, independent of `$probe`.

~~~powershell
$probe = 'build/phase-2/hdmi-sub0-0.1.2'
$root = '/mnt/d/Development/webos-multiview'
$sdk = '/home/tasos/.cache/webos-multiview/202608/arm-webos-linux-gnueabi_sdk-buildroot'
wsl -d Ubuntu --exec cmake -S native/phase2-hdmi-sub0 -B "$probe/host" -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo "-DJSON_C_INCLUDE_DIR=$root/build/phase-2/entry-diagnostic-host-0.1.11/include"
wsl -d Ubuntu --exec cmake --build "$probe/host"
wsl -d Ubuntu --exec ctest --test-dir "$probe/host" --output-on-failure --repeat until-fail:3
wsl -d Ubuntu --exec "$probe/host/sub0-test" --trace
wsl -d Ubuntu --exec cmake -S native/phase2-hdmi-sub0 -B "$probe/arm" -G Ninja -DCMAKE_BUILD_TYPE=MinSizeRel "-DCMAKE_TOOLCHAIN_FILE=$sdk/share/buildroot/toolchainfile.cmake" "-DLUNA_LIBRARY=$root/build/phase-1/firmware-inspection/native-idle/libluna-service2.so.3" "-DJSON_C_LIBRARY=$root/build/phase-1/firmware-inspection/native-idle/libjson-c.so.4" "-DCLOCK_LIBRARY=$root/build/phase-2/admission-runtime-20261111/librt.so.1" "-DPTHREAD_LIBRARY=$root/build/phase-2/admission-runtime-20261111/libpthread.so.0"
wsl -d Ubuntu --exec cmake --build "$probe/arm"
wsl -d Ubuntu --exec python3 -B scripts/verify-hdmi-window-abi.py "$probe/arm/multiview-hdmi-sub0" "$probe/arm"
wsl -d Ubuntu --exec python3 -B scripts/package-hdmi-clip.py --sub0-readiness
wsl -d Ubuntu --exec python3 -B scripts/package-hdmi-clip.py
npm.cmd --offline run test:controls
npm.cmd --offline test
npm.cmd --offline run lint
git diff --check
~~~

### Passive HDMI 1 timing

**2026-12-20, OLED55C14LB 03.53.45.** [Callback analysis](research/c1-hdmi-interface-map.md#passive-hdmi-1-timing-on-home)
and [physical results](device-tests/c1-journal.md#hdmi-1-timing-on-home).
The [AWK filter](../scripts/c1-hdmi1-timing.awk) ran in memory on the TV.
No install or package. SHA-256 of LF text
`aeafc71b14304c0a7c9c98b1fdafe8367a6e4688d7d621b692bc69147ca69e92`.

Recheck existing private evidence offline from the repository root.
The ARM64 guest uses the saved kernel
`10adace3603b44e1b900f7c9d1990e65adb6ad2f9becbaac4fe8305635681605`,
modeled O20B0 revision 0x24b0, receiver records, RAM-backed registers,
kernel services and sequence output. These checks do not model electrical
read effects or processor completion.

~~~powershell
$first = 'build/phase-2/c1-passive-timing-20261220-001'
$alt = 'build/phase-2/c1-passive-alt-20261220-001'
$run = 'build/phase-2/c1-passive-timing-20261220-003'
python -B "$first/report.py"
python -B "$first/port.py"
python -B "$alt/fixture.py"
python -B "$run/verify.py"
python -B "$first/trace.py" 6490a0+34 64924c+38 642e80+74 643104+80 881330+70 8806f8+8
~~~

The original callback matched three fixtures. The alternative matched
idle, SDR, metadata transition, 720p and unlocked stale timing with no
observed non-stack writes. The IRQ fixture produced 177 rows. The
Git for Windows AWK checks passed five valid fixtures, rejected six bad
reports and verified all three final receipts. SHA-256 prefixes under
`$first` for `trace.py`, `report.py`, `report.json`, `port.py`, `port.json`
are `fd50206696e8`, `e08d0a555c4a`, `14caf0969d10`, `dfe21ede23c0`,
`2b6244dc98a8`. Under `$alt`, `alt.py`, `fixture.py`, `isr.txt` are
`9937f5533ab8`, `9697fb516fec`, `e5c475e2f644`. Under `$run`, REA
`strings.json` and `verify.py` are `9c7105d216dd`, `b5f0a407ed83`.

**Completed observation, preserve the slots.** Windows helper
`002/display.ps1` (`0c9bfc45b06d`, same timing directory prefix)
validated and temporarily selected active output timings on the extended LG.
The original duplicate topology was restored. The pinned runner used
`node "$run/observe.cjs" <stage> --owner-ready` once per final stage.
The baseline version is saved as `observe-baseline.cjs` (`e2b295244c3e`).
Change and restore used `observe.cjs` (`dbc6886101c9`) to retain receiver
indices from the same inventory queries. Each stage checked Home, scaler
inventory and sinks before, between and after two samples. After checking
node metadata, each sample filtered only `/proc/lg/hdmi20/port3/status`
and `isr` with 32 KiB input, 160 bytes output, four seconds remote and
five seconds host timeout. Work was limited to 16 seconds per stage.
No invocation of the rejected reader on the TV.

### O20 display processor

**Private offline evidence, 2026-12-20.** [Findings and exact firmware
offsets](research/c1-hdmi-interface-map.md#o20-inset-processing).
The following checks run from the repository root in PowerShell.
Preserve the existing evidence directories.

~~~powershell
$probe = 'build/phase-2/c1-sub0-o20-20261220-001'
python -B "$probe/matrix.py"
python -B "$probe/mute.py"
$lab = 'build/phase-2/c1-sub0-picture-direct-20261220-001'
wsl -d Ubuntu --exec cmake --build "$lab/arm"
wsl -d Ubuntu --exec cmake --build "$lab/host"
wsl -d Ubuntu --exec ctest --test-dir "$lab/host" --output-on-failure
python -B "$lab/verify.py"
npm.cmd --offline run test:controls
npm.cmd --offline test
npm.cmd --offline run lint
git diff --check
~~~

The matrix reproduced 202,363 bytes exactly. SHA-256
`2d38e39e8a92bb03671dcbf7bbd446ddda689a67d60f3bf39879c547755e2629`.
The separate mute check found the first passing synthetic pairs 16/41
and 16/11 for height fields 0 and 1080. The count alone left mute set.
Both Ninja builds were current. All four CTest groups, 44 file hashes
in the direct lab manifest (`7646e7f93674`), host controls, npm tests,
lint and the whitespace check passed.
No packaging, installation, TV access or Windows display changes.

| Private input or helper | SHA-256 prefix |
|---|---|
| `hdmi-hdmi20-owner-trace-20261117-001/raw/kernel.Image` under `build/phase-2` | `10adace3603b` |
| Prior `c1-sub0-processor-20261220-001` probe.py / results.json | `5d1be7334124` / `3e268c5d67de` |
| Local fw.py / xt.py / view.py | `5f8dcb280e29` / `04e7bbc69d09` / `0562980bb54d` |
| Local host.py / model.py | `ed0786610298` / `5487a13f4281` |
| Local matrix.py / mute.py | `c712d7e57cb7` / `9c83bb3f244f` |

The host helper extends the previous probe in memory for two mode calls.
It models chip revision 0x24b0, allocation, waits and responses. The
processor helper uses private `deps` with Capstone 6.0.0a11 for Xtensa
decoding. Relocation records at image offsets `0x1cc, 0x244, 0x25c,
0x2e0, 0x2f8, 0x31c, 0x334` locate code and data. A bounded interpreter
executes selected branches and calls with sparse memory. It substitutes
logging, timing, PIC_END, selected hardware helpers and reply transport.
The matrix records explicit stop points and isolates geometry, close,
event and blanking controls. The mute check adds unsigned minimum to
the interpreter in memory. Neither script schedules tasks or moves pixels.
This lab has no application dependency or device entry point.

### SUB0 unmute replay

**Private offline checks, 2026-12-20.** [Service, driver and image A
results](research/c1-hdmi-interface-map.md#what-clears-sub0-mute-with-main-idle).
The only new TV input was the [saved mute manager file](device-tests/c1-journal.md#saved-av-mute-manager),
SHA-256 `26b8ad941462889dcfed2e45820415d0018a63512d4ab791cf5c96ff623cd718`.
Use the existing private files from the repository root. The following
commands only compare against the original reports.

~~~powershell
$probe = 'build/phase-2/c1-sub0-mute-20261220-001'
python -B "$probe/bridge.py"
python -B "$probe/host.py"
python -B "$probe/matrix.py"
~~~

| Private helpers and SHA-256 prefixes | Reproduced report SHA-256 |
|---|---|
| manager.py `899c52c86d64`, bridge.py `6874b3509da5` | bridge.json `65d9348465961063fda61ad094eb12586fcc35b8e3c10642ce533ef4e3d2e356` |
| host.py `ade2d2f28aa2` | host.json `9e8234114454c2e526c4c9e835890ca52433143590e9d9d2659ef9d0cba9a63d` |
| run.py `032f3b2b44e4`, matrix.py `f29beb32bb4b` | results.json `0c694f540736156246db4eeea128d813f366becc15a381d836eb1e24492d0f35` |

The bridge uses the direct lab replay (`a21a4df3f763`) and private
Unicorn dependencies. Six manager cases use synthetic database records,
file descriptors and import stubs. The ioctl is intercepted. The host
extends the [previous driver replay](#o20-display-processor) in memory
with a locked receiver and region capture. Source size, rotation and
selected video and picture quality calls are simulated. The accompanying
0x35 filter command was observed but omitted from processor execution.

The image A interpreter retains the earlier mode and open stops
(`close-tags`, `open-validated`). It dispatches later requests separately.
It models CVI measurements, a 16 MiB buffer pool, 60 Hz interrupts,
clock, flag waits and selected hardware calls. Each start runs the IRQ
slice to `0x204e5`. On flag 0x10 it runs IPP1 to `0x79518` and the
display slice to `0xaac5`. No physical open, scheduler, DMA or pixels.
All 11 cases passed and reproduced 22,767 bytes including trace hashes.
The [regression commands above](#o20-display-processor) from the two
CMake builds through `git diff --check` passed again. Both builds were
current, four CTest groups passed and all 44 manifest files matched.
No packaging, installation, input selection or Windows display changes.

### Separate capture routing audit

**Private offline audit, 2026-12-22.** From the repository root,
`python -B build/phase-2/c1-separate-capture-20261222-001/audit.py`
reproduced the [routing results](research/c1-hdmi-interface-map.md#is-there-a-separate-capture-route-below-tvrm)
byte for byte. Script SHA-256 prefix `f1aee5a0874c`, exclusive
`--record` receipt `59dd3198ebe9`. It pins the saved kernel and
ownership fixture, checks the GPS input table and CVI stub bytes,
dispatches four source windows and probes the IPP3 format gate.
Three incomplete frame configurations provide rejection controls.
There is no TV access, application build or package.

### C1 VTG source replay

**Private offline replay, 2026-12-22.** From the repository root,
`python -B build/phase-2/c1-vtg-source-20261222-001/trace.py`
reproduces the [IPP3 source checks](research/c1-hdmi-interface-map.md#can-ipp3-select-hdmi-1-while-hdmi-4-keeps-main).
Script SHA-256 prefix `33279b8ab7d5`, exclusive `--record` receipt
`trace.json` prefix `40610628c33e`. Four plane settings, four kernel
port cases and fourteen firmware cases use the pinned ownership fixture,
synthetic shared memory and separate kernel and firmware guests.
No application build, package or TV access.

### C1 CVI2 writer replay

**Private offline replay, 2026-12-22.** From the repository root,
`python -B build/phase-2/c1-cvi2-writer-20261222-001/audit.py`
reproduced the [IPP2 results](research/c1-hdmi-interface-map.md#can-cvi2-feed-a-writer-without-sub0)
byte for byte. Script SHA-256 prefix `e84a81b6caac`, exclusive
`--record` receipt `audit.json` prefix `2f8463a4f611`. Two kernel
window checks and ten firmware cases use the pinned VTG fixture with
modeled CVI2 timing and task waits. No application build or TV test.

### C1 encoder replay

**Private offline replay, 2026-12-24.** From the repository root,
`python -B build/phase-2/c1-venc-cvi2-20261222-001/audit.py`
reproduced the five [encoder cases](research/c1-hdmi-interface-map.md#can-the-encoder-use-cvi2-without-a-sub0-display)
byte for byte. Script SHA-256 prefix `ebcc93ecf27f`, exclusive
`--record` receipt `audit.json` prefix `458503020cde`. Uses the pinned
VTG fixture, modeled interrupts and separate kernel and firmware guests.
No application build or TV test.

The follow-ups also reproduced their private JSON receipts byte
for byte. Run from the repository root with the same dependencies.

| Command | Script / receipt SHA-256 prefixes | Scope |
|---|---|---|
| `python -B build/phase-2/c1-venc-services-20261224-001/audit.py` | `32ec0260ffaf` / `870d16c2bc14` | [Both services](research/c1-hdmi-interface-map.md#can-the-stock-recording-services-select-hdmi), twelve Thumb cases with intercepted calls and three kernel comparisons |
| `python -B build/phase-2/c1-venc-irq-20261224-001/audit.py` | `e23b1cd9c604` / `b6663edcf4b7` | [Interrupt, worker and release](research/c1-hdmi-interface-map.md#does-an-h1-event-protect-a-frame-through-close), seven cases including delayed work and a busy codec |
| `python -B build/phase-2/c1-val-encoder-20261224-001/audit.py` | `3fb61d090319` / `a133b6ebc88f` | [VAL output mode 1](research/c1-hdmi-interface-map.md#can-val-select-and-stop-the-encoder-input), two provider traces and four firmware disconnect cases |
| `python -B build/phase-2/c1-venc-output-20261224-001/audit.py` | `f66e63489a3a` / `fa3a080bf4df` | [Encoded output](research/c1-hdmi-interface-map.md#does-the-encoder-expose-completed-output), synthetic index and stream ranges and archive comparison |
| `python -B build/phase-2/c1-venc-adapter-20261224-001/audit.py` | `a34e84ecaae0` / `2f02f1e2fe8f` | [Installed HAL and adapter](research/c1-hdmi-interface-map.md#what-do-the-installed-encoder-libraries-request), four command order and HDMI port cases |

### C1 capture and selector checks

**Private offline replays, 2026-12-24.** These commands reproduced
their original exclusive JSON receipts byte for byte from the repository
root. No capture, application launch or register access on the TV.

| Command | Script / receipt SHA-256 prefixes | Scope |
|---|---|---|
| `python -B build/phase-2/c1-adapter-capture-20261224-001/audit.py` | `2b0181a44594` / `5d16dc5078a7` | [Capture dispatch](research/c1-hdmi-interface-map.md#does-the-installed-capture-command-reach-a-frame-producer) and two controls, modeled descriptors and OS helpers |
| `python -B build/phase-2/c1-cvi2-selector-20261224-001/audit.py` | `2ff6717d728a` / `e5ba1f9c00d9` | [Window 2 selector](research/c1-hdmi-interface-map.md#can-window-2-hold-the-hdmi-selector-independently), both port orders on two revision controls |
| `python -B build/phase-2/c1-memory-mode-20261224-001/audit.py` | `dfd6e9ec31a5` / `bb308cf50750` | [Memory output](research/c1-hdmi-interface-map.md#can-memory-output-avoid-the-sub-display), four writer cases and two partial general capture traces |
| `python -B build/phase-2/c1-receiver-queues-20261224-001/audit.py` | `4ae04a4231f5` / `909ec545be6c` | [Receiver capabilities](research/c1-hdmi-interface-map.md#can-the-hdmi-receiver-deliver-its-own-frame-queue), two chip controls and 13 handler tables |
| `python -B build/phase-2/c1-layout-modes-20261224-001/audit.py` | `382252f71b47` / `0646a96e3664` | [Three and four windows](research/c1-hdmi-interface-map.md#can-three-or-four-windows-supply-frames-without-sub0), both jack orders and six short controls |
| `python -B build/phase-2/c1-pbp-nd0-20261224-001/audit.py` | `160387fac5c5` / `e4254a9b811a` | [Picture-by-picture](research/c1-hdmi-interface-map.md#does-picture-by-picture-bypass-gsc1), both jack orders with modeled success and timeout |
| `python -B build/phase-2/c1-source-vtm-20261224-001/audit.py` | `8ad0b713bccc` / `9bad4e6c4755` | [Source capture](research/c1-hdmi-interface-map.md#can-either-installed-vtm-helper-consume-the-secondary-writer), six source selections |
| `python -B build/phase-2/c1-quad-vtm-20261224-001/audit.py` | `7b77532953ff` / `486209528e7d` | [QUAD capture](research/c1-hdmi-interface-map.md#can-either-installed-vtm-helper-consume-the-secondary-writer), two capacities and both jack orders |
| `python -B build/phase-2/c1-pqe-selection-20261224-001/audit.py` | `fa473f81172f` / `aa9550e3edb0` | [Embedded firmware selection](research/c1-hdmi-interface-map.md#which-embedded-image-do-the-c1-flags-select), saved flags and three controls. The separate one-use reader `selection.cjs` (`49d632faa15f`) is spent. |

### C1 dual processing replays

Private offline fixtures for the OLED55C14LB 03.53.45 reference,
2026-12-24. Run from the repository root. Each compares its result
against the original JSON receipt. The two display cases use the
unsafe-on-device SUB0 path only in emulation.

| Command | Script / receipt SHA-256 prefixes | Scope |
|---|---|---|
| `python -B build/phase-2/c1-ipp1-completion-20261224-001/audit.py` | `64b63bfd6891` / `4c490430fcb6` | [Writer rotation](research/c1-hdmi-interface-map.md#does-ipp1-completion-give-a-client-one-frame), timing and unit status controls |
| `python -B build/phase-2/c1-ipp1-freeze-20261224-001/audit.py` | `3ce64b00a1e8` / `4c0e25100482` | [Full interrupt and freeze](research/c1-hdmi-interface-map.md#can-freeze-protect-the-rotating-buffers), three selections per jack order |
| `python -B build/phase-2/c1-dual-writers-20261224-001/audit.py` | `ce8e31383cf4` / `d966a109566a` | [Two writers](research/c1-hdmi-interface-map.md#can-both-hdmi-processing-tasks-advance-independently), four schedules and eight disconnects |
| `python -B build/phase-2/c1-dual-display-20261224-001/audit.py` | `dd4b9fbba83a` / `ed5c2021e136` | [Two display readers](research/c1-hdmi-interface-map.md#can-both-display-readers-advance-together), writer comparisons, dark bits and independent removal |
| `python -B build/phase-2/c1-dual-regions-20261224-001/audit.py` | `091128b68486` / `b6a741b02667` | [Side-by-side geometry](research/c1-hdmi-interface-map.md#can-the-controller-place-the-two-hdmi-windows-side-by-side), four assignments |
| `python -B build/phase-2/c1-receiver-banks-20261224-001/audit.py` | `9c1b8dcaf705` / `1943acdeeb19` | [Receiver banks](research/c1-hdmi-interface-map.md#do-hdmi-1-and-hdmi-4-share-receiver-registers), four clock and lock cases |
| `python -B build/phase-2/c1-receiver-idle-20261224-001/audit.py` | `74ac20f548e1` / `2b84be57ca03` | [Idle controls](research/c1-hdmi-interface-map.md#can-selecting-hdmi-4-put-hdmi-1-to-sleep), two input orders per revision |
| `python -B build/phase-2/c1-receiver-scan-20261224-001/audit.py` | `947c2e860bc1` / `3423ab6a8a51` | [Startup and 5 V](research/c1-hdmi-interface-map.md#which-ports-does-o20-scan), 24 scans |
| `python -B build/phase-2/c1-receiver-power-20261224-001/audit.py` | `bb01e6363516` / `91d661f0d899` | [Power and hot plug](research/c1-hdmi-interface-map.md#does-attaching-the-second-port-power-down-the-first), four staged attachments |
| `python -B build/phase-2/c1-pair-activity-20261224-001/verify.py` | `8f1ad4274516` / `23afcca490ae` | [Original paired AVI counters](research/c1-hdmi-interface-map.md#can-we-observe-fresh-packets-on-both-hdmi-inputs), frozen `audit.py` (`1e445ccb3e0d`) and `original.awk` (`877ddeb6d75b`), four sequences and eight rejection cases per revision |
| `python -B build/phase-2/c1-pair-irq-20261224-001/audit.py` | `d97aa191d4b8` / `850375275131` | [AVI interrupt attribution](research/c1-hdmi-interface-map.md#can-one-avi-interrupt-increment-both-port-counters), two revision fixtures and both input orders |
| `python -B build/phase-2/c1-pulse-dispatch-20261224-001/audit.py` | `7c0abfd8ac07` / `f3cde319b28b` | [Interrupt dispatch](research/c1-hdmi-interface-map.md#does-the-firmware-enable-both-input-interrupts), four schedules and 28 gate controls |
| `python -B build/phase-2/c1-independent-clocks-20261224-001/audit.py` | `3cbe83baf36a` / `5855af4a30dc` | [Independent clocks](research/c1-hdmi-interface-map.md#can-the-two-input-clocks-differ), three rate pairs and a timeout control |
| `python -B build/phase-2/c1-main-event-20261224-001/audit.py` | `c6d5c49ff3df` / `f16c46e26488` | [MAIN event lifetime](research/c1-hdmi-interface-map.md#does-main-skip-every-other-input-pulse), four timing cases and option controls |
| `python -B build/phase-2/c1-ipp4-hdr-20261224-001/audit.py` | `b949a520fe66` / `a2398ef6b276` | [IPP4 M1 HDR](research/c1-hdmi-interface-map.md#does-ipp4-give-the-app-another-frame-path), 18 states with two branch controls each |
| `python -B build/phase-2/c1-nd1-capture-20261224-001/audit.py` | `8757631d0216` / `eb8ca3cb3ea7` | [ND1 capture reader](research/c1-hdmi-interface-map.md#can-nd1-read-the-secondary-hdmi-writer), 24 states with a branch control each |
| `python -B build/phase-2/c1-h1-image-source-20261224-001/audit.py` | `80cbb40d6fee` / `5afc2cb3c428` | [H1 image source](research/c1-hdmi-interface-map.md#does-the-h1-image-helper-receive-the-encoder-input-pair), four producer sequences |
| `python -B build/phase-2/c1-counter-limits-20261224-001/audit.py` | `f49292a94298` / `929ae8287703` | [Receiver counter controls](research/c1-hdmi-interface-map.md#do-avi-or-sync-counters-prove-receiver-lock), two ports and two modeled revisions |
| `python -B build/phase-2/c1-pair-publication-20261224-001/audit.py` | `cb1655467fc8` / `417bc696adc0` | [Unselected timing](research/c1-hdmi-interface-map.md#does-the-receiver-loop-publish-both-sizes-before-selection), six cold starts and loss controls |
| `python -B build/phase-2/c1-pair-unequal-20261224-001/audit.py` | `980cd5d03289` / `9013b8fd95b6` | [Unequal source sizes](research/c1-hdmi-interface-map.md#can-two-different-input-sizes-reach-the-display-together), four cold starts through display selection |
| `python -B build/phase-2/c1-pair-relock-20261224-001/audit.py` | `606f753ed382` / `aee5aec11f6b` | [Secondary loss and return](research/c1-hdmi-interface-map.md#does-hdmi-4-keep-advancing-when-hdmi-1-loses-sync), both size directions with timeout controls |
| `python -B build/phase-2/c1-browser-texture-20261224-001/audit.py` | `0e1ff25d7440` / `dd21fe500474` | [Browser texture calls](research/c1-hdmi-interface-map.md#can-the-browser-select-a-second-hdmi-texture), six player cases and two isolated initializers |
| `python -B build/phase-2/c1-vtv-planes-20261224-001/audit.py` | `3f1d17240015` / `eda026ed2741` | [VTV plane 0](research/c1-hdmi-interface-map.md#which-hdmi-input-does-vtv-return), four unequal-input cases |
| `python -B build/phase-2/c1-fpp-table-20261224-001/audit.py` | `a4be7626dd6b` / `ba996cc00e30` | [FPP table selection](research/c1-hdmi-interface-map.md#does-fpp-publish-the-secondary-writer-pool), eight runs with isolated copy controls |
| `python -B build/phase-2/c1-paired-lock-20261224-001/audit.py` | `cf8c3c50f642` / `91cc9973ccff` | [Paired lock and timing](research/c1-hdmi-interface-map.md#can-paired-status-confirm-fresh-receiver-timings), both renderers with same-clock size and rate changes |
| `python -B build/phase-2/c1-paired-vic-20261224-001/audit.py` | `8fbb03119e84` / `7b2095833205` | [AVI timing change](research/c1-hdmi-interface-map.md#what-tells-the-receiver-about-a-new-rate-at-the-same-clock), both sizes and three delivery controls |
| `python -B build/phase-2/c1-reader-cadence-20261224-001/audit.py` | `5f5241d2109f` / `2d88c371e4cd` | [Reader cadence change](research/c1-hdmi-interface-map.md#can-the-secondary-reader-change-cadence-without-stopping-main), three metadata cases |
| `python -B build/phase-2/c1-main-uhd-20261224-001/audit.py` | `2915bac60a0e` / `97afa83e5894` | [UHD MAIN and 1080p control](research/c1-hdmi-interface-map.md#does-simulated-4k-main-displace-hdmi-1), same HDMI 1 input |
| `python -B build/phase-2/c1-cvi-link-20261224-001/audit.py` | `1e236cb8f6f6` / `8d82cd5f78f5` | [CVI selector and metadata mapping](research/c1-hdmi-interface-map.md#do-the-hdmi-clock-and-data-selectors-agree), five codes and both port orders |
| `python -B build/phase-2/c1-pair-occupied-20261224-001/audit.py` | `0b99a709d06a` / `ef598e1a5fd8` | [Occupied scaler](research/c1-hdmi-interface-map.md#what-happens-when-main-occupies-the-secondary-scaler), seven states and both rate-change orders |
| `python -B build/phase-2/c1-pip-release-20261224-001/audit.py` | `9af4ca5e77ef` / `277e6bde6a7d` | [Release and reselection](research/c1-hdmi-interface-map.md#does-releasing-the-secondary-scaler-restore-hdmi-1), three polls and five controls |
| `python -B build/phase-2/c1-occupied-service-20261224-001/audit.py` | `afcd8731a759` / `535437a649c1` | [Display service transitions](research/c1-hdmi-interface-map.md#can-repeated-video-updates-clear-pip), 16 cases |
| `python -B build/phase-2/c1-scaler-power-lifecycle-20261224-001/audit.py` | `bb84da8ea206` / `6c06e047c864` | [O20 suspend and resume](research/c1-hdmi-interface-map.md#does-display-suspend-acknowledge-gsc1-shutdown), 32 modeled driver cases |
| `python -B build/phase-2/c1-hdmi-bt-pool-20261224-001/audit.py` | `b687ef828b43` / `b865573cd9ff` | [Extra HDMI pools](research/c1-hdmi-interface-map.md#do-the-extra-hdmi-allocations-protect-the-secondary-frames), 24 allocation cases and three paired delays |
| `python -B build/phase-2/c1-cvi-getter-scope-20261224-001/audit.py` | `155f8eabd0a0` / `707bb3b40335` | [CVI observation boundary](research/c1-hdmi-interface-map.md#can-the-cvi-pixel-getter-observe-hdmi-1-passively), eight cases stopping before writes |
| `python -B build/phase-2/c1-paired-clock-changes-20261224-001/audit.py` | `d03a3656de30` / `31fe3ad01abf` | [Paired signal changes](research/c1-hdmi-interface-map.md#can-link-changes-disqualify-a-paired-sample), 18 report pairs across both modeled revisions |
| `python -B build/phase-2/c1-paired-collector-20261224-001/audit.py` | `c2c3234ce474` / `005524f5b9de` | [Three collection schedules](research/c1-hdmi-interface-map.md#can-paired-samples-distinguish-simultaneous-and-alternating-traffic), synthetic C1 driver reports and fake transport |
| `python -B build/phase-2/c1-graphic-sink-20261224-001/audit.py` | `dedc0d27ec28` / `194225ec1848` | [Graphics and video roles](research/c1-hdmi-interface-map.md#can-the-graphics-scaler-acquire-hdmi-for-a-pane), twelve cases |
| `python -B build/phase-2/c1-hdmi-pad-20261224-001/audit.py` | `098dbb0a4a16` / `e895cb48244b` | [HDMI pad and graphics imports](research/c1-hdmi-interface-map.md#does-the-hdmi-output-pad-supply-a-graphics-buffer), four synthetic deliveries attempted |
| `python -B build/phase-2/c1-pair-unplug-20261224-001/audit.py` | `1691d0d17d04` / `d1bec3a0bb02` | [Receiver unplug and timed video mute](research/c1-hdmi-interface-map.md#can-losing-one-hdmi-cable-delay-the-other-picture), twelve cases |
| `python -B build/phase-2/c1-pair-cold-20261224-001/audit.py` | `92ba9318cc4f` / `f3c7d3701dcf` | [Cold receiver loop](research/c1-hdmi-interface-map.md#how-far-does-the-receiver-get-from-two-absent-cables), ten cases |
| `python -B build/phase-2/c1-pair-late-arrival-20261224-001/audit.py` | `0d307d0c3714` / `5596e8539ec9` | [Late second source](research/c1-hdmi-interface-map.md#can-a-second-input-join-an-already-running-pane), four startup sequences |
| `python -B build/phase-2/c1-pair-live-layout-20261224-001/audit.py` | `b279680c14d6` / `cff1519f674f` | [Move a centered pane](research/c1-hdmi-interface-map.md#can-a-centered-hdmi-pane-move-aside-before-its-peer-has-timing), two late-input schedules |
| `python -B build/phase-2/c1-pair-no-takeover-20261224-001/audit.py` | `b90ea25e1fa2` / `b57518eed076` | [Independent scaler requests and receiver release](research/c1-hdmi-interface-map.md#can-hdmi-1-keep-sub-when-hdmi-4-gets-main-without-a-takeover), six cases |
| `python -B build/phase-2/c1-pair-audio-20261224-001/audit.py` | `cf69b9738ec8` / `28e66410ada7` | [HDMI audio and video allocation](research/c1-hdmi-interface-map.md#does-ps5-audio-displace-either-hdmi-picture-grant), eight cases |
| `python -B build/phase-2/c1-pair-same-pipeline-20261224-001/audit.py` | `7d0786ddda26` / `35d5458cb163` | [One audio allocation across existing IDs](research/c1-hdmi-interface-map.md#can-audio-move-between-the-two-video-pipelines), four cases |
| `python -B build/phase-2/c1-pair-display-contexts-20261224-001/audit.py` | `778ae17a2d33` / `b163eac48e21` | [Two fresh display contexts](research/c1-hdmi-interface-map.md#can-one-app-open-both-display-contexts-from-idle), eight cases |
| `python -B build/phase-2/c1-pair-mute-delivery-20261224-001/audit.py` | `e60acc0850ee` / `406f19fe14b4` | [Paired mute delivery](research/c1-hdmi-interface-map.md#can-the-same-video-mute-caller-control-both-panes-independently), eight normal and sixteen delayed cases |
| `python -B build/phase-2/c1-pair-close-order-20261224-001/audit.py` | `8d57b2c38f92` / `d71162130d22` | [Close versus AV delivery](research/c1-hdmi-interface-map.md#does-disconnect-wait-for-the-av-manager-to-mute-the-pane), four service runs and sixteen delivery cases |
| `python -B build/phase-2/c1-pair-combined-grant-20261224-001/audit.py` | `cb15d8d0f261` / `8b8c04f1b3f8` | [Combined input and scaler grant](research/c1-hdmi-interface-map.md#can-one-media-grant-bind-hdmi-1-and-sub-for-the-stock-receiver), six acquisition orders and receiver choices |
| `python -B build/phase-2/c1-lock-history-20261224-001/audit.py` | `9c95ef80c355` / `4c5cfba004c9` | [Receiver configuration and timing events](research/c1-hdmi-interface-map.md#can-the-hdmi-port-count-or-timing-log-prove-overlapping-lock), eight overlap controls |
| `python -B build/phase-2/c1-pair-video-elements-20261224-001/audit.py` | `7a8184248f14` / `fa4f1a67c1be` | [HDMI input and sink creation](research/c1-hdmi-interface-map.md#can-the-hdmi-pipelines-share-a-video-element-despite-different-jacks), two allocator orders and four sharing controls |
| `python -B build/phase-2/c1-pair-driver-ports-20261224-001/audit.py` | `8aff8beb7bb0` / `f00a1004d0b0` | [Two plug-ins and receiver handles](research/c1-hdmi-interface-map.md#do-both-hdmi-plug-ins-keep-polling-their-own-hardware-ports), sixteen lifecycle cases |
| `python -B build/phase-2/c1-pair-linked-sinks-20261224-001/audit.py` | `a24d8b9aee8c` / `48a71979f88e` | [Linked ports and sink requests](research/c1-hdmi-interface-map.md#do-both-display-requests-follow-their-linked-hdmi-sources), four order cases and four crossed controls |
| `python -B build/phase-2/c1-pair-deferred-start-20261224-001/audit.py` | `0784e8986dfb` / `9a97ad3835dc` | [Queued HDMI starts](research/c1-hdmi-interface-map.md#can-a-stopped-hdmi-pane-still-compete-for-main), twelve schedules with two receiver and two display clients |
| `python -B build/phase-2/c1-pair-stop-boundary-20261224-001/audit.py` | `39b5edd53ffb` / `627232487ba8` | [Separate grants across stop](research/c1-hdmi-interface-map.md#does-a-separate-scaler-prevent-a-late-hdmi-start), twelve normal-window schedules with a simulated early HDMI 1 role |
| `python -B build/phase-2/c1-pair-video-information-20261224-001/audit.py` | `2de920ab6d38` / `57f8303b0afd` | [Receiver metadata to display](research/c1-hdmi-interface-map.md#can-each-hdmi-source-supply-its-own-video-metadata), two startup and two metadata orders with a single-port size change |
| `python -B build/phase-2/c1-pair-window-defaults-20261224-001/audit.py` | `02d3ab5ae6d8` / `05713070c4d4` | [Window defaults](research/c1-hdmi-interface-map.md#do-the-hdmi-window-modes-create-a-split-automatically), three window modes in both opening orders |
| `python -B build/phase-2/c1-pair-denied-main-20261224-001/audit.py` | `bcbfabba2141` / `3ebae921b7a1` | [Denied MAIN and delayed reconnect](research/c1-hdmi-interface-map.md#does-an-initial-main-refusal-move-hdmi-to-sub), six schedules with the saved client completion callback |
| `python -B build/phase-2/c1-pair-retry-finalize-20261224-001/audit.py` | `7bc538bda466` / `3e02f86c5e98` | [Close with an outstanding retry](research/c1-hdmi-interface-map.md#does-closing-a-stopped-hdmi-sink-retire-its-queued-retry), four sequences through the destructor's proxy finalization call |
| `python -B build/phase-2/c1-pair-unload-refs-20261224-001/audit.py` | `6fef2fe9b870` / `60c22b0e144f` | [Reference lifetime on HDMI unload](research/c1-hdmi-interface-map.md#when-does-hdmi-unload-drop-the-last-sink-reference), two cases |
| `python -B build/phase-2/c1-pair-glib-quit-20261224-001/audit.py` | `c754926b4cdb` / `efc130126372` | [GLib retry and quit order](research/c1-hdmi-interface-map.md#can-a-ready-retry-run-before-worker-shutdown), six clock positions |
| `python -B build/phase-2/c1-pair-client-finalize-20261224-001/audit.py` | `34c918b55e7d` / `af3682c0b035` | [Client finalization and ownership](research/c1-hdmi-interface-map.md#does-resource-client-finalization-block-new-scaler-requests), three positions |
| `python -B build/phase-2/c1-pair-join-retry-20261224-001/audit.py` | `3ec678ddc4bf` / `7f5d8d371b52` | [Pending retry at connector join](research/c1-hdmi-interface-map.md#can-a-retry-seize-main-during-sink-destruction), four cases |
| `python -B build/phase-2/c1-pair-switch-config-20261224-001/audit.py` | `bc03635252c6` / `4281423910d6` | [HDMI switch dispatch](research/c1-hdmi-interface-map.md#does-the-stock-switch-offer-an-hdmi-receiver-alone), eight configurations, four switch branches and pause key |
| `python -B build/phase-2/c1-pair-play-controller-20261224-001/audit.py` | `5eebbda7cf26` / `3b69e09cd101` | [HDMI controller play](research/c1-hdmi-interface-map.md#can-hdmi-play-start-the-receiver-and-skip-the-sink), open only and explicit receiver selection |
| `python -B build/phase-2/c1-pair-manager-selection-20261224-001/audit.py` | `7eb46258bd24` / `8653209d9ad8` | [TVRM replies through load and first timing](research/c1-hdmi-interface-map.md#when-does-the-stock-manager-select-the-physical-hdmi-receiver), two fresh grants |
| `python -B build/phase-2/c1-pair-shared-manager-20261224-001/audit.py` | `7628730b26d6` / `420e3cbf3aeb` | [One manager and driver through play](research/c1-hdmi-interface-map.md#does-one-manager-keep-both-hdmi-receivers-distinct-through-play), both startup orders |
| `python -B build/phase-2/c1-pair-signal-verdict-20261224-001/audit.py` | `8ed6360ed918` / `9c0832775fdd` | [Signal classification with corrected timing](research/c1-hdmi-interface-map.md#can-the-two-hdmi-plug-ins-accept-independent-1080p60-signals), 26 observations in both orders |
| `python -B build/phase-2/c1-pair-surviving-receiver-20261224-001/audit.py` | `f1cfbe987ef7` / `67565e3ed390` | [Managed unload and surviving receiver](research/c1-hdmi-interface-map.md#does-unloading-one-hdmi-receiver-restart-the-other), four cases |
| `python -B build/phase-2/c1-pair-auto-notification-20261224-001/audit.py` | `e9c794600fb0` / `45599560461b` | [Automatic data notifications](research/c1-hdmi-interface-map.md#what-do-the-automatic-callbacks-send-when-hdmi-timing-disappears), two startup orders and one timing loss per order |
| `python -B build/phase-2/c1-pair-connected-signal-20261224-001/audit.py` | `d55b9f7e1869` / `f92cac14d548` | [Connected signal changes](research/c1-hdmi-interface-map.md#does-a-timing-loss-make-the-connected-worker-reacquire-the-scaler), both startup orders |
| `python -B build/phase-2/c1-pair-late-signal-20261224-001/audit.py` | `52c4fd4774de` / `e2adc4ea2465` | [Initial timing absent](research/c1-hdmi-interface-map.md#can-one-hdmi-pane-start-while-the-other-waits-for-timing), both startup orders |
| `python -B build/phase-2/c1-pair-latest-timing-20261224-001/audit.py` | `947f18e9ae0c` / `c556d2909156` | [Pre-foreground timing changes](research/c1-hdmi-interface-map.md#which-timing-survives-when-signals-change-before-foreground), both startup orders |
| `python -B build/phase-2/c1-pair-app-visibility-20261224-001/audit.py` | `1b72878b7dd6` / `bf75830a758a` | [App lifecycle](research/c1-hdmi-interface-map.md#does-backgrounding-the-app-release-both-hdmi-paths), two subscribers and both startup orders |
| `python -B build/phase-2/c1-pair-shared-monitor-20261224-001/audit.py` | `e0bce0c29a2c` / `0a8a517401d3` | [Shared caller loss](research/c1-hdmi-interface-map.md#does-losing-one-caller-close-both-hdmi-sessions), both session mappings |
| `python -B build/phase-2/c1-pair-busy-monitor-20261224-001/audit.py` | `50fe5175b650` / `1f36c2e222a4` | [One busy session](research/c1-hdmi-interface-map.md#does-a-busy-hdmi-session-delay-the-other-close), both mappings |
| `python -B build/phase-2/c1-pair-unlock-notification-20261224-001/audit.py` | `fb37e9fc0bfc` / `8e40823945fd` | [Deferred close after switch reply](research/c1-hdmi-interface-map.md#does-the-switch-reply-trigger-the-deferred-hdmi-close), four cases |
| `python -B build/phase-2/c1-pair-switch-completion-20261224-001/audit.py` | `cdba67f8fe5f` / `0ef43c213a65` | [Switch timeout and completion](research/c1-hdmi-interface-map.md#what-bounds-the-wait-for-a-missing-hdmi-switch-reply), saved configuration and control |
| `python -B build/phase-2/c1-pair-session-open-20261224-001/audit.py` | `12a8ae980218` / `8b0b3c9725dc` | [Two pending opens](research/c1-hdmi-interface-map.md#can-one-caller-open-two-separate-hdmi-sessions), same caller and different windows |
| `python -B build/phase-2/c1-pair-backend-open-20261224-001/audit.py` | `41b635651fde` / `4d2f4d790a20` | [Backend creation arguments](research/c1-hdmi-interface-map.md#do-both-ordinary-requests-reach-hdmi-service-creation-with-separate-keys), same service instance |
| `python -B build/phase-2/c1-pair-service-records-20261224-001/audit.py` | `d8d8ee6ed58b` / `0c2088951f68` | [Watcher creation and lookup](research/c1-hdmi-interface-map.md#does-each-backend-key-get-its-own-hdmi-watcher), two keys and reuse controls |
| `python -B build/phase-2/c1-pair-open-roundtrip-20261224-001/audit.py` | `f4db38d7f471` / `9daa1dac94c0` | [DVB and HDMI open replies](research/c1-hdmi-interface-map.md#do-both-generated-opens-preserve-the-window-and-pipeline-mapping), one app with two windows |
| `python -B build/phase-2/c1-pair-switch-binding-20261224-001/audit.py` | `ae1b46763ef4` / `0f37caa96bc7` | [Pending switch requests](research/c1-hdmi-interface-map.md#do-the-two-switch-requests-reach-their-own-hdmi-watchers), both port assignments |
| `python -B build/phase-2/c1-pair-watcher-load-20261224-001/audit.py` | `bf9b4889ca9d` / `11992f9e62af` | [Watcher load payloads](research/c1-hdmi-interface-map.md#what-does-each-hdmi-watcher-send-to-its-pipeline), both assignments |
| `python -B build/phase-2/c1-pair-watcher-sink-20261224-001/audit.py` | `a44feccd1852` / `346857ab285e` | [Generated watcher data at the proxy](research/c1-hdmi-interface-map.md#do-the-watcher-window-identifiers-survive-into-the-video-connector), both assignments |
| `python -B build/phase-2/c1-pair-manager-entry-20261224-001/audit.py` | `ea34659d676d` / `7e42ca2caafc` | [Watcher through manager entry](research/c1-hdmi-interface-map.md#does-the-real-manager-entry-keep-both-generated-hdmi-requests-separate), both assignments in two guests |
| `python -B build/phase-2/c1-pair-tvrm-messages-20261224-001/audit.py` | `d73d65c53f2c` / `17b4d90daccf` | [TVRM client messages](research/c1-hdmi-interface-map.md#which-window-does-the-receiver-resource-manager-see), two startup orders |
| `python -B build/phase-2/c1-pair-reserved-window-20261224-001/audit.py` | `10954ebbee0f` / `7ed87981c987` | [Shared TVRM window](research/c1-hdmi-interface-map.md#does-sharing-the-reserved-window-replace-the-first-receiver), both orders and observer settings |
| `python -B build/phase-2/c1-pair-latest-watch-20261224-001/audit.py` | `c368e44b8a20` / `06a6bbe975b4` | [TVRM latest watch entry](research/c1-hdmi-interface-map.md#does-the-latest-watch-selection-displace-a-receiver), two startup orders |
| `python -B build/phase-2/c1-pair-owner-loss-20261224-001/audit.py` | `651243cb3f36` / `3ca12cdc1765` | [Paired receiver client loss](research/c1-hdmi-interface-map.md#which-owner-loss-releases-both-hdmi-receivers), six cases |
| `python -B build/phase-2/c1-pair-tvrm-sender-20261224-001/audit.py` | `e827daaf6de1` / `662e613af442` | [Shared TVRM sender](research/c1-hdmi-interface-map.md#do-both-hdmi-pipelines-use-the-same-tvrm-sender), both orders and six outbound calls per order |
| `python -B build/phase-2/c1-pair-second-denied-20261224-001/audit.py` | `e3529856cf36` / `f07d43d5dbe9` | [Failed second receiver load](research/c1-hdmi-interface-map.md#does-a-failed-second-receiver-load-interrupt-the-first-signal), both orders |
| `python -B build/phase-2/c1-pair-retry-grant-20261224-001/audit.py` | `62831f12853a` / `54dde1d3e178` | [Retry after receiver refusal](research/c1-hdmi-interface-map.md#can-the-failed-pipeline-accept-a-second-receiver-request), both startup orders |
| `python -B build/phase-2/c1-pair-watcher-retry-20261224-001/audit.py` | `08baf051b8ae` / `7e0e07ce7a16` | [Watcher retry after a load error](research/c1-hdmi-interface-map.md#does-a-new-switch-retry-the-same-watcher-after-a-load-error), both assignments |
| `python -B build/phase-2/c1-pair-still-control-20261224-001/audit.py` | `b55c577ecd55` / `1fa636b8fc5f` | [Still control dispatch](research/c1-hdmi-interface-map.md#can-the-still-capture-command-return-a-secondary-frame), two payloads |
| `python -B build/phase-2/c1-pair-source-without-sink-20261224-001/audit.py` | `1afd2d9ad2ba` / `eb3ed8e86cbd` | [Missing HDMI 1 sink in simulation](research/c1-hdmi-interface-map.md#can-hdmi-1-keep-sampling-timing-if-its-video-sink-is-missing), both startup orders |
| `python -B build/phase-2/c1-pair-ready-stop-20261224-001/audit.py` | `0764808e5d53` / `e9c5fbf40372` | [Ready transition](research/c1-hdmi-interface-map.md#can-the-hdmi-ready-transition-stop-the-display-element-alone), both startup orders |
| `python -B build/phase-2/c1-pair-watcher-pause-20261224-001/audit.py` | `99422c9069a3` / `5c94d41fafe6` | [Watcher play and pause fields](research/c1-hdmi-interface-map.md#does-watcher-pause-preserve-hdmi-1-timing), both orders |
| `python -B build/phase-2/c1-pair-window-event-20261224-001/audit.py` | `96cd7767b768` / `4fd3fb7e7e0b` | [Window event and scaler ownership](research/c1-hdmi-interface-map.md#can-a-window-size-event-release-the-hdmi-1-scaler), both orders |
| `python -B build/phase-2/c1-pair-policy-timing-20261224-001/audit.py` | `593bdfbcfdcd` / `0783ba6409fe` | [MAIN transfer with both HDMI elements](research/c1-hdmi-interface-map.md#does-the-receiver-losing-main-still-report-fresh-timing), both orders |
| `python -B build/phase-2/c1-pair-late-role-20261224-001/audit.py` | `e0e3173c7a34` / `2c39df7fc138` | [Secondary role after MAIN transfer](research/c1-hdmi-interface-map.md#can-the-displaced-pane-use-a-late-secondary-role), both orders |
| `python -B build/phase-2/c1-pair-late-display-20261224-001/audit.py` | `3e6b6edc9222` / `16bcb3a37968` | [Reused video context after transfer](research/c1-hdmi-interface-map.md#does-video-output-reuse-the-old-window-on-sub0), four cases |
| `python -B build/phase-2/c1-pair-transfer-unload-20261224-001/audit.py` | `4de9ef21c58a` / `66da118af593` | [Transfer then unload either pane](research/c1-hdmi-interface-map.md#which-scaler-does-unload-release-after-the-transfer), four cases |
| `python -B build/phase-2/c1-pair-connected-move-20261224-001/audit.py` | `7640ecdb8f91` / `133bca6c2919` | [Connected move before starting peer](research/c1-hdmi-interface-map.md#can-a-connected-hdmi-child-move-off-main-before-its-peer-starts), both orders |
| `python -B build/phase-2/c1-pair-worker-exit-20261224-001/audit.py` | `c5632de0e332` / `8694eff2cca9` | [Timing worker completion and expiry](research/c1-hdmi-interface-map.md#does-receiver-close-require-a-completed-timing-worker), four cases |
| `python -B build/phase-2/c1-pair-displaced-pause-20261224-001/audit.py` | `5d02df093dd2` / `3d86b84cd4ef` | [Pause and complete the displaced worker](research/c1-hdmi-interface-map.md#can-the-displaced-pane-stay-selected-after-a-completed-pause), both orders |
| `python -B build/phase-2/c1-pair-stop-dispatch-20261224-001/audit.py` | `f89137441438` / `530115bf6e42` | [UTP stop and pause through provider dispatch](research/c1-hdmi-interface-map.md#does-the-utp-provider-translate-stop-into-pause), both assignments |
| `python -B build/phase-2/c1-pair-stop-close-20261224-001/audit.py` | `db2a2148abea` / `847799f8887d` | [Stop result and close to original watcher](research/c1-hdmi-interface-map.md#can-close-reach-the-hdmi-watcher-after-a-negative-stop-reply), both assignments |
| `python -B build/phase-2/c1-pair-pending-stop-20261224-001/audit.py` | `0bdb77e3b201` / `b7767ea224a2` | [Pending stop and direct peer close](research/c1-hdmi-interface-map.md#can-a-pending-stop-prevent-close-from-reaching-hdmi), both assignments |
| `python -B build/phase-2/c1-pair-final-reference-20261224-001/audit.py` | `ff02be03fcba` / `c25d0f7845e4` | [Direct close without retaining the sink](research/c1-hdmi-interface-map.md#does-final-sink-destruction-release-the-scaler-before-the-receiver), four cases |
| `python -B build/phase-2/c1-pair-client-destroy-20261224-001/audit.py` | `1036160b546e` / `2495548e1420` | [Resource client destruction after release](research/c1-hdmi-interface-map.md#does-the-video-resource-destructor-retry-a-lost-release), eight cases |
| `python -B build/phase-2/c1-vtm-dump-location-20261224-001/audit.py` | `d038f779f086` / `a0968c9226dd` | [Dump location at startup](research/c1-hdmi-interface-map.md#can-the-stock-dump-location-select-hdmi-1-at-startup), six refusals, eight selections and two controls |
| `python -B build/phase-2/c1-vtm-live-location-20261224-001/audit.py` | `2dcc2f3383be` / `6f2f878e67bc` | [Late dump location](research/c1-hdmi-interface-map.md#can-a-later-dump-location-update-switch-ipp3-to-cvi2), eight updates and two controls |
| `python -B build/phase-2/c1-quad-index-20261224-001/audit.py` | `faccfb7ed631` / `0fa924c4c250` | [QUAD frame indices](research/c1-hdmi-interface-map.md#does-quad-device-1-track-the-ipp1-buffer-index), four marker controls and four writer comparisons |
| `python -B build/phase-2/c1-quad-properties-20261224-001/audit.py` | `300993b95796` / `c8bc60b76a69` | [QUAD frame properties](research/c1-hdmi-interface-map.md#does-quad-device-1-return-the-ipp1-buffer-pairs), marker and timeout controls and four writer comparisons |
| `python -B build/phase-2/c1-quad-wait-20261224-001/audit.py` | `980e65a6641e` / `9018af3acd19` | [QUAD wait with and without a wake](research/c1-hdmi-interface-map.md#does-a-successful-quad-wait-prove-a-frame-arrived), four cases |
| `python -B build/phase-2/c1-quad-wake-20261224-001/audit.py` | `adceaae91a75` / `1a2bd0a557d8` | [QUAD interrupt routing](research/c1-hdmi-interface-map.md#does-the-o20-interrupt-wake-quad-device-1), 36 cases |
| `python -B build/phase-2/c1-vt-frame-origin-20261224-001/audit.py` | `687ea2cd60fd` / `57a2252110af` | [VT source queue](research/c1-hdmi-interface-map.md#which-writer-completes-buffers-in-the-vt-source-queue), four cases with 48 completed indices |
| `python -B build/phase-2/c1-vt-display-queue-20261224-001/audit.py` | `db16e30b6eb5` / `b37bc9f91534` | [VT display queue](research/c1-hdmi-interface-map.md#does-display-feedback-complete-an-ipp1-buffer), four cases with duplicate suppression |
| `python -B build/phase-2/c1-vt-cvi3-transfer-20261224-001/audit.py` | `803dc69f62c0` / `cea09648b45d` | [CVI3 during MAIN replacement](research/c1-hdmi-interface-map.md#can-cvi3-keep-the-first-hdmi-selection-when-main-changes), four cases |
| `python -B build/phase-2/c1-vt-hdmi-flags-20261224-002/audit.py` | `6a9db2ee9420` / `e5b9b08aefa9` | [MAIN flags](research/c1-hdmi-interface-map.md#does-1080p-hdmi-request-cvi3-automatically), two ports and two VT starts per port |
| `python -B build/phase-2/c1-vt-cvi3-clock-20261224-001/audit.py` | `76a3d60a5aea` / `764f8acac22c` | [CVI3 data and clock](research/c1-hdmi-interface-map.md#does-the-cvi3-clock-stay-with-the-first-jack), eight comparisons |
| `python -B build/phase-2/c1-gps-lock-20261224-001/audit.py` | `62c4de66f528` / `1726dc241ab5` | [GPS lock](research/c1-hdmi-interface-map.md#can-a-gps-lock-hold-an-ipp1-frame), four cases |
| `python -B build/phase-2/c1-gps-input-20261224-001/audit.py` | `ba4288250762` / `021610db0974` | [GPS input](research/c1-hdmi-interface-map.md#where-does-the-gps-manager-get-its-frame-addresses), twelve cases and HDMI row controls |
| `python -B build/phase-2/c1-gps-kernel-start-20261224-001/audit.py` | `7a8a62ff8e00` / `58c30bf7a23b` | [GPS kernel starts](research/c1-hdmi-interface-map.md#do-normal-gps-starts-change-the-input-record-source), eight selections in both orders |
| `python -B build/phase-2/c1-vdec-gps-ring-20261224-001/audit.py` | `81f64359e694` / `5b2b49ea8703` | [Decoder display ring](research/c1-hdmi-interface-map.md#does-the-decoder-publish-a-matching-gps-ring), 65 writes, five direct controls and six paired checks |
| `python -B build/phase-2/c1-vdec-gps-caller-20261224-001/audit.py` | `397e2fb3a4fa` / `2c8e57d7fb6c` | [Display frame caller](research/c1-hdmi-interface-map.md#which-caller-supplies-the-decoder-ring-pair), 36 combinations |
| `python -B build/phase-2/c1-vdec-vo-input-20261224-001/audit.py` | `191cd7ab1344` / `c07d2848043d` | [Picture submission](research/c1-hdmi-interface-map.md#can-write_picture-acquire-an-hdmi-frame), twelve marker controls |
| `python -B build/phase-2/c1-vdec-read-event-20261224-001/audit.py` | `3248fda34a0f` / `70090d23f6f9` | [Decoder read notification](research/c1-hdmi-interface-map.md#does-the-decoder-report-read-completion-for-channel-3), 64 masks and 18 delivery cases |
| `python -B build/phase-2/c1-vdec-ack-source-20261224-001/audit.py` | `5e80faa4dffc` / `5c0cdf73497a` | [Decoder ACK sender](research/c1-hdmi-interface-map.md#does-either-hdmi-row-send-the-decoder-read-event), two HDMI orders with decoder and GPS controls |
| `python -B build/phase-2/c1-lne-input-20261224-001/audit.py` | `d573bdda591c` / `f9d5461b97d9` | [LNE queue and scheduler](research/c1-hdmi-interface-map.md#does-the-lne-scheduler-take-an-ipp1-frame), 16 cases |
| `python -B build/phase-2/c1-lne-input-owner-20261224-001/audit.py` | `e16b7d55dce4` / `191aac8ad357` | [LNE input origin](research/c1-hdmi-interface-map.md#who-fills-the-lne-input-buffer), four cases |
| `python -B build/phase-2/c1-cvi-sub-freeze-20261224-001/audit.py` | `5d87e5d07046` / `2a6a27a10dce` | [CVI and sub-scaler freeze](research/c1-hdmi-interface-map.md#can-the-cvi-or-sub-scaler-freeze-hold-ipp1), eight requests and four controls |
| `python -B build/phase-2/c1-pe-pixel-origin-20261224-001/audit.py` | `b385e4c461e5` / `e850ca647fb2` | [Picture enhancement readout](research/c1-hdmi-interface-map.md#can-the-picture-enhancement-reader-isolate-cvi2), 23 selections |
| `python -B build/phase-2/c1-ipp1-pool-refs-20261224-001/audit.py` | `18b9c24d05f1` / `f2f07bf02f27` | [IPP1 pool references](research/c1-hdmi-interface-map.md#how-does-the-writer-find-the-secondary-pool), two jack orders and six field controls |
| `python -B build/phase-2/c1-ipp1-wait-status-20261224-001/audit.py` | `82bf4575f135` / `6f8375d3f1bf` | [IPP1 wait status](research/c1-hdmi-interface-map.md#does-the-ipp1-wait-callback-mark-a-finished-frame), 16 cases |
| `python -B build/phase-2/c1-ipp1-slot-order-20261224-001/audit.py` | `8105b9dd5d50` / `e63cb28b896f` | [IPP1 slot order](research/c1-hdmi-interface-map.md#does-the-ipp1-slot-history-prove-a-frame-finished), two startup sequences and six final updates |
| `python -B build/phase-2/c1-ipp1-getter-callers-20261224-001/audit.py` | `05c80aab11bd` / `59b12bd389b2` | [IPP1 getter callers](research/c1-hdmi-interface-map.md#do-the-ipp1-address-getters-have-another-direct-caller), direct calls and aligned pointers |
| `python -B build/phase-2/c1-sre-layout-switch-20261224-001/audit.py` | `46514c176cbd` / `14dc7be0e472` | [SRE and GSC1 transition](research/c1-hdmi-interface-map.md#can-a-previous-layout-keep-feeding-gsc1), eight schedules plus register identity controls |
| `python -B build/phase-2/c1-writer-join-main-20261224-001/audit.py` | `6725990eca86` / `4544c32c83ec` | [Clean writer join](research/c1-hdmi-interface-map.md#does-a-clean-writer-join-disturb-main), two jack orders against MAIN-only controls |
| `python -B build/phase-2/c1-layout-callers-20261224-001/audit.py` | `841731f358b4` / `59da52ecf4b1` | [Layout caller search](research/c1-hdmi-interface-map.md#who-requests-the-quad-and-triple-layouts-on-the-c1), 41 distinct ARM32 inputs |
| `python -B build/phase-2/c1-layout-return-20261224-001/audit.py` | `daf8fea18f62` / `24b929fc8457` | [Quad mode result](research/c1-hdmi-interface-map.md#does-quad-mode-success-confirm-the-whole-request), 12 cases |
| `python -B build/phase-2/c1-layout-off-20261224-001/audit.py` | `25489de21134` / `dd9954dc7a5f` | [Partial layout shutdown](research/c1-hdmi-interface-map.md#which-layout-command-stops-ipp1-updates), ten cases |
| `python -B build/phase-2/c1-de-layout-close-20261224-001/audit.py` | `f6aa42e29dff` / `15590dff554e` | [Display engine close](research/c1-hdmi-interface-map.md#does-closing-the-display-engine-file-clear-the-writer), eight cases |
| `python -B build/phase-2/c1-multi-source-input-20261224-001/audit.py` | `06ed41880409` / `e5ea58d1b9ee` | [Multi-window selectors](research/c1-hdmi-interface-map.md#does-the-multi-window-source-selector-route-a-second-hdmi-jack), eight kernel and sixteen firmware cases |
| `python -B build/phase-2/c1-layout-kernel-requests-20261224-001/audit.py` | `202dc8323076` / `434a42f69524` | [Kernel mode wrappers](research/c1-hdmi-interface-map.md#can-the-kernel-quad-or-vsc-wrapper-start-the-independent-writer), three quad and 63 VSC cases |
| `python -B build/phase-2/c1-ipp1-close-order-20261224-001/audit.py` | `c7c874150d55` / `673507de52a4` | [IPP1 close order](research/c1-hdmi-interface-map.md#does-ipp1-close-check-picture-end-before-clearing-the-pool), eight cases |
| `python -B build/phase-2/c1-ipp1-end-gap-20261224-001/audit.py` | `0c96bf71dad9` / `d579a998bdb6` | [IPP1 end across restart](research/c1-hdmi-interface-map.md#can-a-late-ipp1-end-event-identify-a-retired-frame), 12 cases |
| `python -B build/phase-2/c1-pe-layout-20261224-001/audit.py` | `24a5bc906c51` / `dd75d650ae52` | [Adapter picture update](research/c1-hdmi-interface-map.md#does-the-adapter-send-a-picture-update-in-quad-mode), 12 cases |
| `python -B build/phase-2/c1-layout-kernel-state-20261224-001/audit.py` | `d1bd09bb68cf` / `1fdcb9ca87f5` | [Layout readbacks](research/c1-hdmi-interface-map.md#can-the-layout-getters-confirm-shutdown), 60 sequences |
| `python -B build/phase-2/c1-layout-source-retention-20261224-001/audit.py` | `f88118b7474f` / `71877d21970e` | [PiP after incomplete stop](research/c1-hdmi-interface-map.md#can-a-later-pip-request-display-the-previous-writer), 12 branches |
| `python -B build/phase-2/c1-layout-source-change-20261224-001/audit.py` | `dac7f1cb4951` / `366fbe42ac07` | [Source change order](research/c1-hdmi-interface-map.md#can-a-previous-address-reach-gsc1-after-source-selection), ten branches |
| `python -B build/phase-2/c1-input-pulse-routing-20261224-001/audit.py` | `0bbeaf201b84` / `0ce6fcd9dd79` | [Input routing startup](research/c1-hdmi-interface-map.md#does-startup-select-distinct-interrupt-pulse-sources), four option patterns and both HDMI orders |
| `python -B build/phase-2/c1-sync-options-20261224-001/audit.py` | `d8bbc720a5e3` / `0e6dbac9e0c1` | [Sync options](research/c1-hdmi-interface-map.md#can-hdmi-setup-override-the-independent-sync-selections), startup, 21 controls and two sessions |
| `python -B build/phase-2/c1-hdmi-clock-drift-20261224-001/audit.py` | `2a268bb6c9ea` / `f24dfbb6baa2` | [Fractional clock drift](research/c1-hdmi-interface-map.md#can-the-clean-writer-stay-independent-as-the-clocks-drift), two 17-second comparisons |
| `python -B build/phase-2/c1-clock-rate-cache-20261224-001/audit.py` | `6e4ecca5d7fc` / `2eaa855b0910` | [Clock cache](research/c1-hdmi-interface-map.md#does-a-small-clock-change-refresh-both-format-messages), both rate assignments |
| `python -B build/phase-2/c1-live-rate-fields-20261224-001/audit.py` | `e59444abced7` / `a682e86918ef` | [Rate field controls](research/c1-hdmi-interface-map.md#do-the-writers-follow-a-clock-change-without-a-new-format), four comparisons with retained messages |
| `python -B build/phase-2/c1-input-detection-20261224-001/audit.py` | `c73c39e58e0e` / `c5d082a73a8d` | [CVI signal detection](research/c1-hdmi-interface-map.md#which-signal-bits-let-hdmi-1-start-writing), 32 combinations |
| `python -B build/phase-2/c1-input-detector-owners-20261224-001/audit.py` | `5f610ca2f026` / `a8dd75cbed2f` | [Detector setup](research/c1-hdmi-interface-map.md#does-the-c1-driver-enable-cvi2-signal-detection), kernel and image A references |
| `python -B build/phase-2/c1-input-table-20261224-001/audit.py` | `be728485c1c1` / `eac3b496a3a4` | [Second CVI table](research/c1-hdmi-interface-map.md#does-the-second-cvi-table-set-the-enable), nine CVI2 references |
| `python -B build/phase-2/c1-input-counter-recovery-20261224-001/audit.py` | `d78e570f93e0` / `34a7803e59e2` | [Counter recovery](research/c1-hdmi-interface-map.md#can-hdmi-1-resume-writing-without-another-format-message), nine intervals after a single join |
| `python -B build/phase-2/c1-input-gap-stop-20261224-001/audit.py` | `c48019106bd9` / `74700ee20f24` | [Stalled versus closed](research/c1-hdmi-interface-map.md#can-a-temporary-stall-look-like-a-closed-writer), five stop sequences during counter loss |
| `python -B build/phase-2/c1-input-debug-status-20261224-001/audit.py` | `c89357439fbb` / `cfd2a3d901ff` | [Debug getter](research/c1-hdmi-interface-map.md#does-the-debug-getter-expose-the-writer-mask), nine kernel calls and image A load candidates |
| `python -B build/phase-2/c1-input-host-status-20261224-001/audit.py` | `2cb96c6e30c7` / `ca7ba0dacb9b` | [Host error reporting](research/c1-hdmi-interface-map.md#can-kernel-error-reporting-identify-a-stalled-hdmi-1-writer), three display states and one MAIN control |
| `python -B build/phase-2/c1-input-status-collision-20261224-001/audit.py` | `1e40f99f90a9` / `6b9e74ca9330` | [Status ambiguity](research/c1-hdmi-interface-map.md#can-the-full-mute-and-firmware-readings-confirm-a-stop), eight partial stop combinations |
| `python -B build/phase-2/c1-input-source-sync-20261224-001/audit.py` | `a65e863a4416` / `5a88e465129b` | [Source sync](research/c1-hdmi-interface-map.md#does-source-sync-deliver-an-ipp1-frame), two registrations and six callback runs |
| `python -B build/phase-2/c1-input-dma-event-20261224-001/audit.py` | `198b9d38fa4d` / `9f854c827774` | [MCU DMA wake](research/c1-hdmi-interface-map.md#what-does-the-mcu-dma-notification-acknowledge), interrupt and no-interrupt controls |
| `python -B build/phase-2/c1-input-command-order-20261224-001/audit.py` | `a9a4234f196e` / `651c50a4ae0f` | [Stop notification order](research/c1-hdmi-interface-map.md#does-the-mcu-acknowledge-a-stop-after-processing-it), 12 packet deliveries |
| `python -B build/phase-2/c1-input-followup-reply-20261224-001/audit.py` | `fa9e7f95bec0` / `57ac0c00f4ba` | [Overlapping requests](research/c1-hdmi-interface-map.md#can-a-window-reply-follow-a-stop-already-in-progress), six stop and reply sequences |
| `python -B build/phase-2/c1-input-reply-order-20261224-001/audit.py` | `774f45cef306` / `6e5603e05b53` | [Reply matching](research/c1-hdmi-interface-map.md#how-does-the-kernel-select-a-queued-window-reply), four queue sequences |
| `python -B build/phase-2/c1-input-stop-during-wait-20261224-001/audit.py` | `0fc998cbae8b` / `614d9a12f94d` | [Stop during a wait](research/c1-hdmi-interface-map.md#what-if-the-stop-arrives-inside-the-ipp1-picture-wait), 32 timing cases |
| `python -B build/phase-2/c1-input-wait-scheduler-20261224-001/audit.py` | `e3b4e1a15746` / `861cbc75ca2e` | [Wait scheduling](research/c1-hdmi-interface-map.md#can-the-scheduler-select-the-command-loop-inside-the-wait), 24 ready-state and command combinations |
| `python -B build/phase-2/c1-input-window-before-timeout-20261224-001/audit.py` | `9b37b2241462` / `fda5e5d367ec` | [Reply before timeout](research/c1-hdmi-interface-map.md#can-a-complete-window-reply-precede-the-last-ipp1-writes), 12 two-command schedules |

The December 25 follow-up uses the same pinned inputs. Run each private
script from the repository root in PowerShell. All five immutable replays
passed on December 25.

| Command | Script / receipt SHA-256 prefixes | Scope |
|---|---|---|
| `python -B build/phase-2/c1-input-wake-20261225-001/audit.py` | `c7585590e0e9` / `f282493129f5` | [Initialized wake control](research/c1-hdmi-interface-map.md#does-the-next-input-start-wake-the-waiting-writer), 20 cases |
| `python -B build/phase-2/c1-input-wake-20261225-001/stop.py` | `4af91423e972` / `8b10065a6daf` | [Stop and freeze during wait](research/c1-hdmi-interface-map.md#can-a-stop-prevent-the-write-already-waiting-for-an-input), 60 cases |
| `python -B build/phase-2/c1-frame-review-20261225-001/audit.py` | `e0e0d604e22b` / `2ca038bc4b65` | [Frame-delay cache](research/c1-hdmi-interface-map.md#can-a-secondary-frame-delay-readback-establish-a-hold), eight host sequences and 20 firmware branches |
| `python -B build/phase-2/c1-input-status-getters-20261225-001/audit.py` | `db941cbf7e23` / `ed31172d8ffe` | [Status callbacks](research/c1-hdmi-interface-map.md#do-the-system-and-source-status-getters-confirm-completion), 30 cases |
| `python -B build/phase-2/c1-input-wake-20261225-001/reply.py` | `7bc94ca9ee6c` / `e40b92b49821` | [Corrected reply integration](research/c1-hdmi-interface-map.md#does-the-corrected-control-still-allow-a-reply-before-the-last-stores), 12 cases |

Stages 300–308 are consolidated in the firmware map, from the
[older ACB selector](research/c1-hdmi-interface-map.md#can-the-older-acb-selector-reach-the-c1-hdmi-player)
through the [browser cleanup checks](research/c1-hdmi-interface-map.md#does-each-browser-hdmi-player-send-its-own-close)
and [LS2 deadline](research/c1-hdmi-interface-map.md#does-ls2-add-a-default-timeout-for-stop).
The replay sections record private scripts, receipt hashes and simulation limits.
The saved `timers.py` and `deadline.py` checks each passed twice. These are
offline evidence checks, with no application build, package or TV test.

`npm.cmd --offline run lint` and `git diff --check` passed.
`npm.cmd --offline run test:hdmi-evidence` passed 32/32 outside the
sandbox after Git's AWK runtime failed to start inside it. All tests used
synthetic inputs. Native builds, packaging and application playback checks
were not repeated because only research records and private replays changed.

No application source, package or installed artifact changed. No TV access,
power action, dev server or picture trial. These replays cannot establish
physical lock, DMA completion, pixel motion or safe reuse.

For stages 246–294, the private offline scripts above reproduced their
saved results. `npm.cmd --offline run lint` and `git diff --check` passed.
The [decoder file read](device-tests/c1-journal.md#decoder-file-for-the-gps-trace)
was separate. No app build, package change or picture trial.

The [paired filter](../scripts/c1-hdmi-pair-activity.awk) has LF SHA-256
`bf34500f2c45e247163fbec855c8a96e241b823e20751e14e4987f9f2c4e71cf`.
`npm.cmd --offline run test:hdmi-evidence` passed 32/32 including
[port order, link changes, cancellation and closure](../tests/host/hdmi-receiver-decoder.test.cjs).
The Windows sandbox could not load Git's AWK runtime (error 623).
The paired replay and the suite passed outside it. No device connection.

### C1 shared HDMI context

For the [TV Enhancer comparison](research/c1-hdmi-interface-map.md#can-the-tv-enhancer-inset-leave-main-free),
run `python -B build/phase-2/c1-context-only-display-20261225-001/mathcheck.py`
from the repository root. Substitute each script below to verify its
private receipt. All five matched twice on the host. The corrected
replay enables ARM floating point for crop calculations and uses
the stage 223 connector payloads (`0a3869d8c88e`).

| Script / receipt | SHA-256 prefixes | Scope |
|---|---|---|
| `audit.py` / `initial.json` | `d02f4b507f7b` / `d2b61b972836` | Original comparison including simulator stops |
| `mathcheck.py` / `resolved.json` | `722b1562dac0` / `c68fa3686538` | 12 corrected display cases |
| `firstformat.py` / `firstformat.json` | `8a7be6063b20` / `4bd8acce56b6` | First valid format before or after MAIN disconnect |
| `peerexit.py` / `peerexit.json` | `efac029f789d` / `0b3336b64744` | Four HDMI 4 departures |
| `decoder.py` / `decoder.json` | `66da86acfe90` / `d3bf2b9e9301` | Two incomplete VDEC controls |

Run `python -B build/phase-2/c1-context-delayed-exit-20261225-001/delayed.py`
for the late MAIN disconnect (`d5ac0b2b74cd` / `897f61b6cc4d`). Substitute
`shared.py` for both orders with one app ID (`78ac29b774c1` / `da57532c94ce`).
Use `mode.py` there to compare the upstream SUB0 `outputMode` in the
ordinary same-app order (`632fb1036207` / `f26969738ef5`).
For the earlier saved sink and grant comparison, run
`python -B build/phase-2/c1-inset-receipt-comparison-20261225-001/verify.py`
(`964edbd824d9`, `summary.json` `8bc57312d2b9`). It reads archived JSON only.

For the [ten AV mute cases](research/c1-hdmi-interface-map.md#which-target-gets-the-mute-when-hdmi-1-leaves-main),
run `python -B build/phase-2/c1-context-av-20261225-001/audit.py`
(script `08c90c2496f5`, receipt `39e1e4ca75ec`).

### C1 SUB0 handoff replay

**Private offline replay, 2026-12-22.** From the repository root, the
following commands reproduced the [waiting client results](research/c1-hdmi-interface-map.md#does-firmware-block-a-new-sub0-owner-after-client-loss)
byte for byte.

~~~powershell
$handoff = 'build/phase-2/c1-sub0-handoff-20261221-001'
python -B "$handoff/service.py" 0 1
python -B "$handoff/service.py" 3 1
python -B "$handoff/service.py" 0 0
python -B "$handoff/handoff.py"
~~~

Arguments select the hardware port and simulated reset failure.
`service.py` (`7ac302153413`) continues the pinned [admission fixture](#sub0-admission-replay)
past the old stop. Its receipt SHA-256 prefixes in command order are
`39265277ee43`, `628da799c147`, `9cb3e39a333c`. The guest models
the waiting client's connect request and mailbox returns.
`handoff.py` (`d37b211799fc`) consumes those receipts with the
[ownership fixture](#c1-sub0-ownership-replay), removing image B's two
stop addresses from the image A interpreter. Twelve cases covered
three starting positions, three command sequences and a zero-region
control. The guest suppresses the fixture's automatic completion
interrupt during the handoff updates. Receipt `f406c53399d9`.
All receipts used exclusive creation with `--record`. No app build,
TV access or physical input change.

### C1 SUB0 pool replay

**Private offline replay, 2026-12-21.** From the repository root,
`python -B build/phase-2/c1-sub0-pool-20261221-001/pool.py`
reproduced the [pool findings](research/c1-hdmi-interface-map.md#can-sub0-have-a-permanent-exclusive-pool)
byte for byte. SHA-256 prefixes are `ea35eca1f44a` for the script
and `573428e7d658` for the exclusive `--record` receipt. The replay
pins the kernel and symbol index and imports the pinned buffer fixture.
Three boot cases cover successful and failed modeled HMA calls.
Eight firmware allocator calls compare the saved default layout with
the kernel-generated tag. Existing SUB0 descriptors remain populated
during each second allocation. Firmware memory, input and scheduling
use the previous guest model. No TV access, build or deployment.

### C1 SUB0 ownership replay

**Private offline replay, 2026-12-21.** From the repository root,
`python -B build/phase-2/c1-sub0-kernel-ownership-20261221-001/ownership.py`
reproduced the [ownership results](research/c1-hdmi-interface-map.md#can-the-kernel-own-sub0-until-reuse-is-safe)
byte for byte. SHA-256 prefixes are `936a7dbfffe8` for the script and
`c1c7ca248f5c` for the receipt created once with `--record`.
Four ARM64 file release cases used the saved kernel and symbol index
from the [trace audit](#sub0-trace-audit). Six independent reopen
schedules and three continuous controls used the [buffer replay](#sub0-buffer-replay)
with image A's own layout initializer. The original fixture served as
an address validation control. No app build, device or live IPC.

### G4 HDMI cleanup

**Private offline replay, 2026-12-21.** From the repository root,
`python -B build/phase-2/g4-hdmi-cleanup-20261221-001/cleanup.py`
reproduced the [G4 results](research/c1-hdmi-interface-map.md#can-the-c1-reuse-g4-hdmi-cleanup)
byte for byte. SHA-256 prefixes are `844a48ac49e5` for the script
and `1727636e11a0` for the receipt created once with `--record`.
Keep the original G4 03.11.20 extraction and private inputs. The G4
`etc/umediaserver/umediaserver_resource_config.txt:289–299`
(`d52ad3c5d123`) lists one SUB_SCALER and one SUB_SCALER2. We supplied
one SUB_SCALER[0] for the nonempty video case. The C1 has a different
allocation.

Nine cases used Unicorn ARM guests with modeled objects, matching
event, status, locks, logging, GLib scheduling, containers, data copies,
JSON and display transport. The loss case supplies the registered
callback and connection lookup. The server and video cases stop at
the release calls. No live IPC, TV access or application build.

### SUB0 trace audit

**Private offline audit, 2026-12-21.** From the repository root,
`python -B build/phase-2/c1-sub0-transactions-20261221-001/audit.py`
reproduced the [trace inventory and direct branch checks](research/c1-hdmi-interface-map.md#do-we-have-a-gsc1-transaction-trace)
byte for byte. SHA-256 prefixes are `c53654e42b78` for the script,
`2689dd9911bc` for the exclusive `--record` receipt and `5c457fdffebe`
for the kernel symbol index. The receipt pins the 120,978,134 bytes
of selected records by path and content hashes. Scope covered saved
logs, reports, text, binary and extensionless candidates in the two
phase folders, reports and workspace attachments. It excluded G4,
dependencies and executable images. The kernel was checked separately.
No live tracing, package or application build.

### SUB0 flush replay

**Private offline replay, 2026-12-21.** From the repository root,
`python -B build/phase-2/c1-sub0-flush-20261221-001/flush.py`
reproduced the [flush results](research/c1-hdmi-interface-map.md#does-a-frame-buffer-flush-retire-sub0)
byte for byte. SHA-256 prefixes are `31ab7b0328f5` for the script and
`8c533554be2e` for `results.json`, created once with `--record`.
The guest checks firmware accesses and address selection. It simulates
no memory transfers by the display hardware. No TV access or build.

### SUB0 reader checks

**Private offline replay, 2026-12-21.** From the repository root,
`python -B build/phase-2/c1-sub0-reader-20261221-001/reader.py`
reproduced [the reader results](research/c1-hdmi-interface-map.md#can-gsc1-confirm-the-last-sub0-read)
byte for byte. The original invocation with `--record` created
`results.json` exclusively. Preserve that file. SHA-256 prefixes
are `303253cf538c` for the script and `1173109d18b9` for the receipt.

Seven O20 monitor cases exercised the saved kernel formatter with
modeled chip identity, initialization, wait, mappings, output and
counter samples. Four image A cases seeded both read controls and
masked GSC1 END. Five interrupt cases per processor image supplied
status, mask and mode flags. All 21 passed. No device I/O, monitor
activation, application change or package build.

### SUB0 buffer replay

**Private offline checks, 2026-12-20.** [Results and image A offsets](research/c1-hdmi-interface-map.md#sub0-buffer-use-and-close).
Run from the repository root in PowerShell with the original private inputs.

~~~powershell
$probe = 'build/phase-2/c1-sub0-retire-20261220-001'
python -B "$probe/matrix.py"
python -B "$probe/contend.py" media-first
python -B "$probe/contend.py" display-first
~~~

The replay reproduced all three display schedules and twelve teardown
and control cases byte for byte. `results.json` is 678,684 bytes,
SHA-256 `1b67e7fa7a979c1057f6fbe3c50ab51c5932601a213f740bf038bc5f7a61935d`.
Local `teardown.py` and `matrix.py` prefixes are `de1eae1a703c` and
`9a79381fa466`. The interpreter extends the [mute replay](#sub0-unmute-replay)
in memory and uses the [O20 matrix](#o20-display-processor) reset payloads.
It models interrupts, clock, flag delivery and memory, retaining the
prior service and host assumptions. The VCP slice ends at `0x211bb`
and the VSD iteration at `0xaeb2`. No competing display task, MV0 event,
DMA, hardware acknowledgement or pixels. Omitted commands test the
processor response only. No fault was induced on a device.

Separately, `contend.py` (`9065b28ed039`) extends the direct lab
`loss_order.py` (`2140bec1a5a5`) and `replay.py` (`a21a4df3f763`)
in memory. It reproduced [both grant orders](research/c1-hdmi-interface-map.md#sub-reassignment-during-client-loss)
byte for byte. SHA-256 for `media-first.json` is
`e4109707d95842b642f955c474c14096311a13a91ca7ec46e40c522bcd6671c0`
and for `display-first.json` is
`a7fd3a96461bc515a1892d994a31737e7d829bb90d136ba03a7fb421fa6e3849`.

Reran the [O20 regression commands](#o20-display-processor) from the
CMake builds through `git diff --check`. Both Ninja builds were current.
Four CTest groups, 44 direct-lab file hashes, host controls, npm tests,
lint and the whitespace check passed. No TV connection, packaging,
installation or display changes.

### SUB0 admission replay

**Private offline checks, 2026-12-20.** [Occupied and vacant connections](research/c1-hdmi-interface-map.md#does-sub0-reject-an-occupied-connection)
use the [queued client](#sub0-buffer-replay) at the instant of the new
grant. The helper extends `contend.py` in memory and reserves one extra
slot in the guest display client vector without changing its initial
size. Both runs use synthetic clients, transport and loss ordering.
Run from the repository root to compare with the frozen reports.

~~~powershell
$probe = 'build/phase-2/c1-sub0-admission-20261220-001'
python -B "$probe/probe.py" media-first
python -B "$probe/probe.py" display-first
~~~

| Private file | SHA-256 |
|---|---|
| probe.py | `469191ef7142995a905dd8f56e2fb0dfc19f173520b300c44c6e7145274c3b20` |
| media-first.json (5,839 bytes) | `b87c5d6c2116a06a29611eb422fbcfc60c6f59d21d7661ddca39cf41a94e37e6` |
| display-first.json (17,979 bytes) | `fcd3853389219e5d4dac89806b8b5a346f3c606cbe33df65c02d2aaef120bf4d` |

Both reports reproduced byte for byte. Reran the [regression commands](#o20-display-processor)
from the CMake builds through `git diff --check`. The ARM build was
current. The host build rebuilt the picture tests. Four CTest groups,
44 direct-lab hashes, controls, npm tests, lint and whitespace passed.
No packaging, installation, TV connection or laptop display changes.

### SUB0 loss callback order

**Private offline check, 2026-12-20.** [Service dependency trace](research/c1-hdmi-interface-map.md#does-reassignment-wait-for-display-cleanup).
Run `python -B build/phase-2/c1-sub0-order-20261220-001/order.py` from
the repository root. The helper instruments the [queued grant](#sub0-buffer-replay)
in memory from private peer loss to reassignment. It records the count
of outbound sends at each callback, checks the waiting client's grant
and stops on any display execution. It inherits the synthetic transport,
queue setup and peer identities. No second connect or hardware access.

The report reproduced all 1,186 bytes. SHA-256 for `order.py` is
`d347d003d3b3495bc6cfbd42cf3feee2874e99b3d3ba21fbbb6ac67e667fa24b`
and for `order.json` is
`06d00e0c34c489b270e3961942fef32103b2c055af18c9cf7f95bd3ace25b739`.
Ran `npm.cmd --offline run lint` and `git diff --check`. No app or
test source changed. No rebuild, package, installation or TV test.

### SUB0 child ownership

**Private offline replay, 2026-12-20.** [Results and saved firmware references](research/c1-hdmi-interface-map.md#video-child-ownership-on-parent-loss).
From the repository root in PowerShell, run the two controls below.
The helper reuses the saved loss and direct-display guests in memory.
It checks parent association, both private subscriptions, queue depth,
per-client grants, outgoing completion, SUB0 and VAL state and MAIN guards.

```powershell
python -B build/phase-2/c1-sub0-child-20261220-001/child.py ordered
python -B build/phase-2/c1-sub0-child-20261220-001/child.py loss
```

Both runs reproduced the reports byte for byte after initial creation
with `--record`. SHA-256 values for the private files follow.

| File | SHA-256 |
|---|---|
| `child.py` | `29515ec93cbd288c4e1327fc3241a84717fdba716b5a1843e31112810733e501` |
| `ordered.json` | `4fb2e2647850bdc51930f9de9bd55f8762f9b9f225528c5cd21898a3c7efdc87` |
| `loss.json` | `916f1b4fd34702be3fffaacf369c07a010c33f82a6700ef30df334da93f1a85c` |

Ran `npm.cmd --offline run lint` and `git diff --check`. No app source
change in this investigation, rebuild, packaging, installation or TV test.

### HDMI service monitor replay

**Private, offline only, 2026-12-20.** [Observed close and limits](research/c1-hdmi-interface-map.md#which-hdmi-pipeline-does-the-service-monitor-close).
Run `python -B build/phase-2/c1-sub0-monitor-20261220-001/monitor.py`
from the repository root. The helper uses the saved ARM runtime and
preserves imported type information relocation addends in memory.
It checks two modeled session rows, provider replies, status callback,
the exact outgoing close payload, backend lookup and watcher unload
arguments. Transport, initial watcher and pipeline objects, notifications,
timers, logging, settings, message clearing, mute and screensaver work
are modeled. No display queue was drained. No firmware files changed.

The verification run reproduced the report byte for byte after initial
creation with `--record`. SHA-256 for `monitor.py` is
`7dc854518a8040ae35d4b2ec3619cacf99b0d9400c4d28132e8b001ec87e1953`
and for `monitor.json` is
`a9f66c7caeaa6fd2bd9f3447805b79608761d95b526ca23c49c4c5e382aba986`.
Ran `npm.cmd --offline run lint` and `git diff --check`. No app or
host test source changed in this check. No build, package or TV test.

### GIBB video sink replay

**Private, offline only, 2026-12-20.** [Observed identity and stop boundary](research/c1-hdmi-interface-map.md#does-gibb-stop-the-sink-it-loaded).
The helper reuses the pinned monitor fixture above in memory. It runs
the saved ARM loader with the manager restricted to factory through
open. One HDMI video configuration entry, registry resolution, window
and service state, transport and scheduling are modeled. Only the first
run supplies upstream port metadata. Neither runs the queued worker.

~~~powershell
$test = 'build/phase-2/c1-sub0-gibb-20261220-001/gibb.py'
python -B $test
python -B $test --unlinked
npm.cmd --offline run lint
git diff --check
~~~

Both runs reproduced the original exclusive `--record` receipts byte
for byte. SHA-256 digests in the same private directory

| File | SHA-256 |
|---|---|
| `gibb.py` | `4063efca4af96d09d7f6b4e21706bcc5af8646592b81244258af0d7a38aa3b20` |
| `linked.json` | `3a8e7b5e1ecf3941ec0a6614dead0ea488c156682df24f8e91f042c7c2a1bf84` |
| `unlinked.json` | `ffcaf1ab130d9bedd4ef0518e27fa2b2ce37ecf9ee9d1b1d7bdc834cd67cb031` |

Lint and whitespace checks passed. For the [deferred receiver comparison](device-tests/current-plan.md#receiver-continuity-outside-home),
`python -B build/phase-2/c1-passive-timing-20261220-003/verify.py`
rechecked five valid fixtures, six rejections and the three preserved
Home receipts. Git AWK failed to load under the Windows sandbox (623).
The approved local rerun passed. No foreground comparison was performed.
No change to app or host test source in this step. No build, package,
TV access or playback.

### Direct picture lab

#### Direct cleanup checks

**Offline only, 2026-12-21.** [Split holder results and timing](research/c1-hdmi-interface-map.md#can-two-holders-protect-sub0).
Use the [host and ARM configure commands](#hdmi-1-on-sub0) with the
directory below. The saved ABI receipt is exclusive. Use a fresh build
directory for a new ABI check. Keep the private inputs and receipts.

~~~powershell
$probe = 'build/phase-2/c1-sub0-split-20261221-001'
wsl.exe -d Ubuntu --exec cmake --build "$probe/host"
wsl.exe -d Ubuntu --exec ctest --test-dir "$probe/host" --output-on-failure
wsl.exe -d Ubuntu --exec cmake --build "$probe/arm" --target sub0-picture-lab
wsl.exe -d Ubuntu --exec python3 -B scripts/verify-hdmi-window-abi.py "$probe/arm/sub0-picture-lab" "$probe/arm"
python -B "$probe/split.py" split pane1 1
python -B "$probe/split.py" split pane1 3
python -B "$probe/split.py" split inset 2
python -B "$probe/split.py" split inset 3
python -B "$probe/split.py" reserved pane1 3
wsl.exe -d Ubuntu --exec python3 -B "$probe/late.py" before
wsl.exe -d Ubuntu --exec python3 -B "$probe/late.py" after
~~~

All five allocation receipts matched byte for byte after initial
`--record`. The timing guest used the [original host adapter](#original-direct-picture-lab)
with 7.65 s simulated SDL startup and delays of 950 ms for six display
calls and 460 ms for six media calls during cleanup. Initial timed logs
used `--save`. The old watchdog interrupted shutdown. The new lab completed
the cancellation path. Exact elapsed times vary.

All four CTest groups passed. The 59,916-byte ARM build passed ABI checks
for 120 imports and ten dependencies. `npm.cmd --offline run test:controls`,
`npm.cmd --offline test`, `npm.cmd --offline run lint` and `git diff --check`
passed. No packaging, installation or TV test.

| Private artifact | SHA-256 prefix |
|---|---|
| `split.py` | `e7b57cc943b0` |
| `split-pane1-1.json`, `split-pane1-3.json` | `475c46be461b`, `460ff23d3609` |
| `split-inset-2.json`, `split-inset-3.json`, `reserved-pane1-3.json` | `d01baaed97c9`, `daef3509f2d7`, `a4d64471ffe9` |
| `late.py`, `before.cpp`, `before.log`, `after.log` | `a34f3228b519`, `39b25dcbc9f7`, `0c12c250b49b`, `29a5255fd45d` |
| `arm/sub0-picture-lab`, `arm/direct-abi.json` | `c8be67616f86`, `a7bf90dcfd29` |

#### Original direct picture lab

**Offline only, 2026-12-20.** The ARM target `sub0-picture-lab`
(59,916 bytes, SHA-256 `c5d4df63e7877270d937b037573b57848d4ecc3d98354e04c5bce31b92b3f989`)
passed direct C1 03.53.45 ABI checks for 120 imports and ten dependencies.
No SDK resource wrapper, observer, UTP or receiver request in the lab.
No IPK, TV execution or playback. [Client loss blocks deployment](research/c1-hdmi-interface-map.md#direct-ownership-through-inset-teardown).

Use the host and ARM CMake commands [above](#hdmi-1-on-sub0) with
`$probe = 'build/phase-2/c1-sub0-picture-direct-20261220-001'` for this
record. All four CTest groups passed three times, including
[22 integrated scenarios](../tests/host/hdmi_sub0_test.cpp) using the
[direct resource fixture](../tests/host/hdmi_sub0_resource_test.cpp).
The original [lab](../native/phase2-hdmi-sub0/main.cpp#L320-L328) had a 14 s work
deadline and 22 s process alarm. Its exclusive 2 KiB log contains stages,
transport outcomes and elapsed times. Exit 0 measures the interval and
cleanup only. Exit 85 means unresolved display teardown. Exit 86 means
the interval did not complete despite cleanup.

The commands below describe a fresh private evidence slot. Preserve
the recorded directory. The ABI receipt and `--save` / `--record` outputs
are exclusive. For a read-only recheck run the last command alone.

~~~powershell
wsl -d Ubuntu --exec python3 -B scripts/verify-hdmi-window-abi.py "$probe/arm/sub0-picture-lab" "$probe/arm"
$cases = 'normal','lost','pending','reject','cancel','lost-connect','unregister','lost-release','lost-removal'
foreach ($case in $cases) {
    $log = wsl -d Ubuntu --exec "$probe/host/sub0-test" --trace $case
    if ($LASTEXITCODE -or !$log) { throw 'Trace failed' }
    $path = Join-Path $PWD.Path "$probe/$case.txt"
    if (Test-Path $path) { throw 'Preserve the previous trace' }
    [IO.File]::WriteAllLines($path,[string[]]$log,[Text.UTF8Encoding]::new($false))
}
foreach ($case in ($cases + 'death')) { python -B "$probe/replay.py" $case --save }
foreach ($order in 'display-first','media-first') {
    foreach ($case in 'death','reject','pending','lost') {
        python -B "$probe/loss_order.py" $case $order --save
    }
}
wsl -d Ubuntu --exec python3 -B "$probe/adapter.py"
python -B "$probe/verify.py" --record
python -B "$probe/verify.py"
~~~

All nine command traces matched on rebuild. Ten saved-service scenarios,
eight loss orderings and four timed host adapter cases passed their
expected outcomes, including the unsafe residual state. The adapter uses
real GLib dispatch with simulated SDL and LS2. Wrong disconnect peer,
wrong token and missing reply each produced 85 without explicit release.
The controls, npm tests, lint and whitespace commands above passed after
updating the historical links to the retired observer.

Private SHA-256 prefixes under `$probe` are `replay.py` `a21a4df3f763`,
`loss_order.py` `2140bec1a5a5`, `adapter.py` `cbe21ba951ee` and
`verify.py` `299ea07f0160`. The 44-file manifest `verified.json`
(`7646e7f93674`) includes the original 0.1.2–0.1.5 IPKs and tested 0.1.5
resource executable, all unchanged. The separate resource rebuild
(`f2a32d748867`) differs from the original and was never packaged.
`wsl -d Ubuntu --exec python3 -B "$probe/comparison/resource_delta.py"` compared
SDK-preprocessed resource sources. Changes removed the wrapper-only
revocation flag (never set in this target), moved the access label for
`cancelled()`, inlined the flat field-count check and moved ID and NUL
checks ahead of inventory parsing. The resource transaction was unchanged.
The pre-integration sources and tests are saved under `original/`,
including the unreferenced `phase2-hdmi-sub0/subscription-monitor.h`
(`f5bdb1b9d6c3`) retired from the source tree.

### SUB0 Resource 0.1.5

**Built, packaged, host-tested and ABI-checked offline on 2026-12-19.**
[Installed and checked while stopped](device-tests/c1-journal.md#sub0-resource-015-installation)
on 2026-12-20. [One TV launch](device-tests/c1-journal.md#sub0-resource-015-launch)
verified the grant, release and removal. This attempt is spent.
[Controller evidence](research/c1-hdmi-interface-map.md#sub0-resource-client-verification)
· [Physical picture requirements](device-tests/current-plan.md#hdmi-1-alone-on-sub0)

| File | Bytes | SHA-256 |
|---|---:|---|
| `dist/io.github.tpapaz.multiview.hdmisub_0.1.5_arm.ipk` | 21,292 | `c9abc3c37e320f950f1a0bc66b8c2e790980adadf73416688dbdec3e6b24e8d5` |
| `arm/resource/multiview-hdmi-sub0` under `$probe` | 43,936 | `87981b52194964a1b165da3d334a7405cd0b693ccb8fb0f8d83a0f1807e0ff02` |

Use the [host and ARM CMake configure/build and CTest commands above](#hdmi-1-on-sub0)
with `$probe = 'build/phase-2/hdmi-sub0-0.1.5'`. Preserve the original
outputs. For rebuild comparisons use a fresh directory through the ABI
step. The ABI receipt is exclusive. The packager reads the versioned
directory and verifies an existing archive on repeat. The three private
Python checks require the retained fixtures under `build/`.

~~~powershell
$probe = 'build/phase-2/hdmi-sub0-0.1.5'
python -B "$probe/wire.py"
wsl -d Ubuntu --exec python3 -B "$probe/lifecycle.py"
wsl -d Ubuntu --exec python3 -B scripts/verify-hdmi-window-abi.py "$probe/arm/resource/multiview-hdmi-sub0" "$probe/arm/resource"
wsl -d Ubuntu --exec python3 -B scripts/package-hdmi-clip.py --sub0-resource
wsl -d Ubuntu --exec python3 -B "$probe/audit.py"
~~~

- All four CTest suites passed three times each. The [31 resource cases](../tests/host/hdmi_sub0_resource_test.cpp#L151)
  cover free and occupied MAIN, missing or changing baselines, callback
  order, stale or duplicate data, cancellation before and after the
  request, disconnect, incomplete release and removal. The private
  lifecycle replay returned 0 for both orders, 76 with only a subscription
  acknowledgment, 79 on lost removal, 81 on missing notification, 83 on
  lost release reply and 26 without OK. A blocked private open ended by
  SIGALRM at `rm-open`. All traces were below 2 KiB and redacted.
- The [direct client](../native/phase2-hdmi-sub0/ls2.h#L215) uses a
  500 ms deadline per exchange, including both acquisition messages
  together. The [foreground controller](../native/phase2-hdmi-sub0/main.cpp#L270)
  limits opt-in to five seconds within a ten-second startup deadline.
  The private phase has a seven-second alarm and public teardown four
  seconds. `resource-0.1.5.log` is exclusive. New exit codes 80 through
  84 identify baseline, grant, held inventory, release and final absence
  failures respectively. A missing removal confirmation remains 79.
- The ABI check matched 109 imports, ten libraries and
  `/lib/ld-linux.so.3` against saved C1 providers. The [package guard](../scripts/package-hdmi-clip.py#L113-L145)
  allows six outbound media methods (`registerPipeline`, `subscribe`,
  `getActivePipelines`, `tryAcquire`, `release`, `unregisterPipeline`).
  Only `/acquireComplete` is registered for inbound delivery. No HDMI,
  video-output, exported window, observer or wrapper path. The original
  app ID, executable name and empty `requiredACG` are unchanged.
- Both packaging passes and the four-file audit passed. Four other
  binaries failed the resource guard. The 0.1.2–0.1.4 IPK hashes still
  match. Keep `wire.json`, `arm/resource/direct-abi.json`,
  `installed-bindings.json`, `package-validation.json` and `packaging.log`
  under `$probe`. Zero packaging network attempts. The offline npm
  controls, lint and whitespace checks above passed. A monitor test
  child failed to start in the Windows sandbox. The full offline npm
  suite passed on rerun outside that sandbox.

### SUB0 Registration 0.1.4

**Packaged locally, host-tested and ABI-checked on 2026-12-19.**
The [C1 installation check](device-tests/c1-journal.md#sub0-registration-014-installation)
verified the files and generated role. A [subsequent single launch](device-tests/c1-journal.md#sub0-registration-014-launch)
confirmed subscription and removal on the TV. The
[direct client](research/c1-hdmi-interface-map.md#direct-registration-package)
uses the original app ID, executable name and empty `requiredACG`.
The [package guard](../scripts/package-hdmi-clip.py#L113-L145) checks the
LS2 imports, exact three media URIs and lifecycle markers. It rejects
the observer, wrapper, process launchers, acquisition and display paths.
The earlier IPKs and their receipts remain unchanged.

| File | Bytes | SHA-256 |
|---|---:|---|
| `dist/io.github.tpapaz.multiview.hdmisub_0.1.4_arm.ipk` | 15,086 | `f43beb97def19530448ab893852189bb35e65231569e18e25e4fee2d9e38cbdd` |
| `arm/registration/multiview-hdmi-sub0` under `$probe` | 31,920 | `822638cde369222509d47da2bcd67076f20f34e505a16f304bf1964468d3c972` |

The [CMake commands above](#hdmi-1-on-sub0) used
`$probe = 'build/phase-2/hdmi-sub0-0.1.4'` for host and ARM configure
and build, with the three-repeat CTest command. Use a fresh directory
to compare a rebuild. The first command below creates an exclusive ABI
receipt. The packager reads the versioned directory. Repeat just the
packaging command to verify an existing archive.

~~~powershell
$probe = 'build/phase-2/hdmi-sub0-0.1.4'
wsl -d Ubuntu --exec python3 -B scripts/verify-hdmi-window-abi.py "$probe/arm/registration/multiview-hdmi-sub0" "$probe/arm/registration"
wsl -d Ubuntu --exec python3 -B scripts/package-hdmi-clip.py --sub0-registration
wsl -d Ubuntu --exec python3 -B "$probe/lifecycle.py"
wsl -d Ubuntu --exec python3 -B "$probe/audit.py"
~~~

- Ownership, startup and [direct registration](../tests/host/hdmi_sub0_registration_test.cpp)
  passed three times each. The 21 registration cases include failed
  sends, wrong peers, stale tokens, partial and extra replies, cancellation
  and failed close. The private lifecycle simulation exercised the actual
  app controller with host SDL and LS2 substitutes. Full exchange exited
  0, acknowledgment alone 76, lost removal 79 and no OK 26. A blocked
  private open ended by SIGALRM at `rm-open`.
- The C1 direct ABI check matched 93 required imports, ten libraries
  and `/lib/ld-linux.so.3`. Both packaging passes verified the same IPK.
  The archive audit checked four files, bindings and endpoints. The guard
  rejected the reader, picture lab and 0.1.3 observer. The rebuilt reader
  matched 0.1.2 byte for byte. The picture lab stays unpackaged.
- Retain `arm/registration/direct-abi.json`, `package-validation.json`,
  `installed-bindings.json` and `packaging.log` under `$probe`. Zero
  package network attempts. The offline npm controls, tests, lint and
  whitespace checks above passed. [Device gates](device-tests/current-plan.md#hdmi-1-alone-on-sub0).

### Direct SUB grant replay

**Offline 2026-12-19.** [Delivery, independent release and recovery](research/c1-hdmi-interface-map.md#direct-sub-grant-and-independent-release-check).
Private directory `build/phase-2/c1-sub0-direct-grant-20261219-001`.
The guest object has no entry point, LS2 registration or dynamic library
dependencies. It imports nine LS2 functions and two fixture decoders.
REA checked the saved ARM LS2 library's 631 dynamic entries and 394
exports. See `rea-exports.json`, `rea.bundle` and `ls2.asm`.

The original SDK compile used the following commands with the SDK
path above. Preserve the recorded object and use another output path
for rebuild comparisons. Run the Python commands in Windows PowerShell
from the repository root. Without `--record` they preserve evidence.

~~~powershell
$probe = 'build/phase-2/c1-sub0-direct-grant-20261219-001'
$sys = "$sdk/arm-webos-linux-gnueabi/sysroot/usr"
wsl -d Ubuntu --exec "$sdk/bin/arm-webos-linux-gnueabi-g++" -std=c++14 -Os -isystem "$sys/include/glib-2.0" -isystem "$sys/lib/glib-2.0/include" -Wall -Wextra -Werror -fPIC -nostdlib -shared -mthumb -fno-exceptions -fno-rtti -fno-stack-protector "$probe/grant.cpp" -o "$probe/grant.so"
python -B "$probe/cases.py"
python -B "$probe/cases.py" --inventory
python -B "$probe/verify.py"
~~~

- `setup.py` reuses the [direct callback](#direct-ls2-callback-replay)
  and client-loss fixtures with MAIN occupied. `grant.cpp:24–77`
  implements the guest callbacks and command checks. `route.py:26–79`
  supplies method tables and modeled transport. `trial.py:8–118` checks
  allocator state and recovery. `holder.py:10–49` adds saved-server
  inventory reads and compares each run against its original receipt.
- Both passes met all 26 expected outcomes. The second checked 127
  inventory snapshots. The original two case commands and verifier used
  `--record` once. The read-only verifier passed. SHA-256 for `grant.so`
  is `fc9047e2250b9c93c6e1cb42331e082e3c5c616a402764d079add0ecd0a09bf9`.
  The input and result digest list in `verified.json` hashes to
  `75b12e3083f5d38daa372cb7bf93fee1d12e163d97dc5dbb253713089ad24cfc`.
- The host and ARM CMake commands above used this fresh directory.
  Three CTest cases passed three times each. All three ARM targets
  matched their 0.1.4 build counterparts byte for byte. Offline npm
  controls, tests, lint and whitespace checks passed. No new IPK or
  TV operations.

### Direct client identity check

**Offline 2026-12-19.** [Role, name and permission findings](research/c1-hdmi-interface-map.md#can-the-app-create-its-own-resource-client).
Private evidence under `build/phase-2/c1-sub0-identity-20261219-001`.
The checker reads both saved IPKs, installed bindings and receipts,
checks the saved hub and LS2 hashes and 24 Thumb instruction sites,
then compares host GLib patterns and exact API groups. It never
registers a name or contacts a hub. Run with the existing Ubuntu SDK
environment from the repository root.

~~~powershell
$probe = 'build/phase-2/c1-sub0-identity-20261219-001'
wsl -d Ubuntu --exec python3 -B "$probe/verify.py"
$ls = 'build/phase-1/firmware-inspection/native-idle/libluna-service2.so.3'
foreach ($fn in 'LSRegisterPubPriv','_LSRegisterCommon','_LSTransportConnect','_LSTransportInit') {
    wsl -d Ubuntu --exec "$sdk/bin/arm-webos-linux-gnueabi-objdump" -d "--disassemble=$fn" $ls
}
~~~

All comparisons passed. SHA-256 for `verify.py` is
`485f46dd5061e59fc76512c223b1e06c345d263ee8a9fdf3ec8385271c32145b`
and for the recorded `result.txt` is
`50530e7da1a3b1bb4dbee8e66ac100d0005d58b5da5c5c40eeeda3d0a41ba057`.
The original disassembly is saved as one `.asm` per LS2 function.
In `build/phase-2/iwc-caller-restore-20261111`, the inventory identifies
`hub-5.bin` as `/usr/sbin/ls-hubd` and `hub-0.bin` as the config
(lines 31–38). Use `hub.annotated.asm` for addresses. `hub.elf` is
a text report. REA examined 899 dynamic entries and found 494 exports
in the ARM binary. The summary and evidence are in `rea-exports.json`
and `rea.bundle`.

The host and ARM CMake commands above used the new directory. Both
CTest cases passed three times. All three ARM outputs matched the
0.1.3 build directory by SHA-256. The offline npm controls, test suite,
lint and whitespace checks passed. No packaging or device operations.

### Direct LS2 callback replay

**Offline 2026-12-19.** [Results and controls](research/c1-hdmi-interface-map.md#direct-ls2-subscription-and-removal)
use the private folder `build/phase-2/c1-sub0-direct-20261219-001`.
The guest-only ARM object imports seven LS2 functions and one host-supplied
JSON decoder. It has no application entry point, observer, acquisition
or deployment path. Keep it separate from the prototype.

The original compile used the SDK path above. Preserve the recorded
object. For comparison use a fresh output path. The Python commands
below replay and check existing evidence without overwriting it.

~~~powershell
$probe = 'build/phase-2/c1-sub0-direct-20261219-001'
$sdk = '/home/tasos/.cache/webos-multiview/202608/arm-webos-linux-gnueabi_sdk-buildroot'
$sys = "$sdk/arm-webos-linux-gnueabi/sysroot/usr"
wsl -d Ubuntu --exec "$sdk/bin/arm-webos-linux-gnueabi-g++" -std=c++14 -Os -isystem "$sys/include/glib-2.0" -isystem "$sys/lib/glib-2.0/include" -Wall -Wextra -Werror -fPIC -nostdlib -shared -mthumb -fno-exceptions -fno-rtti -fno-stack-protector "$probe/direct.cpp" -o "$probe/direct.so"
python -B "$probe/run_cases.py"
python -B "$probe/verify.py"
~~~

The initial capture used `--record` once for each script. To inspect
one case, run `python -B "$probe/direct.py" both` or change `both` to
`one`, `lostRemoval`, `noRemovalSend`, `crossRemoval` or `cancelFail`.
`direct.cpp:31–72` implements the callback and LS2 calls. `direct.py`
uses the saved client-loss fixture only through setup with an empty
allocator. It supplies simulated messages to the saved LS2 functions.
`verify.py` checks the object imports, callback counts, client and
server state and hashes. All 29 cases passed their expected outcomes.

| Private evidence | SHA-256 |
|---|---|
| `direct.so` | `b07984875480fe64e9c2d204941a29eb11d1ab2563ff5dbfe4b3ee2dc3e70b87` |
| `verified.json` covering the scripts, object, export inventory and receipts | `38653d7a4807f27d70242df627c687834b59cb9df7f6bfe379d60146f45621cf` |

REA inspected 631 dynamic entries and found 394 exports in the saved
LS2 library. Evidence `ev_6169210215f71fff555b56d878c85ac08eaf1feb4add9819797a366eaf01a1b0`
is retained in `rea-exports.json` and `rea.bundle`.

The CMake builds and CTest commands above used the same fresh `$probe`.
Both CTest cases passed three times. All three prototype ARM binaries
matched the 0.1.3 build directory byte for byte. The offline npm controls,
test suite, lint and whitespace checks passed. No IPK or TV operation.

### Native client subscription replay

**Offline 2026-12-19.** [C++ callback results and limits](research/c1-hdmi-interface-map.md#can-the-native-client-confirm-its-own-subscription).
Private evidence under `build/phase-2/c1-sub0-cpp-20261219-001`. No app
change, new IPK or TV access. Both CTest cases passed three times using
the CMake and CTest commands above with that folder as `$probe`. All three
ARM executables matched their 0.1.3 build directory counterparts by SHA-256.
The offline npm controls, test suite, lint and Git whitespace checks passed.

The private runner (`compare.py`, SHA-256 prefix `4b930e030a48`) reuses
the pinned client-loss replay up to the point before any SUB request.
The original run used `--record` once per case. Omit it for read-only
replay. Each SDK probe was compiled with the flags below into its own
ARM object. Preserve the recorded objects and use a fresh output directory
for comparisons. None of the three objects was linked or executed.

~~~powershell
$probe = 'build/phase-2/c1-sub0-cpp-20261219-001'
$sys = "$sdk/arm-webos-linux-gnueabi/sysroot/usr"
wsl -d Ubuntu --exec sha256sum "$sys/include/ResourceManagerClient.h"
foreach ($name in 'public','connector','ls2') {
    wsl -d Ubuntu --exec "$sdk/bin/arm-webos-linux-gnueabi-g++" -std=c++14 -Os -isystem "$sys/include/glib-2.0" -isystem "$sys/lib/glib-2.0/include" -c "$probe/$name.cpp" -o "$probe/$name.o"
}
wsl -d Ubuntu --exec "$sdk/bin/arm-webos-linux-gnueabi-nm" -u "$probe/public.o"
foreach ($case in 'both','ack','reply','missing','lost','negative','wrong','status','resource','subscribed') {
    python -B "$probe/compare.py" $case
}
python -B "$probe/verify.py"
~~~

`verified.json` SHA-256 `84e830602e207748f7da289bb7898bfa669808390057f2ea636b875176e4b94d`
binds the ten receipts, SDK objects, REA export inventory and verification
scripts. REA evidence `ev_4d38d5bbe368eefad8d88edca8a9b1622047924b144b45c839a6140892a767d4`
is saved in `rea-exports.json` and the local checkpoint `rea.bundle`.
The LS2 comparison covers registration, context attachment, single and
multiple replies, response token, sender, payload, cancellation and
unregister. The existing private-bus registration declaration was supplied
explicitly as in [main.cpp](../native/phase2-hdmi-sub0/main.cpp#L19).
Name matches alone do not verify a usable client.

### SUB0 Registration 0.1.3

Historical observer build. The current packager targets
[0.1.4](#sub0-registration-014). Preserve this earlier output.

**Built, packaged, host-tested and ABI-checked offline on 2026-12-19.**
The [later C1 launch](device-tests/c1-journal.md#sub0-registration-013-launch)
exited 77 before resource creation. This IPK updates `io.github.tpapaz.multiview.hdmisub` in
place. The [packager](../scripts/package-hdmi-clip.py#L110-L155) derives
the title and version from the registration mode. It keeps the reader's
executable name, icon and empty `requiredACG`. The two executables occupy
different build directories. The 0.1.2 manifest and IPK remain intact.

The old build used the [PowerShell commands above](#hdmi-1-on-sub0) with
`$probe = 'build/phase-2/hdmi-sub0-0.1.3'` through both CMake builds and
CTest. These commands record its historical ABI and packaging steps.

~~~powershell
wsl -d Ubuntu --exec python3 -B scripts/verify-hdmi-window-abi.py "$probe/arm/registration/multiview-hdmi-sub0" "$probe/arm/registration" --with-resource-client
wsl -d Ubuntu --exec python3 -B scripts/package-hdmi-clip.py --sub0-registration
~~~

| Retained file | Bytes | SHA-256 |
|---|---:|---|
| `dist/io.github.tpapaz.multiview.hdmisub_0.1.3_arm.ipk` | 16,052 | `3d623f95a2ba27407fec95e4abeff8fdf2e72b14399eba04cf03e5fdaef74a42` |
| `arm/registration/multiview-hdmi-sub0` under `$probe` | 35,912 | `04a5eb5612f0ad2465bc1d75ae88ce9e79fe44e14c56daad342b1f317e39c664` |

The ARM32 soft-float ELF matched 98 required imports across 11 direct
dependencies and `/lib/ld-linux.so.3` on saved OLED55C14LB 03.53.45
providers. The archive contained the manifest, executable, icon and
generated package metadata only. The offline guard reported zero network
attempts. See `arm/registration/direct-abi.json`, `package-validation.json`
and `installed-bindings.json` in the versioned folder.

Additional local checks used private fixtures kept there with the receipts.

~~~powershell
wsl -d Ubuntu --exec python3 -B "$probe/check.py" "$sdk"
wsl -d Ubuntu --exec python3 -B "$probe/audit.py"
~~~

- `check.py` (SHA-256 prefix `75572986b066`) compiled the registration
  branch against SDK declarations and real host GLib with synthetic SDL,
  LS2, resource and observer traffic. All nine [lifecycle cases](research/c1-hdmi-interface-map.md#registration-only-client)
  passed. The two CTest cases passed three times each, including the
  original unregister reply checks.
- `audit.py` (`5f0154ea60ce`) extracted the packaged ELF, checked symbols
  and matched all five client calls and 46 required C wrapper imports.
  The registration check rejected both the status reader and the picture lab.
  The reader rebuilt byte-identically. The readiness and default clip
  packaging commands above reverified their existing IPKs.
- The npm controls, tests, lint and Git whitespace checks above passed.
  The sandbox blocked the Git Bash fixture on the first npm test run
  (3221225794). The same offline suite passed outside the sandbox.

### SUB0 subscription confirmation

**Offline 2026-12-19.** Both ARM targets built. The reader retained
SHA-256 `227c7a1c9aa95f8251ee76605bc3e5fbdcbf62f7df66c69e71f65adbf424119d`.
The unpackaged lab (`e3f701303bae965c5e13ffd2ef5b2e9dfb40a98ac2eb137abe332b06940f0a75`)
passed direct ABI checks for 116 imports and 11 dependencies, including
the original seven C resource functions. This does not test the separate
monitor executable or its sandbox access.

Used the CMake, CTest, npm and Git commands above with
`$probe = 'build/phase-2/c1-sub0-confirm-20261219-002'`. Both CTest cases
passed three times, along with controls, host tests, lint and whitespace
checks. The [archived ownership cases](#direct-picture-lab)
include stale IDs, wrong endpoints, duplicate keys and conflicting replies.
No packaging, installation or TV use.

Additional local commands for the [linked replay](research/c1-hdmi-interface-map.md#subscription-confirmation-before-acquisition)
used the ignored evidence folder. The ABI script creates exclusive
receipts and should run only in a fresh slot.

~~~powershell
wsl -d Ubuntu --exec python3 -B "$probe/evaluate.py"
wsl -d Ubuntu --exec python3 -B "$probe/abi.py"
wsl -d Ubuntu --exec /usr/bin/c++ -std=c++14 -DSUB0_PICTURE -Wall -Wextra -Werror "$probe/observe.cpp" -o "$probe/observe"
wsl -d Ubuntu --exec "$probe/observe"
foreach ($case in (Get-Content -Raw "$probe/decisions.json" | ConvertFrom-Json).cases.PSObject.Properties.Name) {
    python -B "$probe/linked.py" $case
}
~~~

The pipe fixture passed fragmented, denied, oversized and silent cases
with no remaining child. The eleven host decisions in `decisions.json`
(SHA-256 `893f2ef320549936adaf5192355e71fa7d4611e901d15af97e6dae248fe625cc`)
matched the linked outcomes. `linked.py` (`54636f724869`) used the saved
client loss runner. Original case receipts were created with `--record`.
SHA-256 prefixes include `good.json` `06eb55f61c3b`, `sendFailed.json`
`d95ab07db354` and `direct-abi.json` `c51338bb9d59`.

### SUB0 client loss validation

**Offline 2026-12-19.** For the [client loss experiment](research/c1-hdmi-interface-map.md#client-loss-before-grant-delivery),
we ran the CMake, CTest, npm and Git commands above with
`$probe = 'build/phase-2/c1-sub0-loss-20261219-001'`. Both host cases
passed three times, both ARM targets matched the prior 0.1.2 binaries,
and controls, host tests, lint and whitespace checks passed.
`python -B "$probe/verify.py"` checked all nine saved outcomes, including
four cases where the original grant remained held. No packaging or TV use.

### SUB0 role check validation

After the [read-only role check](device-tests/c1-journal.md#sub0-resource-client-permissions)
on 2026-12-19, we ran the CMake, CTest, npm and Git commands above
with `$probe = 'build/phase-2/c1-sub0-role-20261219-001'`. The two host
cases passed three times each. Both ARM binaries matched the previous
0.1.2 hashes (reader `227c7a1c9aa9`, lab `7b2eef31f766`). Controls,
host suite, lint and whitespace checks passed. No packaging or deployment.
From the repository root, `& "$probe/verify.ps1"` rechecked private
receipt hashes, role peers and exact method group intersections offline.

### Native resource client replay

**Offline 2026-12-19.** For the [nine saved C1 cases](research/c1-hdmi-interface-map.md#native-sub-scaler-reservation)
we used the CMake and CTest commands above with the separate directory
below. Both host cases passed three times. Both ARM targets linked.
The picture lab matched 0.1.2 byte for byte (`7b2eef31f766` SHA-256 prefix).
No packaging, installation or TV access. The private parser check used
the actual `checkedUnits` function with three saved replies.

~~~powershell
$probe = 'build/phase-2/c1-sub0-resource-20261219-001'
wsl -d Ubuntu --exec /usr/bin/c++ -v -std=c++14 -I "$root/build/phase-2/entry-diagnostic-host-0.1.11/include" "$probe/parse.cpp" /usr/lib/x86_64-linux-gnu/libjson-c.so.5 -o "$probe/parse"
wsl -d Ubuntu --exec "$probe/parse" "$probe/idle.json" "$probe/main.json" "$probe/occupied.json"
python -B "$probe/verify.py"
~~~

The parser accepted both full grants and rejected the occupied case
and wrong IDs. The receipt check, controls, host suite, lint and
`git diff --check` passed using the commands above.

### SUB0 Readiness 0.1.2

**Verified offline, 2026-12-19.** Both ARM targets linked. Only the reader
was ABI-checked and packaged. All 86 direct imports and 10 required libraries
matched saved C1 providers. The second packaging run verified the archive.
The default packager reverified the original 0.1.13 clip. No TV access.

- `dist/io.github.tpapaz.multiview.hdmisub_0.1.2_arm.ipk` is 13,176 bytes.
  SHA-256 `db457b7faf0f57196d0493d6699fea9707616c3842aa9fca43e8da0648829143`.
- Reader SHA-256 `227c7a1c9aa95f8251ee76605bc3e5fbdcbf62f7df66c69e71f65adbf424119d`.
  The local receipts are `arm/direct-abi.json`, `package-validation.json`
  and `installed-bindings.json` under `$probe`. The latter contains expected
  file hashes for a future installation.

The two host tests passed three consecutive runs. [Startup acceptance](../tests/host/hdmi_sub0_startup_test.cpp)
uses real GLib and simulated SDL/LS2. It covers nine cases including callback
progress during SDL waits, reply timing, cancellation, stuck worker and
SIGALRM during initialization, query and shutdown. The picture controller
trace still emitted the corrected window path. Host controls, npm suite,
lint and whitespace checks passed.

The [progress file](../native/phase2-hdmi-sub0/progress.h) is exclusive,
mode 0600, under the app's private temporary directory. Each line contains
elapsed boot-clock milliseconds, a stage and a numeric code. Only
`result` and `exit-intent` carry outcome codes. The last complete line
locates the last stage entered. `closed` means local teardown returned.
Confirm actual exit independently. See the [device procedure](device-tests/current-plan.md#hdmi-1-alone-on-sub0).

Use the [reader code table](#reader-exit-codes) plus these 0.1.2 codes.

| Code | Reader result |
|---|---|
| 14 | Dispatcher failed to start. Normal SAM wait status is 3584. Raw 14 means SIGALRM. |
| 73 | Could not reserve or write a required progress marker |
| 74 | Worker join unconfirmed, exited before unregister to retain callback storage |

The older adapter's five host tests passed with the shared test headers.
The separate frozen `node tests/host/physical-candidate-cli.test.cjs`
stopped at line 16 because it expects `packaged:false` before packaging.
The current offline plan below verified all 43 pinned files and the
retained 0.1.12 archive, reporting `packaged:true` and a closed acquisition
gate. The frozen test and receipts are unchanged.

~~~powershell
wsl -d Ubuntu --exec cmake -S native/phase2-hdmi-dispatch -B "$probe/adapter-tests" -G Ninja -DCMAKE_BUILD_TYPE=Debug "-DJSON_C_INCLUDE_DIR=$root/build/phase-2/entry-diagnostic-host-0.1.11/include"
wsl -d Ubuntu --exec cmake --build "$probe/adapter-tests"
wsl -d Ubuntu --exec ctest --test-dir "$probe/adapter-tests" --output-on-failure
node scripts/run-physical-candidate.cjs --plan
~~~

**0.1.2 device trial, 2026-12-19.** The [installed reader](device-tests/c1-journal.md#sub0-readiness-012-launch)
matched the versioned IPK's three file hashes. For a fresh local comparison,
the host and ARM CMake configure/build and repeated CTest commands above
used `$probe = 'build/phase-2/c1-sub0-status-20261219-002'`. Both tests
passed three times, both ARM targets linked and
`(Get-FileHash "$probe/arm/multiview-hdmi-sub0").Hash` matched the installed
reader. No repackaging. `npm.cmd --offline run test:controls`,
`npm.cmd --offline test`, `npm.cmd --offline run lint` and
`git diff --check` passed.

### SUB0 Readiness 0.1.1

**Verified offline, 2026-12-19.** CTest passed 1/1 including rejection,
malformed status and duplicate sink checks. The host trace retained the
corrected window path. Both ARM targets linked. Only the reader was
ABI-checked and packaged. All 66 direct imports and 10 required libraries
matched saved C1 providers. The second packaging run verified the archive,
including metadata, modes, file contents and exclusion of picture operations.
The default command reverified the 0.1.13 clip package. Host controls, full
npm suite, lint and whitespace checks passed. No TV access.

- `dist/io.github.tpapaz.multiview.hdmisub_0.1.1_arm.ipk` is 10,282 bytes.
  SHA-256 `bc249af469e5dfe877d76483681cf3e4a87f2bf7c3eaa3f985e2716ef09e9452`.
- Reader SHA-256 `c5ff9f4e84c301c869bbe2c6611136ba2a4b00d3cfd8ab39fa22f20bbef8056e`.
  See `arm/direct-abi.json`, `package-validation.json` and the expected
  installed file hashes in `installed-bindings.json` under `build/phase-2/hdmi-sub0-0.1.1`.
- [Simulated ARM startup](research/c1-hdmi-interface-map.md#sub0-readiness-startup)
  passed all 20 cases. To reproduce, copy the local `startup-check.py`,
  `package-validation.json` and `arm/multiview-hdmi-sub0` into a fresh sibling
  directory with the same layout. Run `python -B startup-check.py` there.
  The helper writes a new `startup-check.json` once.

### Reader exit codes

For a normal process exit, the raw SAM wait status is the [exit code](../native/phase2-hdmi-sub0/main.cpp#L30)
multiplied by 256. Record signal termination separately. A failed
unregister overrides the earlier code. Blue marks startup. Query errors
30–34 show red if the result draws successfully.

| Code | Reader result |
|---|---|
| 0 / 3 | Green, MAIN and SUB0 appear vacant / amber, busy or stale context |
| 10 / 11 | GLib context creation failed / LS2 name registration failed |
| 12 / 13 | Missing or mismatched LS2 identity / context attachment failed |
| 20 / 21 / 22 | SDL video, window or renderer initialization failed, respectively |
| 23 / 24 | Window size differs from 1920 × 1080 / initial draw failed |
| 25 / 26 | Focus timed out / cancelled before sending the request |
| 30 | Status request dispatch failed |
| 31 / 32 | One-second reply timeout with local cancellation successful / failed |
| 33 | Explicit `returnValue:false`. The reason requires the reply. |
| 34 | Empty, oversized, malformed or incomplete status data |
| 35 | Result draw failed |
| 75 | LS2 unregister failed |

### Earlier SUB0 builds

**Original 0.1.0 build, 2026-12-17.** CTest passed the grant, ownership, takeover,
cancellation and teardown cases. Both ARM builds linked. Readiness passed
65 direct imports and 10 required libraries against saved C1 providers.
Use `arm/direct-abi.json` bound to executable SHA-256 prefix
`130d02e6207d`. The top-level preliminary receipt predates stricter
status parsing. The [later compatibility check](research/c1-hdmi-interface-map.md#sub0-client-compatibility)
verified the lab executable's direct C1 imports, including the C wrapper.
The first picture build used the wrong window URI.

The verified local `dist/io.github.tpapaz.multiview.hdmisub_0.1.0_arm.ipk`
is 10,146 bytes, SHA-256
`8f54ada732c18e60ce4f1acec8daf5ba6774ac25b584eeea78ef9289c28e6370`.
No network attempts during packaging. The default packager reverified
the unchanged 0.1.13 clip IPK. No TV access, install or launch.
Host controls and the full npm suite passed. Synthetic Git for Windows
shell checks required running the offline suite outside the sandbox.
Repository lint and whitespace checks passed.

**Compatibility follow-up, 2026-12-17.** Private folder
`build/phase-2/c1-sub0-compat-20261217-001` holds the [read receipts](device-tests/c1-journal.md#hdmi-1-sub0-compatibility).
The local command `wsl -d Ubuntu --exec python3 -B build/phase-2/c1-sub0-compat-20261217-001/abi.py`
used the existing verifier with the two hash-checked resource providers.
The direct result (`direct-abi.json`, c6c791a46b9c) and wrapper result
(`wrapper.json`, ba199cc68598) passed. The host and ARM CMake commands
above were repeated with `$probe = 'build/phase-2/c1-sub0-compat-20261217-001'`
through the build and CTest steps only. Both ARM hashes matched the
originals. That host trace emitted the incorrect short window name.
No packaging or TV execution of either app. The npm checks and
`git diff --check` passed.

**Corrected window path and readiness installation, 2026-12-17.**
The commands above used `$probe = 'build/phase-2/c1-sub0-install-20261217-001'`
for the fresh builds. CTest checked the complete window URI. The trace
emitted `display/setDisplayWindow`. The updated local readiness binary
(`ba00ac5336a1`) passed 65 imports. The corrected picture binary
(`5f49262ea2cc`) passed 82 imports using
`wsl -d Ubuntu --exec python3 -B build/phase-2/c1-sub0-install-20261217-001/abi.py`
with the saved C1 providers. Both stayed local. Host controls, the full
npm suite, lint and whitespace checks passed.

`wsl -d Ubuntu --exec python3 -B scripts/package-hdmi-clip.py --sub0-readiness`
verified the original IPK. Only that [status reader was installed](device-tests/c1-journal.md#hdmi-1-sub0-readiness-installation).
Use `build/phase-2/hdmi-sub0-0.1.0/installed-bindings.json` for the
installed executable (`130d02e6207d`), manifest and icon. Installation
did not include launch.

**Status-only launch, 2026-12-17.** The [device journal](device-tests/c1-journal.md#sub0-readiness-launch)
records the installed 0.1.0 result. For local checks the CMake build,
CTest and trace commands above used
`$probe = 'build/phase-2/c1-sub0-status-20261217-001'`.
Host and ARM builds, CTest, `npm.cmd --offline run test:controls`,
`npm.cmd --offline test`, `npm.cmd --offline run lint` and
`git diff --check` passed. No repackaging or replacement of the
installed binary. The local host test exercises the controller and
does not cover native service registration.

**0.1.1 device trial, 2026-12-19.** The [installation and launch](device-tests/c1-journal.md#sub0-readiness-011-launch)
used the verified IPK above. For a separate local comparison, the host
and ARM CMake configure/build commands and CTest above ran with
`$probe = 'build/phase-2/c1-sub0-status-20261219-001'`. CTest passed
1/1 and both ARM targets linked. `(Get-FileHash "$probe/arm/multiview-hdmi-sub0").Hash`
matched the installed reader. No repackaging. `npm.cmd --offline run test:controls`,
`npm.cmd --offline test`, `npm.cmd --offline run lint` and `git diff --check`
passed. The TV alarm remains a device failure despite passing local tests.

## HDMI 4 and silent clip probe

The [0.1.13 native probe](../native/phase2-hdmi-clip/main.cpp) was built with
the existing ARM32 SDK. Direct ABI verification matched 168 imports across
11 dependencies. The offline packager checked the IPK contents and bound the
installed-file hashes. The 257,874-byte IPK is
`dist/io.github.tpapaz.multiview.hdmiwindow_0.1.13_arm.ipk` with SHA-256
`79f4d189113667a384ffac2ad0cb4825aa353ea05060a228a6698a47ac1f103b`.
The build, ABI and package receipts are under `build/phase-2/hdmi-clip-0.1.13/`.

From the repository root in PowerShell:

~~~powershell
$probe = 'build/phase-2/hdmi-clip-0.1.13'
$root = '/mnt/d/Development/webos-multiview'
$sdk = '/home/tasos/.cache/webos-multiview/202608/arm-webos-linux-gnueabi_sdk-buildroot'
wsl -d Ubuntu --exec cmake -S native/phase2-hdmi-clip -B "$probe/host" -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo "-DJSON_C_INCLUDE_DIR=$root/build/phase-2/entry-diagnostic-host-0.1.11/include"
wsl -d Ubuntu --exec cmake --build "$probe/host"
wsl -d Ubuntu --exec ctest --test-dir "$probe/host" --output-on-failure
wsl -d Ubuntu --exec cmake -S native/phase2-hdmi-clip -B "$probe/arm" -G Ninja -DCMAKE_BUILD_TYPE=MinSizeRel "-DCMAKE_TOOLCHAIN_FILE=$sdk/share/buildroot/toolchainfile.cmake" "-DLUNA_LIBRARY=$root/build/phase-1/firmware-inspection/native-idle/libluna-service2.so.3" "-DJSON_C_LIBRARY=$root/build/phase-1/firmware-inspection/native-idle/libjson-c.so.4" "-DCLOCK_LIBRARY=$root/build/phase-2/admission-runtime-20261111/librt.so.1" "-DPTHREAD_LIBRARY=$root/build/phase-2/admission-runtime-20261111/libpthread.so.0"
wsl -d Ubuntu --exec cmake --build "$probe/arm"
# Create an ABI receipt only in a fresh output slot.
wsl -d Ubuntu --exec python3 scripts/verify-hdmi-window-abi.py "$probe/arm/multiview-hdmi-clip" $probe --with-clip
wsl -d Ubuntu --exec python3 scripts/package-hdmi-clip.py
node --test tests/host/hdmi-clip-runner.test.cjs
node scripts/run-hdmi-clip.cjs --plan
~~~

The native test exercises normal overlap, cancellation, worker stalls
during startup, feed and unload, and worker termination on parent exit.
It also checks that missing exit status leaves cleanup uncertain. The runner test
simulates two connections, installed-file checks, a witnessed lifecycle,
and rejection of an attempt on a different boot. Version 0.1.13 passed the
C1 installation and idle lifecycle check. The [playback preflight](device-tests/c1-journal.md#hdmi-4-and-silent-clip-playback-preflight)
found zero of four required methods covered and submitted no launch.
The offline `--plan` output describes the runner’s initial lifecycle
stage. It does not read the trial history. The lifecycle attempt is
spent and [mixed playback remains untested](device-tests/current-plan.md#hdmi-4-and-a-silent-local-clip).

### Browser clip comparison

On 2026-12-20 the [offline browser check](research/c1-hdmi-interface-map.md#can-a-browser-clip-leave-hdmi-4-active)
used the private C1 engine from `build/phase-2/c1-browser-hdmi-capture-20261118-001/private/libcbe.so`
and the existing Unicorn dependency in `build/phase-2/c1-tuner-simulation-host/deps`.
The guest checks the engine hash before running. Keep the original result.
The verification command reads it without recording a new one.

~~~powershell
python -B build/phase-2/c1-browser-clip-20261220-001/browser.py
npm.cmd --offline run test:hdmi-browser
npm.cmd --offline run lint
git diff --check
~~~

Three activation cases and two sink cases matched the saved JSON.
SHA-256 prefixes are `28c35882b6b0` for the private guest and
`9623fe55b009` for `browser.json`. All 11 browser host tests passed.
These checks do not start a browser, decode video or contact a TV.
No application changes, new build, package or device trial.

## HDMI 1 ownership probe core

The [core](../native/phase2-media-registration/ownership.cpp) uses the SDK player as the parent. It passes the parent ID only to open and uses the fresh logical session ID for selection and cleanup. A failed stop still leads to one close attempt. The result records both acknowledgments and local teardown separately. A completed observation window provides no owner-association or picture evidence.

Run from PowerShell with the existing WSL environment and a fresh output directory under ignored `build/`:

~~~powershell
$probeBuild = 'build/phase-2/hdmi1-ownership-offline-local'
New-Item -ItemType Directory -Path $probeBuild -ErrorAction Stop | Out-Null
wsl -d Ubuntu --exec cmake -S . -B "$probeBuild/host" -G Ninja -DCMAKE_BUILD_TYPE=Release
wsl -d Ubuntu --exec cmake --build "$probeBuild/host" --target hdmi1-ownership-test
wsl -d Ubuntu --exec ctest --test-dir "$probeBuild/host" -R hdmi1-ownership-lifetime --output-on-failure
wsl -d Ubuntu --exec /home/tasos/.cache/webos-multiview/202608/arm-webos-linux-gnueabi_sdk-buildroot/bin/arm-webos-linux-gnueabi-g++ -std=c++14 -Wall -Wextra -Wpedantic -Werror -Os -fPIC -shared '-Wl,-z,defs' native/phase2-media-registration/ownership.cpp -lplayerAPIs -o "$probeBuild/libhdmi1-ownership.so"
~~~

**2026-11-22, offline.** All four root CTest cases passed. The [lifetime test](../tests/host/hdmi1_ownership_test.cpp) compiles the same core against a substitute SDK and port-1 session. It covers the complete sequence, failed registration, unusable IDs, ambiguous open, cancellation, failed selection, interrupted observation and teardown failures. The separate SDK link produced an 8,380-byte ARM32 shared library with SHA-256 `566332c59555dfac3ca8e68d15b79a99b2ae58c5cf9ebaaadd0cdbfeb8390201`. Its constructor, getter and destructor imports match exports in the saved C1 `libplayerAPIs.so.1` (`0b0f665415e6`). This checks those three symbols only. The [device adapter requirements](device-tests/current-plan.md#hdmi-1-move-after-startup) remain open. Packaging and TV execution have not occurred.

## Retained HDMI 4 control and immutable records

The [0.1.13 installation](device-tests/c1-journal.md#hdmi-4-and-silent-clip-0113-lifecycle)
superseded the single-input version under the same ID. Preserve the
51,124-byte control at `dist/io.github.tpapaz.multiview.hdmiwindow_0.1.12_arm.ipk`
with SHA-256 `cb7ec17381a23526299545300f5437c3d1fbeb12e45f1466adc05a71ec829e4f`.
Build, package and ABI records are in `build/phase-2/physical-candidate-0.1.12/`.
[Actual picture result](device-tests/c1-journal.md#0112-physical-hdmi-4--moving-picture-and-sound).

The build record retains its build-time archiveVerified false fact. The separate
package-validation.json binds its exact hash, ELF, manifest/version/schema and
IPK bytes. Later TV outcomes remain separate immutable captures. Do not rewrite
old receipts to make cleanup or a later device result appear to have happened
at build time.

The pinned validate-physical-candidate.py and package-physical-candidate.py are
as-built one-shot recipes. Their occupied outputs are preserved, and their old
preservation inputs include retired controls/IPKs. They are retained as current
artifact provenance, not rerunnable commands for the consolidated tree. A future
native revision needs a fresh version/output contract. No package is built here.

## Safe local plan and device execution

~~~powershell
node scripts/run-physical-candidate.cjs --plan
~~~

This hashes local sources/package and reports the plan without loading the TV
adapter. Live flags are owned by the prototype contract and require explicit
owner scope. Retain normal PowerShell foreground execution, prompt owner timer
cue and scheduled bounded collection. No dev server, GitHub Actions, automatic
commit/push, TV connection or install is part of any offline check.
