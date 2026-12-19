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

The [source](../native/phase2-hdmi-sub0/main.cpp) builds three ARM targets.
`multiview-hdmi-sub0` contains only the status check. The separate
[`sub0-registration` target](#sub0-registration-014) checks the resource
client without acquisition. `sub0-picture-lab`
includes the direct display controller and the SDK resource client. It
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

### SUB0 Registration 0.1.4

**Packaged locally, host-tested and ABI-checked on 2026-12-19.**
The [C1 installation check](device-tests/c1-journal.md#sub0-registration-014-installation)
verified the files and generated role. A [subsequent single launch](device-tests/c1-journal.md#sub0-registration-014-launch)
confirmed subscription and removal on the TV. The
[direct client](research/c1-hdmi-interface-map.md#direct-registration-package)
uses the original app ID, executable name and empty `requiredACG`.
The [package guard](../scripts/package-hdmi-clip.py#L110-L133) checks the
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
  [new unregister reply checks](../tests/host/hdmi_sub0_test.cpp#L118-L136).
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
checks. The [ownership cases](../tests/host/hdmi_sub0_test.cpp#L71-L120)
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
C1 installation and idle lifecycle check. Mixed playback remains untested.
[C1 lifecycle result](device-tests/c1-journal.md#hdmi-4-and-silent-clip-0113-lifecycle)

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

## Current package and immutable records

IPK: dist/io.github.tpapaz.multiview.hdmiwindow_0.1.12_arm.ipk,51,124 bytes,
SHA256 cb7ec17381a23526299545300f5437c3d1fbeb12e45f1466adc05a71ec829e4f.
Build/package/ABI records: build/phase-2/physical-candidate-0.1.12/.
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
