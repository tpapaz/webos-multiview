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
The [lab](../native/phase2-hdmi-sub0/main.cpp#L317-L325) has a 14 s work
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
  together. The [foreground controller](../native/phase2-hdmi-sub0/main.cpp#L267)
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
