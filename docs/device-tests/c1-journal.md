# C1 test journal

Reference: LG OLED C1, firmware 03.53.45 / SDK 6.5.3.
[Status](../../STATUS.md) · [Current disposition](current-plan.md)

Entries below retain their **as-used historical scopes and facts**. Old grant and
preparation wording is not current authorization or a replay queue. Current
permission/bounds live in the [current plan](current-plan.md); interpretation
corrections and saved-input locations live in the [evidence ledger](../research/c1-hdmi-evidence-ledger.md).

## InputCommon launch handler

**2026-12-25, OLED55C14LB, 03.53.45 reference firmware.** Two pinned
SFTP sessions retrieved three stock QML files. No app, input or audio
command, physical-input trial or visual observation.

**Home Assistant observations (UTC).** In each cycle the source, volume,
mute and on-state timestamp matched across the awake samples. We restored
standby after each check. These observations are separate from the file receipts.

| Local run | Off | Wake requested | On samples | Standby confirmed |
|---|---|---|---|---|
| Binding setup | 11:37:06 | 11:37:34 | 11:37:49, 11:37:57, 11:37:59 | 11:38:05 |
| Binding lookup | 11:40:41 | 11:40:45 | 11:40:59, 11:41:11, 11:41:21 | 11:41:28 |
| Delegator lookup | 11:45:29 | 11:45:29 | 11:45:42, 11:45:52, 11:45:58 | 11:46:03 |

**Local failure, inferred.** `build/phase-2/c1-inputcommon-20261225-001/`
retained no receipt, stderr or transport telemetry. Both Windows contexts
confirmed the same empty, unprotected output directory. The mandatory
preconnection protection check failed in the sandbox and passed in native
Windows in separate offline controls (`c1-inputcommon-acl-offline-20261225-002`
and `-003`). This strongly suggests a stop before connecting.

**Completed reads.** Each private folder under `build/phase-2/` passed
`node run-once.cjs --plan` and one native Windows `node run-once.cjs --one-read`.
Both runs are spent. Each allowed 64 KiB and nine reads per file, 3 s per
operation, 12 s of work and 15 s including cleanup. All file handles,
SFTP subsystems and connections closed without forced cleanup.

- **Binding lookup** in `c1-inputcommon-20261225-002/` (`a84ced960957`)
  checked 12 exact paths in InputCommon's `qml/` root, `Model/` and
  `ModelManager/`. Neither `LaunchParam.qml` nor `LaunchParamModel.qml`
  appeared. Two files totaled 14,173 bytes in 2.942 s, one read each,
  within three opens and 192 KiB total. `evidence/inventory.json` SHA-256
  `83129c0fc1e26b6ed1bac54f9ffb2dc8e93a9943b1142dc9b28a98a9fa9a72af`.
- **Delegator lookup** in `c1-launch-delegator-20261225-001/` (`822e0d22a746`)
  followed `GlobalVars.qml:2,33`. Only `Model/LaunchParamDelegator.qml`
  matched. The same filename was absent under `Service/`. Three reads
  retrieved 43,599 bytes in 2.055 s within one open and 64 KiB total.
  `evidence/inventory.json` SHA-256
  `4a3e2b583d277c99286eb481443b128fc55b94415c2d131aecefcf1a8f02c345`.

| Path relative to `qml/` | Bytes | Verified local SHA-256 |
|---|---:|---|
| `Model/GlobalVars.qml` | 4,171 | `9a580441e7b6c2c27461de858eeafbb9fd1d0416d408bbb91eef0c0e091a0f26` |
| `ModelManager/ModelManager.qml` | 10,002 | `1efc45ac8198af0b8ae90e837fa52eb8ff17b6784d736815b6a7ae7fc42f6b7e` |
| `Model/LaunchParamDelegator.qml` | 43,599 | `2b271fa4d0478e16128620f64fea6bb0e5dfe7c9021604913ee94f640120f969` |

## App switching library lookup

**2026-12-25, OLED55C14LB, 03.53.45 reference firmware.** Home
Assistant reported off, then on for one bounded filename check. The
source, volume and mute readings matched before and after the check.
We restored standby and Home Assistant confirmed off at 09:48 UTC.
These are separate Home Assistant observations. The saved receipt
covers only the lookup. No app, source, picture or audio command,
file transfer or visual observation.

The pinned read returned 48 bytes in 508 ms. The channel and connection
closed. The two readable directories were `/usr/lib` and `/lib`. The
known `/usr/lib/libums_pipeline.so.1` control matched. Neither directory
returned an ACB or AppSwitch library under the [checked names](../research/c1-hdmi-interface-map.md#can-the-older-acb-selector-reach-the-c1-hdmi-player).

Private `build/phase-2/c1-acb-20261225-001/lookup.cjs` (`3642387f3af6`)
passed `--plan` before `--one-read` (4 KiB, 8 s). The optional library
reader ran only its offline plan. `receipt.json` SHA-256
`8e59547bb15348b59c6ffa1e218a98ce8f0ea931988c200a2feb1e54fd9c04f2`.

## Decoder file for the GPS trace

**2026-12-24, passive reads only.** A pinned filename lookup returned
187 bytes in 413 ms and identified `/lib/firmware/vdec.bin`.
One pinned SFTP read retrieved that regular file, 5,509,236 bytes in
5.63 s. Both connections closed, including the shell channel, file
handle and SFTP subsystem. No TV write, firmware loading, power,
input or app action. This identifies the file on disk. Its runtime
selection and dual HDMI operation remain unknown.

Private folder `build/phase-2/c1-vdec-locations-20261224-001/`.
The fixed `lookup.cjs` (`6603a169fd0f`, 4 KiB, 8 s) wrote
`receipt.json` (`93cd6b024555`). The first local folder protection
attempt failed before connection. In a fresh slot,
`read-vdec-002.cjs` (`a41762734a1b`, one regular file, no symlinks,
16 MiB, 30 s) wrote `capture-002/inventory.json` (`84457afbcc71`).
Both readers used `--plan` or the equivalent first-slot plan before
`--one-read`. The retrieved SHA-256 was
`25564df13b361250283c123934c08dcc1f300c9d2774b73d8bd0b6e5e246cc3b`.

## Paired HDMI packet activity

**2026-12-24, OLED55C14LB, 03.53.45 reference firmware. Verified
receiver activity.** The owner connected the laptop to HDMI 1 and
the PS5 to HDMI 4. Windows showed an additional active 3840×2160
60 Hz desktop. Home Assistant reported TV on and PlayStation playing.
Viewing input and received video formats unknown. No settings changed.

The Windows sandbox stopped local folder protection before connection.
With folder protection established, the [collector](../../scripts/collect-hdmi-pair.cjs)
made one pinned connection, read the [two RAM reports](../../scripts/c1-hdmi-pair-activity.awk)
three times and confirmed closure. Timing is relative to collector start.

| Elapsed | HDMI 1 AVI | HDMI 4 AVI | Clock-off changes (1, 4) | Stable-valid changes (1, 4) |
|---|---:|---:|---|---|
| 393 ms | 130718 | 1513313 | 43, 95 | 15, 49 |
| 1450 ms | 130782 | 1513440 | 43, 95 | 15, 49 |
| 2527 ms | 130846 | 1513569 | 43, 95 | 15, 49 |

Result `packet_activity`. Both counts rose in both intervals.
[Alternating arrivals](../research/c1-hdmi-interface-map.md#can-paired-samples-distinguish-simultaneous-and-alternating-traffic)
remain possible. These counts establish neither frame rates nor concurrent
lock, acquisition or display. No power, input, app or screenshot action.

Private `build/phase-2/c1-pair-20261224T161733.979Z/inventory.json`
SHA-256 `d2b1c5155084abb79a0bd39f686b596d962cc0ed8e8f143ceea418853a03de43`.

## Display firmware selection flags

**2026-12-24, OLED55C14LB, 03.53.45 reference firmware.** Under the
owner's unattended power authorization, Home Assistant reported off,
on for one pinned read, then off again. The TV returned 14 bytes
in 382 ms. Channel and connection closed. In the first 1022 bytes
checked on the TV, no display option matched and the year field
was present without the prefix `20`. The file check was inconclusive.
No raw boot arguments left the TV. No input, app, screenshot or
firmware operation was requested. No visual observation.

Private `build/phase-2/c1-pqe-selection-20261224-001/receipt.json`
SHA-256 `23de001ca4e393c840efeb31af6fc32f1a36ae87d1becca631acc26c6e68823b`.
[Embedded selection replay](../research/c1-hdmi-interface-map.md#which-embedded-image-do-the-c1-flags-select).

## Encoder library lookup

**2026-12-24, OLED55C14LB, 03.53.45 reference firmware. Incomplete.**
One saved-endpoint attempt to read `/usr/lib/libhal_lg115x.so.2`
timed out before SFTP and closed in 3.072 s. Zero bytes saved, no
retry or power action. TV power and library availability remain unknown.
Private `build/phase-2/c1-venc-services-20261224-001/capture-002/inventory.json`
SHA-256 `afa20961038ecc000244f90b399eb903e6f08382820f7d0fdc05132a6a7bd98e`.
The earlier local directory protection check failed before connecting.

## Encoder and video adapter reads

**2026-12-24, same reference TV. Completed.** With the owner's
unattended power authorization, Home Assistant reported off, then on
for each read and off again after each. Two separate pinned, read-only
transfers each closed their file, subsystem and connection. The first
library identified the second dependency. Private receipts are under
`build/phase-2/c1-venc-services-20261224-001/`.

| File in /usr/lib | Bytes / duration | Receipt and SHA-256 |
|---|---|---|
| `libhal_lg115x.so.2` | 1,379,156 / 2.704 s | `capture-awake/inventory.json` · `5b11bf49d36022e41302e431b959491cffd6b083f66d68eefb4d2a5251fd35cc` |
| `libkadaptor.so.2` | 4,616,960 / 5.162 s | `adapter/inventory.json` · `d32b1ee586060b4a8d7bc437d7a4037aeae9803db652da1b1134f1c83a4b5817` |

No input change, test app launch, screenshot or encoder request was
sent. No owner observation of the screen. [Offline interpretation](../research/c1-hdmi-interface-map.md#what-do-the-installed-encoder-libraries-request).

## Video sink provider lookup

**2026-12-21, OLED55C14LB, 03.53.45 reference firmware. Completed.**
One pinned connection, one filtered query, normal closure. The service
directories contained 137, 1 and 74 files respectively under
`/usr/share/luna-service2/services.d`, `/var/luna-service2/services.d`
and `/usr/share/dbus-1/services`. The filtered hub list succeeded and
showed `com.webos.service.tvrm` and `com.webos.media`. Registrations also
named the legacy broadcast video sink for ATSC and DVB. No exact
`com.webos.service.videosinkmanager` or distinct display controller
matched. The four candidate file checks were negative. No service
invocation, playback or settings change. Scope ends here.

Private `build/phase-2/c1-sub0-services-20261221-002/catalog.json`
SHA-256 `fc07b0e775fc63da535b0ccac3ad4ea577c6f5f94a2d6f52a0955656bc9e12b8`.
Same `catalog.cjs` hash as the earlier attempt below.

**2026-12-21, OLED55C14LB, 03.53.45 reference firmware. Incomplete.**
One transport attempt failed during connection and closed. Zero queries
ran. Power, service registration and provider identity remain unknown.
No retry or TV action. Private `build/phase-2/c1-sub0-services-20261221-001/`
contains `catalog.cjs` (SHA-256 `461f9fd1f609ca07564b6787990686b83148943024f4bbc7294955e238324b59`)
and `catalog.json` (`95a5611fbde0cc4fd55de55ca130e0b514537f922bbd233de2cef3420e1fda57`).

## Saved AV mute manager

**2026-12-20, OLED55C14LB, 03.53.45 reference firmware.** One pinned
SFTP connection read only `/usr/sbin/avmutemanager` (189,956 bytes)
and closed normally, 10:22:00.177–10:22:01.205 UTC. No service calls,
playback or input changes. Runtime behavior remains untested.
Private `build/phase-2/c1-sub0-mute-20261220-001/receipt.json` SHA-256
`392b0a4facd52251ab3bb0c57136d582344afa2adfbc4bf78161896e851fe846`.
[Offline use](../build.md#sub0-unmute-replay).

## HDMI 1 timing on Home

**2026-12-20, OLED55C14LB, 03.53.45 reference firmware. Verified fresh
HDMI 1 receiver timing.** The owner confirmed Glasshouse Home stayed
visible without a preview or input switch and normal operation afterward.
The laptop was on HDMI 1 and the PS5 on HDMI 4. We changed only Windows
display modes. No TV app launch, receiver request, playback or TV write.

| Windows LG active signal | Port 3 stable dimensions, two samples | PHY lock | AVI receive IRQ #109 | Sample interval |
|---|---|---|---|---|
| 1080p60 | 1920 × 1080 twice | Both | 67517 → 67593 | 1266 ms |
| 720p60 | 1280 × 720 twice | Both | 70040 → 70118 | 1299 ms |
| 1080p60 | 1920 × 1080 twice | Both | 71546 → 71625 | 1316 ms |

Windows supplied the refresh rate. The TV filter retained dimensions,
lock and counts. Vertical and horizontal measurement, VSYNC and AVI change
counters stayed zero. All nine checks before, between and after samples
found Home in front, MAIN and SUB0 disconnected and no MAIN or SUB scaler
held. Each pinned connection closed. The final baseline inventory already
had an HDMI input and receiver together. All six subsequent inventories
recorded the pair `HDMI_INPUT[0]` and `VHDMIRX[1]` on one row.
The holder's identity and continuity across connections are unknown.
This test observed no SUB0 picture and did not exercise a cold start.

**Setup stops.** The first attempt stopped on one locked 3840 × 2160
sample. Windows confirmed 4K60. A 1080p desktop still produced 4K60
until the active timing was explicitly set. The first true 1080p attempt
stopped at inventory before any receiver read. The cause was not retained.
The owner reconfirmed normal Home without playback before the fresh run.
Afterward Windows again reported duplication, desktop 1920 × 1200 and LG
active 3840 × 2160 at 60 Hz.

Private receipts under `build/phase-2/c1-passive-timing-20261220-`
(suffix and SHA-256 below). [Reader and bounds](../build.md#passive-hdmi-1-timing)

| Receipt | SHA-256 |
|---|---|
| `001/baseline.json` | `742fef8473f49cda0e8964caa545ced6607a3bd5cad5cb188b468d3df2aa0583` |
| `002/baseline.json` | `009629c4c1d357007ed507fffa5584cff0486281102609b37b8ad3bef9f2e769` |
| `003/baseline.json` | `c64afc9b340edb1fbcfb99a8e71bf9fb029a4786485e6e986d41d30632244209` |
| `003/change.json` | `ce636bd9a9ce7de991f85385d1997e63c40b91ae7642b1ea2e3801018afa78f6` |
| `003/restore.json` | `6946902301dc03981567e8ce57b5cbd2bdb70b3a96e3ed1e30cf1a3df21c40fa` |
| `003/restored-display.txt` | `e77f836db54971cec9e3445dbf3699f21d9d052ff32b6af396a30c6db3d0b9e7` |

## SUB0 Resource 0.1.5 launch

**2026-12-20 local time, OLED55C14LB, 03.53.45 reference firmware.
One launch passed. All three SUB_SCALER units were granted and released.**
The owner confirmed Glasshouse Home without preview or sound and was
ready for OK. One pinned session checked the [stopped installation](#sub0-resource-015-installation),
all three file hashes, private role hash, both unused trace paths and
foreground Home. SAM acknowledged one launch. The app opened the
resource client only after OK.

| App elapsed time | Evidence from the 41-stage trace |
|---|---|
| 411 ms | Awaiting OK |
| 1,428–1,441 ms | Private client opened, registration validated, both subscription replies accepted |
| 1,443 and 1,446 ms | Same ID empty, no other SUB holder, MAIN ownership consistent |
| 1,446–1,448 ms | One `tryAcquire`, one acknowledgment and one valid `acquireComplete` |
| 1,451 ms | Inventory confirmed own SUB indices 0, 1, 2. Full release began |
| 1,453–1,456 ms | Positive release reply, then same ID present with empty resources **before** unregister |
| 1,458–1,461 ms | Matching removal reply, row absent, subscription count 2, local cancellation and private close succeeded, result 0 |
| 2,963–3,118 ms | Exit intent 0, SDL quit, worker join and public close |

The [client checks](../research/c1-hdmi-interface-map.md#sub0-resource-client-verification)
compared MAIN ownership across five inventory snapshots. The redacted
trace records the comparisons, not whether MAIN was occupied or idle.
The held and empty observations were 5 ms apart. They establish a brief
allocation cycle only. No HDMI receiver, display connection, playback,
failure injection or policy edit. No evidence of sustained video.

**Exit and restoration.** Running at 690 and 1,988 ms from dispatch,
absent at 4,097 and 6,299 ms. The two new SAM rows appeared close first.
The TV timestamps put exec at 23:29:49.647550 and close at 23:29:52.807358,
3,159.808 ms apart with wait status 0. Both mode-0600 trace copies matched
(639 bytes). Home returned and SSH closed. The owner saw green, then Home,
and confirmed normal remote and sound. This attempt is spent.

The single-use command `node build/phase-2/c1-sub0-resource-015-20261220-001/once.cjs --once`
returned 0. Offline review matched the trace, receipt, installed hashes
and timestamp order. Retain the following SHA-256 records beside the runner.

| Evidence | SHA-256 |
|---|---|
| `resource.json` | `234c7ae8ed19998b29b601bf7f991944707404dd5e4264550fb16202306ca96d` |
| `stages.log` | `242020615348b6de358509a364fa3379f1378152bc8327054a23d1a35ccbd60f` |

## SUB0 Resource 0.1.5 installation

**2026-12-20 local time, OLED55C14LB, 03.53.45 reference firmware.
Installed and stopped. No launch.** The owner reported Glasshouse Home
without a preview. The pinned session confirmed Home, stopped 0.1.4,
its three installed file hashes and both unused 0.1.5 trace locations.
The local and staged [Resource IPK](../build.md#sub0-resource-015)
matched the recorded SHA-256. One install upgraded only
`io.github.tpapaz.multiview.hdmisub`. SAM listed 0.1.5 and the installed
executable, appinfo and icon matched `installed-bindings.json`.

The generated manifest changed only in version from [0.1.4](#sub0-registration-014-installation).
The private role and app client file were byte-identical. The regular
role matches the executable, allows the app ID and `com.webos.rm.client.*`
and restricts that pattern's inbound and outbound peers to `com.webos.media`.
The app ID's own client groups remain public only.

Three `queryServicePermissions` reads covered the media service,
`com.webos.rm.client._*` and a synthetic matching name. Each reply
matched the corresponding [earlier lookup](#sub0-resource-client-permissions)
byte for byte. Both client subjects gave the same exact path intersections.

| Direction | Methods | Shared group |
|---|---|---|
| Client to media | `registerPipeline`, `subscribe`, `getActivePipelines`, `tryAcquire`, `release`, `unregisterPipeline` | `private` for all six |
| Media to client | `acquireComplete` | `private` |

These are metadata checks. No client was registered and no media
method was invoked. Home remained foreground at the final check, the
app was stopped and neither trace existed. Staging was removed and SSH
closed. No acquisition, playback, input switching or policy edits.
Runtime admission and recovery remain unknown.

Private evidence under `$run = 'build/phase-2/c1-sub0-resource-015-20261220-001'`.
The single-use command `node "$run/install.cjs" --install-once` returned
0. The receipt spans 4,812 ms. Preserve the following SHA-256 records.

| Evidence | SHA-256 |
|---|---|
| `install.json` | `80796d6b46db205da43c0fdf341da528d86ea61e6f979c903244902cdbfe5df0` |
| `manifest.json` | `eb64d8b72515e0a451ccf37bf046ec16e982d065b9ee8b4944c980580e32335a` |
| `private-role.json` | `1c5ac43de5cb50355eac4823178b5ba1316c3d9c5c90e93f1eaf540eda5ad5d1` |
| `app-client.json` | `eb5c2bd9fe8fcdc78b8ff8f9a7b338675c9d109c0ad2879d3b494c32889317b1` |
| `media.json` | `c54d1d0d2dec854d164ce838fad510d65168dac9e79920c3d526b39c22660881` |
| `callbackPattern.json`, `example.json` | `32962b8d3607c9afebb4fad369381297ced4582b9d4ad87e3348f2862d53128d` |

## SUB0 Registration 0.1.4 launch

**2026-12-19, OLED55C14LB, 03.53.45 reference firmware. One launch,
direct subscription and removal confirmed, normal exit.** The owner
confirmed Glasshouse Home without preview and was ready for OK. One
pinned session checked stopped 0.1.4, all three installed hashes, both
unused trace paths and Home. SAM acknowledged one launch.

| App elapsed time | Recorded result |
|---|---|
| 399 ms | Awaiting OK |
| 1,365–1,370 ms | Opened the private resource client after opt-in |
| 1,375 ms | Validated the registration ID and began subscription |
| 1,377 ms | Received both validated replies and began unregister |
| 1,380 ms | Matched removal reply, final subscription count 2, local cancellation and private close succeeded, result 0 |
| 2,882–3,056 ms | Exit intent 0, SDL quit, worker join, public unregister and closed 0 |

**Exit review.** SAM listed the app running at 700 and 1,993 ms from
dispatch, absent at 4,092 and 6,312 ms. Home was foreground again. The
runner returned 1 with `stagePass:true` and `cleanExit:false` because
its combined log returned the two new rows in close-then-exec order.
The original receipt is unchanged. Offline review found exactly one
exec at 21:18:12.907959 and one close at 21:18:16.025627 on the TV clock,
wait status 0. The 3,117.668 ms interval agrees with the trace and
running samples. The two mode-0600 copies of the 448-byte trace matched.
SSH closed. No relaunch, acquisition, playback, observer or policy change.

**Owner observation.** Green outline, then Home. Home, remote and sound
normal. The attempt is spent. The [scope of confirmation](../research/c1-hdmi-interface-map.md#direct-registration-package)
is limited to this client and exchange.

Private evidence under `$run = 'build/phase-2/c1-sub0-registration-014-20261219-001'`.
The single-use command was `node "$run/once.cjs" --once`. The offline
review `node "$run/verify-exit.cjs" --record` and read-only recheck
`node "$run/verify-exit.cjs"` both returned 0.

| Evidence | SHA-256 |
|---|---|
| `registration.json` | `f902135412c9c2ab6a952152d37ab2e7abf5ddf2717bf725d6653642a8bbd313` |
| `stages.log` | `753566d83fcf22e8f4909dfa7934c8d9fd28c789eba24a461109873b93328638` |
| `exit-review.json` | `ace48e11619d12c175cb588f20cc92b0da9f8cae6fc73daab1ff59a4b5800837` |

## SUB0 Registration 0.1.4 installation

**2026-12-19, OLED55C14LB, 03.53.45 reference firmware. Installed,
verified while stopped, never launched during this check.** The owner
reported Glasshouse Home with no preview. The pinned session verified
Home, stopped 0.1.3, its three file hashes and unused 0.1.4 trace paths.
The [staged 0.1.4 package](../build.md#sub0-registration-014) matched
its SHA-256. Only `io.github.tpapaz.multiview.hdmisub` was upgraded.
SAM listed 0.1.4. The installed executable, appinfo and icon matched
`installed-bindings.json`.

The generated manifest changed only in version from the [0.1.2
baseline](#sub0-resource-client-permissions). The private role and app
client file were byte-identical to that baseline. The regular role
names this executable and allows the app name and `com.webos.rm.client.*`.
The resource pattern has `com.webos.media` as its sole inbound and
outbound peer. The app ID's client groups remained public only.
No new bus permission queries or runtime client registration.

The final checks found Home foreground, the app stopped and neither
trace path occupied. Staging was removed and SSH closed. No launch,
acquisition, playback, input switching or policy edits. The single-use
command `node build/phase-2/c1-sub0-registration-014-20261219-001/install.cjs --install-once`
returned 0. The receipt spans 4,490 ms. Retain the following private
files beside the installer.

| Evidence | SHA-256 |
|---|---|
| `install.json` | `a499778f01c1f4ae8edc8b7a39cdf7f81c1133972532d86e8692e8b97342ed90` |
| `manifest.json` | `a916818832c3aea7c289c9083d2ed73217eebfa0fa23e97b2484d3d873aaeda5` |
| `private-role.json` | `1c5ac43de5cb50355eac4823178b5ba1316c3d9c5c90e93f1eaf540eda5ad5d1` |
| `app-client.json` | `eb5c2bd9fe8fcdc78b8ff8f9a7b338675c9d109c0ad2879d3b494c32889317b1` |

## SUB0 Registration 0.1.3 launch

**2026-12-19, OLED55C14LB, 03.53.45 reference firmware. Installed,
launched once, exited 77 before resource client creation.** The owner
confirmed Glasshouse Home with no preview. The installer checked Home,
the stopped 0.1.2 files and unused registration trace paths, verified the
staged [IPK](../build.md#sub0-registration-013), upgraded only
`io.github.tpapaz.multiview.hdmisub` and removed staging. A second pinned
connection verified the stopped 0.1.3 executable, manifest and icon,
unused trace paths and Home before SAM acknowledged one launch.

| App elapsed time | Observed stage |
|---|---|
| 0–141 ms | App LS2 registration, dispatch, SDL startup, drawing and focus check |
| 389 ms | Awaiting OK |
| 1,256 ms | OK accepted, observer stage entered |
| 1,360 ms | Subscription, local unregister, removal and destroy flags all 0. Result 77. No `rm-create`, `rm-register` or `rm-unregister` stage. |
| 2,862–3,014 ms | Exit intent 77, graphics cleanup, SDL quit, dispatcher join, app LS2 unregister and `closed` |

The [early return](../research/c1-hdmi-interface-map.md#registration-only-client)
left subscription confirmation and server removal **untested**. No
resource client existed to clean up. SAM logged one exec and one close
with wait status 19712 (exit 77). The app appeared at 690 and 1,996 ms
after dispatch and was absent at 4,095 and 6,291 ms. Home was foreground
again. Both connections closed. No external monitor, second launch,
scaler request, HDMI acquisition, playback or policy change.

**Owner observation.** Amber, red, then Home. The owner confirmed normal
Home, remote and sound. The attempt is spent.

Private evidence in `build/phase-2/c1-sub0-registration-20261219-001/`.
From the repository root with `$run = 'build/phase-2/c1-sub0-registration-20261219-001'`,
the single-use commands were `node "$run/install.cjs" --install-once` and
`node "$run/once.cjs" --once`.
The installer passed. The observer runner returned 1 for the failed trial.

| Evidence | SHA-256 |
|---|---|
| `install.json` | `1d22e28a2ea4421645022ee56b000e118d350d6fca0f73669d4ae3975c8a0ca5` |
| `registration.json` | `82d9a0dfb36778fc58b073aee445318171835c62d919564780d3f0bd1731abed` |
| Both aliases of the 353-byte private stage file, mode 0600 | `b3f36363d636ac601427d9f56c949ba4c9c8bc143956f46c090cf9a315cf3099` |

## SUB0 resource client permissions

**2026-12-19, OLED55C14LB, 03.53.45 reference firmware. Verified metadata.**
The owner reported the TV on. One pinned connection closed after 2,218 ms
of work and four `com.webos.service.bus/queryServicePermissions` queries.
The installed appinfo and executable matched [Readiness 0.1.2](../build.md#sub0-readiness-012).
Its generated manifest pointed to the checked private role and app client
file. The regular role matched the reader executable, allowed
`com.webos.rm.client.*` and listed `com.webos.media` in both directions.
The main app client file listed only `public`.

The other three lookup keys below were metadata subjects only. We compared
each with the fourth subject, `com.webos.media`, using exact API paths
and client groups in the sending direction.

| Resource client lookup | Media methods with overlap | Callbacks with overlap |
|---|---|---|
| Broad pattern `com.webos.rm.client.*` | 5/5 | 0/2, exact callback rules absent |
| Library pattern `com.webos.rm.client._*` | 5/5 | 2/2 |
| Synthetic name matching the library pattern | 5/5 | 2/2 |

The latter two replies were byte-identical. All seven exact intersections
were `private`. [Method details and caller path](../research/c1-hdmi-interface-map.md#native-sub-scaler-reservation).
**Runtime admission and SUB allocation remain unknown.** No name registration,
app launch, media call, HDMI acquisition, playback, display or policy change.

Private evidence in `build/phase-2/c1-sub0-role-20261219-001/` (SHA-256).
The receipt includes every file and successful query hash.

| Evidence | Hash |
|---|---|
| `read.cjs` | `272dcdc9a3455081a826d9db9aeb11b878c05597db21a8e6253b2b0a9438ef4d` |
| `receipt.json` | `26cb129ba139d9a9288b266158f04cd49feebdef242a97ab4fb146c4518d16be` |
| `private-role.json` | `1c5ac43de5cb50355eac4823178b5ba1316c3d9c5c90e93f1eaf540eda5ad5d1` |
| `media.json` | `c54d1d0d2dec854d164ce838fad510d65168dac9e79920c3d526b39c22660881` |
| `wildcard.json` | `94b1e19437b3b5c0a8a0ce4a0227d4c5d2b11f8c21ad34c9d3ecf13a957de39f` |
| `callbackPattern.json`, `example.json` | `32962b8d3607c9afebb4fad369381297ced4582b9d4ad87e3348f2862d53128d` |

## SUB0 Readiness 0.1.2 launch

**2026-12-19, OLED55C14LB, 03.53.45 reference firmware. Verified display
status read.** The owner confirmed Glasshouse Home with no preview. The
installer verified Home and the stopped 0.1.1 reader, checked the staged
[IPK](../build.md#sub0-readiness-012) and upgraded only
`io.github.tpapaz.multiview.hdmisub`. It confirmed 0.1.2 was stopped
and removed staging. The manifest, reader (`227c7a1c9aa9`) and icon
matched the expected hashes. Both trace slots were unused.

SAM acknowledged one launch from Home. The nine-second monitor matched
one app-originated `com.webos.service.videooutput/getStatus` request
(`subscribe:false`) to one successful reply by token and reversed unique
endpoints. Both MAIN and SUB0 appeared once with `connected:false` and
an empty or `unknown` context. No other display method from the app
appeared. The owner saw a green outline.

| Reader elapsed time | Stage |
|---|---|
| 0–5 ms | Registered the app name and reached identity, attach and dispatcher startup |
| 13–69 ms | SDL initialization to window creation |
| 126–455 ms | Focus check to status query |
| 455–472 ms | Status query to parsed result 0 |
| 5,484–5,653 ms | Exit intent 0, graphics cleanup, SDL quit, worker join, unregister and closed |

TV log clock recorded exec at 18:51:16.404461, a duplicate-name message
at 18:51:16.442636 and SAM APP_CLOSED at 18:51:22.082529 with wait
status 0. The warning coexisted with a successful exchange. Its source
remains unknown. The reader was running at 766 and 2,502 ms after
dispatch and absent at 6,499 and 8,407 ms. Home was foreground again.
The owner confirmed normal Home, remote and sound. Both pinned connections
and the monitor closed. No HDMI acquisition, playback, input switching,
scaler request, display changes through videooutput or policy edits.
This closes the read test. Scaler availability and write access remain unknown.

Private receipts in `build/phase-2/c1-sub0-status-20261219-002/` (SHA-256)

| Evidence | Hash |
|---|---|
| `install.json` | `0b356731d7c5a25ceb4d24be62a06554158bbadc949eb2e8655d0b0299942807` |
| `status.json` including the complete stage sequence | `acec319647ce936d9b624ac6973c4ce20702be51d9f755f44bf8c6635d37edf2` |
| Both private 246-byte `readiness-0.1.2.log` aliases, reconstructed from the sequence | `f63f74e0ee7ea141c9880cacfe4595d431633098c64a9431cab4a79a2c02b353` |

## SUB0 Readiness 0.1.1 launch

**2026-12-19, OLED55C14LB, 03.53.45 reference firmware.** The owner
confirmed Glasshouse Home with no preview or sound and a powered PS5
on HDMI 4. Home was foreground before installation and launch. The
installer found 0.1.0 stopped, verified the staged [0.1.1 reader](../build.md#sub0-readiness-011)
and upgraded only `io.github.tpapaz.multiview.hdmisub`. Version 0.1.1
was listed and stopped. Staging was removed. The installed manifest,
executable (`c5ff9f4e84c3`) and icon matched all three expected hashes.

SAM acknowledged one launch. New app-specific log entries follow.

| TV log clock | Event |
|---|---|
| 18:18:11.952521 | Launcher exec for the verified reader |
| 18:18:12.004460 | LS2 reported the same app name already existed |
| 18:18:39.986904 | SAM APP_CLOSED with raw wait status 14 (SIGALRM) |

The app appeared in running samples from 771 through 11,614 ms and was
absent at 30,085 ms. The nine-second app-filtered monitor saw no matching
`getStatus` request. It ended before the process did. Display access is
**unknown**. The [28.034 s interval](../research/c1-hdmi-interface-map.md#sub0-readiness-startup)
fits the reader's alarm. No normal stage code was available.

The owner reported a stuck loader followed by Glasshouse Home and supplied
photos of both. No colored outline was reported. Home was foreground again
and the owner confirmed normal sound and remote response. The monitor and
both pinned connections closed. No retry, HDMI acquisition, playback,
input switch, scaler request, policy edit or picture build deployment.

Private receipts in `build/phase-2/c1-sub0-status-20261219-001/` (SHA-256)

| File | Hash |
|---|---|
| `install.json` | `9ce8aef72c30acf39a220d713ccb954a5138872b566017095d1de2c12f9606bf` |
| `status.json` | `8e78cb2c960b5af75c5edc5dd2f44bf9edaa1fd3988d796484e54f2676252813` |

## SUB0 readiness launch

**2026-12-17, OLED55C14LB, 03.53.45 reference firmware.** The owner
dismissed the screensaver and confirmed Glasshouse Home. The installed
0.1.0 manifest, status executable (`130d02e6207d`) and icon matched
the [installation](#hdmi-1-sub0-readiness-installation). The app was
absent from the running list. SAM acknowledged exactly one normal launch.
The owner saw loading and a return to Home, with no outline reported,
and confirmed normal operation, sound and remote control.

| TV log clock | Own-app evidence |
|---|---|
| 20:37:06.448636 | Launcher exec for the readiness binary |
| 20:37:06.621551 | LS2 reported that the service name `io.github.tpapaz.multiview.hdmisub` already existed |
| 20:37:06.792000 | SAM APP_CLOSED with wait status 256, normal process exit code 1 |

The exec-to-close interval was about 343 ms. SAM showed no running
instance at 832, 2634, 6494 or 8390 ms after dispatch on the host.
The app-filtered monitor saw no matching `getStatus` call. The
[startup failure](../research/c1-hdmi-interface-map.md#sub0-readiness-startup)
preceded the query. Access remains **unknown**. No retry, acquisition,
playback, input switching, deployment or policy change. The launch
connection and five bounded read-only log checks closed. No further
launch is authorized by this run.

Private receipts in `build/phase-2/c1-sub0-status-20261217-001/` (SHA-256)

| File | Hash |
|---|---|
| `status.json` | `072dc37d877df012f264c7a963c91fca38bfd51e2eb59e054e9989069bac9338` |
| `pair.json` | `c04b48f6ebb2ce2cc44ca7c20d702421ea7d6f0eabf88f4f31905f4949dcd3a4` |
| `registration.json` | `ad53c34cb51527ee4883459d9f3ed0aa5b43c9214300b2d52c4a87761f0553b7` |

## HDMI 1 SUB0 readiness installation

**2026-12-17, OLED55C14LB, 03.53.45 reference firmware.** The owner
confirmed the TV was on and authorized installation and permission
comparison only. The new ID was absent before installation. The staged
[readiness IPK](../build.md#hdmi-1-on-sub0) matched its receipt. The
developer installer reported success for `io.github.tpapaz.multiview.hdmisub`
0.1.0. The installed list confirmed the version and the running list
showed the app absent. Temporary staging was removed. The installed
manifest, executable (`130d02e6207d`) and icon matched all three saved
hashes. Both pinned connections closed normally.

Three bus metadata queries returned four client groups for the installed
ID, up from three [before installation](#hdmi-1-sub0-compatibility).
We compared exact and wildcard rules for the same paths in both snapshots.

| Declared group coverage | Before | Installed |
|---|---|---|
| videooutput `getStatus`, `register`, `connect`, `setVideoData`, `display/setDisplayWindow`, `disconnect`, `unregister` | 0/7 | 7/7 |
| media `registerPipeline`, `tryAcquire`, `release`, `unregisterPipeline` | 0/4 | 0/4 |

No launch, picture binary deployment, media or display call, input
switch or manual policy change. Runtime admission remains unknown.
Private receipts in `build/phase-2/c1-sub0-install-20261217-001/` (SHA-256)

| File | Hash |
|---|---|
| `install.json` | `635471254f96eb50915c324bdba5e864a510c9ab6b1cc45e31bd513eea6222d5` |
| `after.json` | `58a39a20c605f16caef8767dc4fddf6c863764f27e916b2f5e1e6a7f844a8881` |

## HDMI 1 SUB0 compatibility

**2026-12-17, OLED55C14LB, 03.53.45 reference firmware.** The owner
reported the TV awake on Home. Two pinned read-only connections closed
normally. The first resolved and read the C and C++ resource clients
and queried the bus about the uninstalled `.hdmisub` ID, media and
videooutput. The second checked the [corrected window path](../research/c1-hdmi-interface-map.md#sub0-client-compatibility)
against fresh app and videooutput metadata. Five permission queries in
total. No app installation or launch, resource requests, display calls,
input changes or policy edits.

Both library links resolved in `/usr/lib` to version 1.0.0. The C wrapper
was 17,820 bytes. The 99,736-byte C++ provider matched the retained copy.
The hub returned three client groups for the app ID on each read. None
matched the four media or seven display methods, including `getStatus`
and `/display/setDisplayWindow`. The latter had an exact rule and a
wildcard. The original root path matched only a wildcard. This is a
pre-install snapshot. Runtime admission and HDMI playback were untested.

Private records in `build/phase-2/c1-sub0-compat-20261217-001/` (SHA-256)

| File | Hash |
|---|---|
| `compat.json` | `8920b53ff9da8560c0ebfbad03c623bb1e3d3b94c42b96aa3e8fa426b948a043` |
| `window.json` | `edcff2398da96dbdbae664fb517ec46e2efaaafe4e06d863d013b69a7239575c` |
| `c.elf` | `2eda533b0a2f72191d78eb10fb7f9ce359b7a507ecb7ae617a72bbea3a16cb99` |

## AVF provider lookup

**2026-12-15, OLED55C14LB, 03.53.45 reference firmware.** The owner
reported both HDMI sources idle. One pinned read-only connection completed
one bounded lookup and closed. The hub client list returned successfully.
No `com.webos.service.avf` registration or matching `Name=` entry appeared.
`com.webos.service.videooutput` appeared in both checks as a positive control.

| Declaration directory | Service files examined |
|---|---:|
| `/usr/share/luna-service2/services.d` | 137 |
| `/var/luna-service2/services.d` | 1 |
| `/usr/share/dbus-1/services` | 74 |

The other three paths checked were absent (`/etc/palm/services`,
`/usr/share/luna-service2/services`, `/etc/luna-service2/services.d`).
The filters also checked service name components `avfservice`, `livezoom`,
`magiczoom` and `myzoom`. No matches appeared. No service activation,
AVF call, app launch, input switch or playback was requested. This
snapshot cannot rule out a provider under another name or in another state.

Private files in `build/phase-2/c1-avf-provider-20261215-001/` have SHA-256
`0e89b26296f80f66317effb96ac4c15e94a578fb086778b38eda5beb7e18fab8`
for `read.cjs` and
`5f89dc63283ec25f18616fa9d8cd391a54b11b408bb40303cee32ca87a62a396`
for `lookup.json`. [Offline check and decision](../research/c1-hdmi-interface-map.md#can-avf-select-hdmi-1-for-pip)

## Display providers on the C1

**2026-12-12, OLED55C14LB, 03.53.45 reference firmware.** Three bounded,
pinned read-only connections completed and closed. The first
[hub client list](https://www.webosose.org/docs/tools/commands/ls-monitor/)
showed `com.webos.service.videooutput` and no exact `com.webos.service.tv.display`
or `com.webos.service.tv.avblock`. The follow-ups checked alternate names,
service declarations, executable digests and the UTP display configuration.
No app launch, service activation, setter, playback or input switch was
requested. The viewing state was unspecified.

| Registered service | Executable | SHA-256 prefix matching the saved C1 file |
|---|---|---|
| `com.webos.service.utp.display` | `/usr/sbin/utp-dvb` | `745ff06f5eef` |
| `com.webos.service.legacybroadcast.display` | `/usr/sbin/legacy-broadcast-dvb` | `aca6401ce435` |
| `com.webos.service.videooutput` | `/usr/sbin/videooutputd` | `e3f86a398e68` |

The service-file check covered `Name=` entries in 137 Luna files under
`/usr/share`, one under `/var` and 74 D-Bus files. No exact
`com.webos.service.tv.display` appeared. The mock service declared
`com.webos.service.tv`. The UTP and legacy names above had separate
registrations. The checks cannot exclude a provider in another state.
The installed `/etc/palm/utp/services/display.broadcast.json` was 218 bytes.
[Offline method table and routing conclusion](../research/c1-hdmi-interface-map.md#can-the-registered-display-services-select-sub0-before-acquisition)

Private evidence under `build/phase-2/c1-display-provider-20261212-001/`.
The original [November lookup](#display-provider-hub-lookup) issued zero queries.

| Collection and receipt | SHA-256 of receipt |
|---|---|
| `read.cjs` → `summary.json` | `f975cf50d78091cbe689185e1312f45ece47c2795abc06961fa2ee1c14231c31` |
| `catalog.cjs` → `catalog.json` | `c4e81fe950c1b9de326f391348933b8a3beba20593d245069e2783dfb0d51369` |
| `route.cjs` → `route.json` | `c19b1adcdff680d54a91697f04aa59d138e916f9ebd4940f06aa54807b7c2bc7` |
| `display.broadcast.json` | `99548b829e1a6ece2278e12260bff845b81fec02392fe790dff207d963db57d7` |

## C1 pipeline setter library

**2026-12-12, OLED55C14LB, 03.53.45 reference firmware.** One pinned
read-only SFTP session opened only `/usr/lib/libums_pipeline.so.1`,
which resolved to `/usr/lib/libums_pipeline.so.1.0.0`. The 316,820-byte
ARM32 file matched the requested SONAME and the transfer digest. Metadata
remained stable. The file, subsystem and connection closed normally in
1.77 seconds. No app, playback or input command was sent.

Private directory `build/phase-2/c1-hdmi4-pipeline-setter-20261212-001/evidence/`.
The SHA-256 of `libums_pipeline.so.1` is
`c6caece1286cb61d06e7472e0f70e07f2787d31cc689aa4667dd4512d28da44f`.
The SHA-256 of `inventory.json` is
`68b4badb9f1446a411190a4381fc4bd8f6691b77e7574ba61e614d4d7b9cde8f`.
[Offline pipeline setter result](../research/c1-hdmi-interface-map.md#does-the-managed-pipeline-forward-setsink-to-the-hdmi-video-child)

## C1 media client and pipeline manager

**2026-12-12, OLED55C14LB, 03.53.45 reference firmware.** One pinned
read-only SFTP session opened two files under `/usr/lib`. Both links
resolved to the corresponding `.so.1.0.0` files. Metadata remained stable
and both handles, the subsystem and the connection closed normally in
2.86 seconds. No app, playback or input command was sent.

| Library | Bytes | SHA-256 |
|---|---:|---|
| `libums_pipeline_mgr.so.1` | 198,040 | `afb6530e2b08fa39bdd5e4b626a39c2161f19fb5b0aac645a28996f378a5c779` |
| `libumedia_api.so.1` | 140,688 | `92701164e78e03466bb92ce61985776840d54db823bcadef31e17b370e8ba346` |

Both local ARM32 files matched their recorded digests and requested
SONAMEs. Private receipt
`build/phase-2/c1-hdmi4-media-libraries-20261212-001/evidence/inventory.json`,
SHA-256 `8eeef88a428cb7ad16166a35cf1000438907e1b0aee19598ad56fa6e8ab2d7bd`.
[Offline client and manager checks](../research/c1-hdmi-interface-map.md#can-the-c1-media-client-prime-the-hdmi-4-parent)

## HDMI receiver capacity

**2026-12-12, C1 OLED55C14LB, 03.53.45 reference firmware.** The owner
reported the TV awake with no active HDMI content. One pinned read-only
connection identified a single registered TVRM client for
`/usr/sbin/extinput-integration`. Four `getPhysicalResourceNum` queries
returned the same inventory for HDMI 4 and HDMI 1.

| Input queried | HDMI inputs (`HDMI_INPUT`) | Video receivers (`VHDMIRX`) |
|---|---:|---:|
| HDMI 4 | 4 | 2 |
| HDMI 1 | 4 | 2 |

These are shared capacity counts. Free units, concurrent grants and picture
delivery remain unknown. No source was opened and no input was switched.
The connection closed normally. Private receipt
`build/phase-2/c1-hdmi-capacity-20261212-001/summary.json`, SHA-256
`89c78d2f2a633f25b2e8f256a49b0f3282abca47dae6ef84ad25b8347360dd22`.
[Query and offline replay](../research/c1-hdmi-interface-map.md#replay-with-measured-hdmi-capacity)

## Current scaler holder status

**PS5 visible on HDMI 4, 2026-11-29.** The owner confirmed the PS5 picture
after the ready cue, about 30 seconds into the watch. One read-only connection
collected a baseline and 30 further pairs of output status and pipeline
inventory at two-second intervals. From about 22 seconds to the end, 20
consecutive pairs showed connected `MAIN` with source `HDMI`, source index 0 and app
`com.webos.app.hdmi4`. In each inventory exactly one HDMI 4 AV connector
held `MAIN_SCALER[0]` (capture-local ID 17). Its audio sibling held
`MAIN_SOUND[0]` (16), and the HDMI 4 TV pipeline (18) held `HDMI_INPUT[3]`
and `VHDMIRX[0]`. `SUB0` stayed disconnected. The owner's confirmation
fell inside this 38-second sequence. The connection closed after 62 reads.
No input switch occurred. This verifies the held scaler during visible PS5
playback. Startup request order and simultaneous HDMI playback remain unknown.
Private receipt `build/phase-2/c1-ps5-visible-scaler-20261129-001/summary.json`,
SHA-256 `2856139386aeaa15596119803b86dc7048f355bc09ae7c0f34dc5e6d291aede6`.

Earlier read-only checks on the same date explain why visual confirmation
mattered. Each row describes a separate connection. All closed without an
input switch. An app identity from one row cannot identify another run's
anonymous requester.

| Earlier observation | Private receipt and SHA-256 |
|---|---|
| Initial connection closed before the first query. No device state was observed. | `build/phase-2/c1-current-scaler-inventory-20261129-001/summary.json` · `95ab383ff116a871a965f4ef37f00caa63bce9740ee96ab411aa16477927b399` |
| One inventory between two output reads found two HDMI 4 connectors among seven rows. The reader looked for plural `resources` and discarded the singular `resource` lists. The raw reply was unavailable. | `build/phase-2/c1-current-scaler-inventory-20261129-002/summary.json` · `436af04ca2e5c56bc63afed9d073a553024a2c41151509aa900a085bfc66d7a6` |
| The corrected reader retained all nine lists. HDMI 4 held `VHDMIRX[0]` and its two connectors were empty. Another app held `MAIN_SCALER[0]` with a matching VDEC output context. Its literal app ID and URI were absent from this receipt. | `build/phase-2/c1-current-scaler-inventory-20261129-003/summary.json` · `d7aa468d0f0d9b653d22dd55fd7145f430b9171ad3ff0b24ca8b1ee98b424fd7` |
| The literal HDMI 4 app ID appeared on the TV row and both connectors. All seven rows lacked a scaler or VDEC grant. Both output reads showed disconnected sinks, leaving no matched pipeline for a URI or state lookup. | `build/phase-2/c1-vdec-source-20261129-001/summary.json` · `35a1a488c45563e8d7b4b4c15fd776cc3d9d177ab64673c9fa3f7ffde567d0f8` |
| At 6.13 seconds the watch matched `VDEC[0]`, the output app and the main scaler holder to `com.webos.app.screensaver`. Its declared input was HTTPS. HDMI 4 retained its receiver. Six reads, no state lookup. | `build/phase-2/c1-main-vdec-watch-20261129-001/summary.json` · `be9df55b93e3a67e1fd806be174ba396e1d675d273274a110563321f256a0def` |

## Stock HDMI 4 switch and first scaler request

2026-11-29 (Athens), OLED55C14LB, firmware 03.53.45. The owner confirmed
selecting HDMI 4 after the ready cue. The 39-second read-only collector
processed 6,970 log lines (1,355,237 bytes). It reported no overflow,
partial line or stop error. The log handle, SFTP and SSH all closed.

| Log lines | Same-capture finding |
|---|---|
| 817 → 850 → 851 | The proxy registration retained a 15-byte UID and a child ID. That child requested `MAIN_SCALER` and got a successful response before the port-4 switch. Its UID matched none of the three switch pipeline values. |
| 3000, 3002, 3007 | All three switch rows named port 4. None qualified as a backend switch, and the collector retained no matching HDMI output descriptor. |
| 3252 → 3294 | A different connection requested `MAIN_SCALER` after the switch and got a successful response. Its proxy registration was absent from the receipt. |

HDMI 4's video child's first scaler request remains **unknown**. The capture
contained no server request for `SUB_SCALER`. Private receipt
`build/phase-2/c1-stock-hdmi4-20261128T221607.165Z/inventory.json`,
SHA-256 `5d1c0169474bb47bea2ea0c6c6f4f6b7f387547520ce6236a77c0fbdbf623719`.

## Built-in tuner model identification

2026-11-23 (Athens). One pinned read-only connection queried only the model
and firmware through `getSystemInfo` and closed. The TV returned public model
`OLED55C14LB` and firmware `03.53.45`. No tuning or playback calls were made.
Private receipt `build/phase-2/c1-tuner-placement-20261123-001/tuner-model-summary.json`,
SHA-256 `081233a4eb1469296b959cee3d24acfa51327056c4c30e5df61054a24dbd9a83`.

A separate pinned read queried three model flags through `getConfigs` and
closed. `supportDualTuner`, `supportTripleTuner` and `supportNewDualTuner`
all returned `false`. No playback or configuration changes were requested.
Private receipt `build/phase-2/c1-tuner-placement-20261123-001/tuner-flags-summary.json`,
SHA-256 `f6ed06b978753107878c0fb3577b0a74106da0d88a53addb13cd67cbb9df78e6`.
[Two-channel analysis](../research/c1-hdmi-interface-map.md#two-built-in-dvb-channels)

## Built-in DVB resource inventory

2026-11-23 (Athens), OLED55C14LB on 03.53.45. A pinned read-only connection
found one registered DVB resource provider belonging to the legacy broadcast
backend and queried four physical resource kinds for the DTV input. Kinds
`0`, `1`, `2` and `3` returned `1`, `0`, `0` and `1` respectively. In the
saved allocator the tuner selector reads kinds `0–2`. No tune, open, or
simulator request was issued on the TV. The connection closed. A first
provider lookup also closed and issued no resource queries.

A separate bounded SFTP read retained the ARM `libpbnjson_cpp.so.2` required
by the decoder calculator. The handle, subsystem and pinned connection
closed. [Host replay](../research/c1-hdmi-interface-map.md#replay-with-c1-tuner-counts)

| Private receipt | SHA-256 |
|---|---|
| `c1-tuner-placement-20261123-001/tuner-resource-counts-002.json` | `001175125f57d75c16a68794792b175be0b279251d7222862e61b61f003ba6e5` |
| `c1-tuner-simulation-host/json-runtime-private/inventory.json` | `5aa1016dd18af64c9d60aadeea2abedc19a6d415dddfaa17fea1c902d9c4097a` |

## HDMI 4 and live tuner playback

2026-11-23 (Athens), C1 03.53.45, browser probe 0.1.5. The owner authorized
one install and one 40-second trial. Both sources were muted. The owner saw
HDMI 4 moving, pressed OK to start the already-tuned broadcast channel, then
saw the channel while HDMI 4 stopped showing. HDMI 4 came back when the
tuner preview closed. The owner confirmed normal picture, sound and remote
control afterward. **Simultaneous playback failed for this browser path.**

The redacted browser log recorded HDMI 4 `playing` 99 ms after arming and
the tuner `playing` 74 ms after the second OK. Tuner unload came about 5.02
seconds after the tuner callback and about 2.01 seconds before HDMI 4 unload.
The scheduled app close was acknowledged and the process was absent at
40.301 seconds. The trial and trace-read connections closed. Callbacks timed
the sequence. The owner observation established the visible handoff.

Private receipts under `build/phase-2/c1-tuner-placement-20261123-001/`:

| Receipt | SHA-256 |
|---|---|
| `tuner-install.json` | `ada41b4d7056db8b5d8b45464d04e1fa47c28ac8ddfdc4ff62b61708db04ad76` |
| `tuner-trial.json` | `66db725193226066b207604525bbfdaa3d29747d23c866615a53f535d643bd34` |
| `tuner-trace.json` | `357ccb710ab73cf00b74c124c57238033739259484662f4f72f8c97e26e22333` |

## Live tuner and secondary output read-only checks

2026-11-23 (Athens), C1 03.53.45. Six permission queries checked the native
and browser probe identities. The native identity had group coverage for
videooutput register, unregister, connect and disconnect. The explicit UTP
broadcast `setSink` rule covered neither probe identity. In a separate
connection, after the owner confirmed a normal live channel was showing, one
videooutput status query found a stock tuner-owned `VDEC` context on `MAIN`
and `SUB0` disconnected. Both connections closed. These checks issued no
playback or output-routing requests. [Interpretation](../research/c1-hdmi-interface-map.md#tuner-secondary-allocation)

A later bounded read searched display, TV-service and broadcast registration
filenames in the available service directories for the exact `tv.display`
service name. The selected files yielded no registration. The owning process
remains unknown. The connection closed without invoking the service.

Private receipts under `build/phase-2/c1-tuner-placement-20261123-001/`

| Receipt | SHA-256 |
|---|---|
| `secondary-permission-summary.json` | `a3881ff0055bfe324a815e515b0b11b898344f8804f9a51886e9bf6695829563` |
| `builtin-tuner-videooutput-summary.json` | `fae3c5505287b2fac31843dfda27c2b8edfa6f9192b300311cca76056e1e2203` |
| `display-registration-summary.json` | `d6ee2fc6c01acf524713783388b587a860ed3bdce30e016659fcb883efe2a67c` |

## Display provider hub lookup

The [December provider check](#display-providers-on-the-c1) completed this lookup.

2026-11-29 (Athens), C1 OLED55C14LB, 03.53.45. One authorized read-only
connection attempt closed during setup before the Luna client list ran.
The receipt records zero device queries. Live `tv.display` registration
and its provider remain unknown. Private receipt
`build/phase-2/c1-display-provider-20261129-001/summary.json`,
SHA-256 `95a5611fbde0cc4fd55de55ca130e0b514537f922bbd233de2cef3420e1fda57`.

## HDMI 4 secondary selector read-only check

2026-11-23 (Athens), C1 03.53.45. One pinned connection completed five bus
permission queries and closed. Neither the native nor the browser probe had
group coverage for direct `com.webos.media` calls to `registerPipeline`,
`setSink` or `setOwnerPipeline`, or for the UTP external-input sink
selector. The saved map gave the native probe zero coverage for UTP
external-input open and switch. The check issued no playback or routing calls.
Private receipt `build/phase-2/c1-tuner-placement-20261123-001/hdmi-secondary-permission-summary.json`,
SHA-256 `dcebe10efbb135de6e89be9bdc2a212e72d3ab378c7b9d8a0f33883fcd71aedf`.
[HDMI 4 code findings](../research/c1-hdmi-interface-map.md#hdmi-4-secondary-allocation)

## HDMI 4 and live tuner preparation

2026-11-23 (Athens), C1 03.53.45. The owner confirmed a live channel from the
built-in tuner and reported that Quick Settings on HDMI 4 had no stock
Multi View or PIP option.

One pinned read-only SFTP connection retrieved the DVB broadcast backend
(10,710,536 bytes) and closed the file, subsystem and connection. A separate
pinned read-only connection completed three bus permission queries and
closed. The app's group coverage included UTP tuner open, volatile tune, stop
and close. Both queried broadcast services showed zero coverage for the
sink selector. The preparation connections made no playback requests. [DVB trace](../research/c1-hdmi-interface-map.md#built-in-tuner-preview)

Private receipts under `build/phase-2/c1-tuner-placement-20261123-001/`:

| Receipt | SHA-256 |
|---|---|
| `private/inventory.json` | `95e9eb03b7a48a3a69d46404cc1c3eafc2d550c6f0c24df590fb36e31e7bfa1f` |
| `tuner-permission-summary.json` | `bd856bc786ea761d182c002365037c79aa28852a1dbb48304c059621256cd470` |

## HDMI 4 and silent clip 0.1.13 lifecycle

2026-11-23 (Athens), C1 firmware 03.53.45. The previous native probe was absent.
The owner authorized one install and idle lifecycle launch. The installer
verified the staged IPK hash and installed version, removed its staging
files, and closed its connection.

The C1 accepted one idle launch. Both report aliases matched and recorded
completed setup and local cleanup, worker readiness and reaping, and exit
intent 0. Both independent witness records observed app termination.
Collection began 27.181 seconds after dispatch. Both SSH connections closed
and the app was absent afterward. The owner saw an immediate return to Home
and confirmed normal picture, sound and remote control. The OS exit status
and hardware release remain unknown. This action opened neither playback path.

Private receipts under `build/phase-2/`:

| Receipt | SHA-256 |
|---|---|
| `hdmi-clip-install-20261123-002.json` | `6fe47147db0d10a85551703dd245530ec5f68de789ec4d3029f6fcb4880d7400` |
| `clip-c1-lifecycle-20261123-001/capture.json` | `e59ba39092075d8bb784325187832beb4f5f5336717c8eaf8fea97e6ebe4ec28` |
| `clip-c1-lifecycle-20261123-001/owner-restoration.json` | `06897a0c21044aa05e40768b95dd007e2367e42a94d5d13250c4a19a2ae78b0e` |

### HDMI 4 and silent clip playback preflight

The owner separately authorized one mixed playback trial. The runner read the
installed files and current bus coverage. Two queries returned zero coverage
for each of the four app-specific UTP methods and the grant group was absent
from the replies. The connection closed after 2.897 seconds with zero launch
submissions. Mixed playback and actual admission remain unknown.

The runner initially labeled the permission queries as launch cues. It now
emits the timer cue only at SAM launch submission. Offline replay covers the
missing-admission case and confirms that it emits zero cues.

Private receipt `build/phase-2/clip-c1-playback-20261123-001/capture.json`,
SHA-256 `80ac2ce6c69513ecba4b6c045227f7c3f87acad3ca6fed40537f8977d83be4c4`.

## Stock HDMI 1 receiver grant window

2026-11-22 (Athens), C1 firmware 03.53.45. The owner reported YouTube was open beforehand and confirmed a normal picture on HDMI 1 after the monitor-ready cue.

The 46-second passive capture completed. The monitor and AWK filter both exited 0 and the SSH transport closed. The redacted receipt reports `unknown / no_media_completion` with zero events. The window yielded no reportable media receiver grant. The receiver index, its physical jack association and release time remain unknown.

Private receipt: `build/phase-2/c1-stock-hdmi1-grant-20261121T230928.806Z/inventory.json`, SHA-256 `c44d5f6ce4ef259a8b18961b01f96272fda3ce9d811557bec4c3e3c6d6b82d9f`. The slot name uses UTC. [Capture procedure](../research/c1-receiver-decoder.md#bounded-stock-hdmi-1-monitor)

## HDMI 1 reconnect under observation

2026-11-21, C1 03.53.45. The owner unplugged the laptop while Jellyfin was on screen. The passive monitor reported ready before reconnect. Jellyfin stayed on screen after reconnect. The owner then selected HDMI 1 with the remote, saw the laptop picture moving and returned to normal Jellyfin playback with the cable connected.

The 100-second monitor retained 86 filtered envelopes. UTP accepted a port-1 switch at lines 1 → 36. The HDMI backend accepted its port-1 switch at 3 → 33. Between that call and reply, TVRM accepted a resource request for the same backend pipeline at 17 → 19. The decoder reported `observed / no_receiver_in_reply`. **Corrected 2026-12-12.** That version checked for internal kind 19. The [C1 serializer uses type 15](../research/c1-hdmi-interface-map.md#two-hdmi-receivers-in-the-c1-allocator). The collector saved the verdict without `resources.data[]` (`monitor.cjs:96–97,138–140`). Whether that reply included a receiver is unknown. The capture contained no selected open, close or TVRM release call. Session creation, receiver index and release time remain unknown.

The stream and SSH connection closed normally with no cap, malformed envelope or partial line. Private receipt `build/phase-2/c1-hdmi1-receiver-20261121-002/monitor-result.json`, SHA-256 `aa8924c7ac7942ccf59a397d46ff1e22621c68d8c92bd51e56643da140d7750e`. The adjacent collector records the UTP, backend and TVRM filters. The receipt retains redacted switch exchanges and the decoder verdict.

## HDMI 1 receiver capture from Jellyfin

2026-11-21, C1 03.53.45. The owner connected the laptop to HDMI 1 while Jellyfin was on screen. After the passive monitor reported ready, the owner selected HDMI 1, saw the laptop picture moving and returned to Jellyfin. A preceding HDMI 4 listener ended with zero retained envelopes before this run.

The HDMI 1 listener retained 42 filtered envelopes. The decoder matched a successful backend port-1 switch (call at line 1). The capture contained no selected backend open or close call and no TVRM allocation or release call. The decoder returned `unknown / no_tvrm_exchange`. The stream and SSH connection closed normally with no reported cap, malformed row or partial line. Recording began after cable reconnect. An earlier allocation, hardware release and receiver index remain unknown.

Private receipt: `build/phase-2/c1-hdmi1-receiver-20261121-001/monitor-result.json`, SHA-256 `98c555c4c1fbdb27e207c68e137429644f6531cdc4e6c62b3073295fee33d22b`. Only counts and the redacted decoder result were saved. The adjacent `monitor.cjs` records the filter.

## HDMI 1 selected with the LG remote

2026-11-21, C1 03.53.45. The standalone read-only Luna monitor reported ready before the reconnect and input-selection cues. The owner selected HDMI 1 with the remote and saw the laptop. The monitor captured one HDMI open at each service layer and one port-1 selection at each layer. The exact package that issued the logical open remains unknown. The projector's exact `com.webos.app.hdmi` check did not match, and it retained no raw app name.

| Observed exchange (call → reply) | What the saved aliases establish |
|---|---|
| UTP open 49 → 55, HDMI backend open 51 → 53 | Both returned success. Both omitted `options.mediaId` and `options.mediaFrontend`. Each caller used its own returned ID to select port 1 at 57 → 250 and 59 → 247 respectively. |
| AV registration 106 → 108, ownership 111 → 114, scaler 134 → 140 | The same caller supplied its registered child ID and proposed the backend ID from 53 as owner. The service echoed that child and returned `false`. The same child then acquired `MAIN_SCALER`. |
| Video output 146 → 154 | The accepted HDMI connection used the same backend ID as its context, with source index 3 on `MAIN`. The other AV child (206 → 208) received its own rejection at 210 → 214. |

No preceding registration reply in this stream returned the proposed owner ID. The receiver registered separately at 63 → 65 and requested `HDMI_INPUT` and `VHDMIRX` at 73. The stream ended and the SSH connection closed with 300 matching envelopes, zero correlation conflicts, no malformed rows and no reported truncation. The monitor made no input, ownership or sink calls.

Private receipt: `build/phase-2/c1-stock-hdmi1-monitor-20261121-001/monitor-result.json`, SHA-256 `383f6dde54ac59d14ee8a664b768f0c98650f6649610a5bbe8efd39567935c39`. The adjacent `monitor.cjs` is the collector used for this observation.

## Browser HDMI 1 connector ownership

2026-11-18. On C1 firmware 03.53.45 the owner confirmed the laptop picture
was playing in the 0.1.3 HDMI 1-only trace. The app armed once after Ready.
Both the browser and backend open identified the pair app. Each returned a
distinct pipeline ID that its caller then used in a successful port 1 switch.
The backend ID also matched the pair app's video-output registration and
accepted HDMI connection on `MAIN`.

Two `avconnector` registrations identified the app. One of those registered
callers used its returned child ID to request `MAIN_SCALER`, with an accepted
reply before the video-output connection. For each child, the same registered
caller sent its child ID and the HDMI backend ID as the proposed owner.
Both correlated `setOwnerPipeline` replies returned false for that child.
This distinguishes the video connector within this session. The trace does
not establish why the media server rejected the associations or a usable
single-connector route for `setSink`.

The monitor observed the complete bounded stream without recorded truncation
or correlation conflicts. The separate file-log snapshot had zero rows in
its host-clock window. The backup close was acknowledged and webOS confirmed
app absence 40.217 seconds after arm dispatch. The owner confirmed normal
picture, sound and remote operation. No sink change or HDMI 4 start occurred.

App IPK SHA-256 `2f2c5d633514af096ec9e51daddd4e4897885d923e6f35769f4bc5821a1e78ac`.
Private redacted bus evidence in `build/phase-2/c1-hdmi1-app-owner-20261118-001/monitor-result.json`,
SHA-256 `b457165d98afc16a6821147e2edb18ba9600e75aaea6abe836f0063debfc0efa`.
App receipt in `build/phase-2/browser-hdmi-pair-trial-20261118-004.json`,
SHA-256 `bf8abb19f8a880c1be130ef4e59d0dd5d367acca2eb69d1b387795adec2804b3`.

The initial read and an owner-requested retry for the candidate C1
resource-manager library both timed out before SSH readiness. The retry
closed after 3.06 seconds with zero SFTP sessions, file opens or bytes.
Local receipts are `private/inventory.json` in the
`build/phase-2/c1-resource-owner-provider-20261118-001` and
`build/phase-2/c1-resource-owner-provider-20261118-002` directories.

After the owner confirmed the TV was awake, the paired endpoint returned an
SSH greeting. A single pinned SFTP read then copied the 247,192-byte
resource-manager library. The file handle and connection closed. HDMI 1
was disconnected and no app ran for this check. Capture and offline result
are in `build/phase-2/c1-resource-owner-provider-20261118-003/private/`.
[C1 ownership rule](../research/c1-hdmi-interface-map.md#which-resource-id-did-hdmi-1-propose-as-its-owner)

## Browser HDMI pair — 40-second retry

2026-11-18. The owner approved one 0.1.2 default-routing trial with the
existing source on HDMI 4 and the laptop on HDMI 1. Both sources were
confirmed live before returning to Glasshouse Home. The app gave the owner
until 29 seconds after arm to press Start HDMI 1, with a 39-second browser
deadline and a 40-second TV-scheduled app-manager close.

The owner saw HDMI 4 picture and sound. HDMI 4 stopped when HDMI 1 played,
then resumed when HDMI 1 closed. Both windows went idle before the app exited.
The owner confirmed normal viewing and remote operation after exit. This
default-routing attempt did not produce concurrent pictures.

The saved trace records the HDMI 1 press 13.598 seconds after `armed`, HDMI 1
`playing` 67 ms after the press, and `unloaded-1` 5.005 seconds later.
`unloaded-4` followed 2.010 seconds after `unloaded-1`. The page kept the HDMI 4
source attached during the HDMI 1 observation. The trace leaves first-scaler
assignment and physical receiver release **unknown**. WebOS acknowledged close
and confirmed app absence 40.263 seconds after arm dispatch.

IPK SHA-256 `180cdb0913587e24c3ae1f84d15704965f78c662422b5fd8001b9e2c4aef95bd`.
Trial receipt `build/phase-2/browser-hdmi-pair-trial-20261118-003.json`,
SHA-256 `6208ffc80268ddc8d56057c9a03295acd1e440b6db3dd070991864b520b519c8`.
Recovered trace `build/phase-2/browser-hdmi-pair-saved-log-20261118-007.json`,
SHA-256 `cc299de99dbcd61c47673c495365630aa93b22e4e1b261e358ac20b9cafaec47`.

## Browser HDMI pair — Ready and playback retry

2026-11-18. The authorized retry upgraded the pair app to 0.1.1, verified the
installed files and opened the empty Ready screen. The owner reported the Ready
confirmation after pressing OK. A fresh app-manager relaunch armed HDMI 4 and
the TV scheduled close at 17 seconds. WebOS acknowledged both requests and
confirmed app absence 17.217 seconds after arm dispatch. SSH closed normally.
The journal query returned zero browser trace events. The page stores a bounded
on-screen log, whose saved contents were not collected during the trial.

The owner saw moving HDMI 4 before pressing Start HDMI 1. They reported that
HDMI 4 then stopped, the app appeared to crash, and normal viewing returned.
The host verified app absence after the scheduled close. The on-screen log
later showed that the app stopped HDMI 4 through its own deadline path before
any HDMI 1 startup. The earlier interpretation of a default-routing continuity
failure is superseded. Paired motion and first-scaler assignment remain
**untested**.

The separately requested read of the saved trace checked one write-ahead log
and five compacted tables in the shared WebAppMgr storage. It found no matching
probe trace in the inspected data and exported no unrelated storage values.
An owner-approved idle reopen then displayed the probe without arming a
source. WebOS confirmed it was closed 17.208 seconds after launch dispatch.
The owner recalled seeing `owner-ready` on the idle screen. A follow-up read
matched the exact app key under an app-named WebAppMgr origin and recovered
nine fixed events from the shared store. The earlier lookup had filtered out
that origin. Relative to the page opening, `armed` was at 40.449 s,
`playing-4` at 40.553 s, `owner-start-1` and `start-window-expired-1` at
54.810 s, and `unloaded-4` at 54.814 s. The code requires over 10 seconds of
budget for HDMI 1 startup and observation. At the press, at most 1.639 seconds
remained. The trace contains no HDMI 1 load or play event.

IPK SHA-256 `fba05b439e0a82f1316dddc1b243f6da3fd3bfe812ca0621afbceae0cb06ddb6`.
Local trial receipt `build/phase-2/browser-hdmi-pair-trial-20261118-002.json`,
SHA-256 `d756c34bb9559495f06a93ef799fdc5a18688a50c0c74f422219a5001badb559`.
Saved-log lookup receipt `build/phase-2/browser-hdmi-pair-saved-log-20261118-004.json`,
SHA-256 `ef77f4ea82daac5c2a29428ff4f635fedab68f2481eae03a3dfc962f8f6286ac`.
Idle reopen receipt `build/phase-2/browser-hdmi-pair-log-screen-20261118-001.json`,
SHA-256 `eafe8ff304b6130bcb6e6b7c5f7ac9e74c4a47ab3a5c7dde60817b5678e6c2ea`.
Recovered trace `build/phase-2/browser-hdmi-pair-saved-log-20261118-006.json`,
SHA-256 `9bca8a987825dcf85318d1269d5cb256e15e5308876d86efdf5e2a7840226edf`.

## Browser HDMI 4 and HDMI 1 — exploratory attempt

2026-11-18. The owner confirmed both live, distinguishable sources, with the
laptop on HDMI 1, and approved one default-routing trial with a TV-scheduled
close instead of the native hard alarm. Pinned SSH installed and verified the
separate `io.github.tpapaz.multiview.hdmipair` 0.1.0 package. The runner verified
four installed web files, sent one launch and got an acknowledgment. WebOS
acknowledged the scheduled close and showed the app absent 17.234 seconds
after dispatch. Temporary staging and both SSH sessions closed.

The owner pressed Start HDMI 4, saw no picture and returned to Home. The app
allowed the initial Start within three seconds of page initialization. The
receipt does not establish whether the press missed that window or media
startup failed. HDMI 1 start, video continuity and first-scaler choice remain
**unknown**. The package remains installed and closed.

IPK SHA-256 `773165e52cebdd3df71c89e7d54cb776825779a21defe41e17be74ca6696d9ac`.
Local receipts under `build/phase-2/` are
`browser-hdmi-pair-install-20261118-001.json` (SHA-256 `b1cb2e7214f1d097e6cf0360c31539d6ed6a6d7a06e7dba7fcf49c62f7488ace`)
and `browser-hdmi-pair-trial-20261118-001.json` (SHA-256 `b7493240ac1581821ff4d7c55f35de701501cf4b7ef669f331a7736d4a68b962`).

## C1 compositor and Multi View controller — read-only lookup

2026-11-18. One pinned, read-only SSH/SFTP session copied the core compositor
and its extension, 662,608 bytes total. Both file handles, SFTP and SSH closed.
The G4-style `com.webos.service.multiviewcontroller` descriptor was absent at the
checked path, so no controller executable was read. No app or port changed.
The first local preparation stopped before network access because the sandbox
could not set the capture ACL. The owner-context run used a fresh capture slot.

Local receipt `build/phase-2/c1-compositor-controller-20261118-002/inventory.json`,
SHA-256 `28e4a426407d539cdf2d4f8458492b6ebc0a5defaf80f032c957c96d6015e270`.
[Compositor findings](../research/c1-hdmi-interface-map.md#can-the-compositor-or-multi-view-assign-sub0-before-playback)

## Browser HDMI 4 — moving picture and sound

2026-11-18. **Verified on C1 firmware 03.53.45.** The owner confirmed an active
HDMI 4 source, returned to Glasshouse Home, and started the preview in the
standalone 0.1.0 web app. The owner saw moving HDMI 4 in the app window, heard
sound and reported a normal return. Exact playback duration was unmeasured.

Pinned SSH verified the four installed web files against the packaged source.
The owner authorized one TV-side app-manager close scheduled at 15 seconds
in place of the native hard exit alarm, with a separate 22-second owner timer
and remote restoration. The application manager acknowledged one launch and
one close. The running-app list confirmed absence 15.301 seconds after launch
dispatch. SSH closed normally. Hardware release, behavior under a hang and
HDMI 1 + HDMI 2 coexistence remain **unknown**.

Local receipt `build/phase-2/browser-hdmi-picture-20261118-001.json`, SHA256
`56d92a9be03678d247d6d43ba96cf638666d321ef70e65c87b77acfcfc83c9ee`.
[Current disposition](current-plan.md#browser-hdmi-4-preview)

## Browser HDMI preview — idle lifecycle

2026-11-18. **Verified on C1 firmware 03.53.45.** With owner authorization,
the pinned SSH session verified the staged IPK and installed
`io.github.tpapaz.multiview.hdmipreview` 0.1.0. The application manager listed it
after one idle launch, acknowledged the app-specific close, then omitted it
from the running-app list 3.656 seconds after the launch request. The runner
issued no HDMI request, removed its temporary IPK and closed SSH normally.
The probe remains installed and closed.

The owner saw the idle preview screen and reported a return to Glasshouse Home
with normal remote operation. HDMI admission, moving video, sound and media
teardown remain **unknown** for this web app.

Local receipt `build/phase-2/browser-hdmi-idle-20261118-001.json`, SHA256
`83c55011ea3606e683fb814cc25d2aab70481bc63b60b4973a62a1e6a726ed23`.
IPK SHA256 `35aea7c0770a7fdf1c5a718c14a73a8c04a142f5cddce36348e69d8e9c4a679a`.

## Stock HDMI 2 switch — read-only log capture

2026-11-18. The owner selected HDMI 2 from Home Assistant during bounded
read-only captures. The file-based captures surfaced receiver and scaler
requests. An event cap and later log rotation prevented a complete join.

The combined Luna stream matched stock port 2 to its backend video-output
context on `MAIN`. The only accepted connector ownership reply belonged to
a different pipeline with its own output context. An earlier `MAIN_SCALER`
request carried a resource connection ID that could not be joined to HDMI 2.
The first scaler request for stock HDMI 2 remains **unknown**.

The read-only sessions closed. The app stayed closed and no trial ran.
[Capture requirements](archive/c1-dual-hdmi-design.md#hdmi-2-first-scaler-request)

## C1 AV proxy wrapper — read-only capture

2026-11-18. A single-file SFTP read completed and the connection closed.
The owner was notified when TV access ended. The file and receipt stayed
local for offline review.
[Legacy finding](../research/c1-hdmi-interface-map.md#can-hdmi-2-select-sub0-during-setup)

## C1 browser engine — read-only capture

2026-11-18. A single-file SFTP read completed and the connection closed.
The owner was notified when TV access ended. The file and receipt stayed
local for offline review.
[Browser finding](../research/c1-hdmi-interface-map.md#does-browser-load-start-hdmi-scaler-preparation)

## Phase 0

Passive inventory and a clean app lifecycle were verified. [Detailed result](archive/lg-c1-phase-0.md).

## Phase 1

Main/sub local clips advanced together with tested geometry. Audio, extended
geometry, sustained repeatability and full recovery remain partial. This proves
local presentation, not physical input concurrency. [Detailed result](archive/lg-c1-phase-1.md).

## First-picture development summary

| Version/stage | Observed result |
|---|---|
| 0.1.4 | Launch flash; no native report or acquisition proof. |
| 0.1.5 / 0.1.6 | Inert controls isolated TV clock authority; both strict guards accepted in 0.1.6. |
| 0.1.7 | Installed/admission bindings passed; picture attempt failed during setup before acquisition. |
| 0.1.8 / 0.1.9 | Named registration failed after SDL in 0.1.8; registration-first passed in 0.1.9, with focus lease cancellation and quit incomplete. Neither old collision nor crash was proven. |
| 0.1.10 | SDL_Init20.027 s; trace ended at quit entry. Context was not pumped. |
| 0.1.11 | Pumping the app context reduced Init to68 ms; Quit13 ms and local cleanup returned. Scheduled collection was missed; separately approved late read did not prove timed termination. |
| 0.1.12 host starts | Two invocations stopped before SAM; first missing APPDATA, second underlying error unknown. Normal PowerShell subsequently succeeded. |

[Full dated outcomes and original hashes](archive/c1-first-picture-campaign-2026-11-15.md).
[Mechanism/provenance](../research/archive/c1-first-picture-development-2026-11-15.md).
Standalone superseded diagnostics were retired; their old next steps are not a
queue. No historical result authorizes another TV action.

## 0.1.12 lifecycle trial — cleanup and independent termination observed

2026-11-15: owner explicitly authorized one normal PowerShell lifecycle attempt,
installed checks and scheduled collection, remote/timer still ready, acquisition
closed. Baseline remained Glasshouse Home, HDMI preview closed. Installed
ELF/appinfo, generated versioned registration and utility bindings passed; app
and four lifecycle aliases absent. One SAM attempt acknowledged accepted, no
UTP acquisition or permission-map query. Submission cue delivered promptly while
the foreground controller stayed attached through collection. Actual owner timer
start was not separately confirmed.

Matching valid app aliases: **358 bytes**, setup/window-ID returned success in
**635 ms**, local cleanup success in **170 ms**; final issue age **1,245 ms**,
setupReady/localCleanup true, ownerRetained false, exit intent0. Only witness,
setup and cleanup stages; no pending stage or physical acquisition.
Matching valid **204-byte** launch-bound witness aliases independently observed
parent termination via death notification/reparenting/proc absence. App absent
at scheduled collection. This establishes termination, not numeric exit status,
signal/alarm cause or hardware release, which remain unknown.

Connections closed in **4.053 s** and **3.270 s**. Collection connection opened
dispatch+**27.012 s**, within unchanged two <=30-second caps. Post-run ELF/appinfo
still matched. Log size_cap; no further read. Host exited0. Owner explicitly
confirmed normal picture, sound and remote, **no recovery action needed**; separate
owner receipt bound to exact capture. All strict native/host/report bounds stayed
unchanged. No input switch, mode/policy change, restart, power, rebuild or package.
This grant is consumed; no further device action was made or authorized.

Capture/stages/private authority/raw aliases/owner receipt:
build/reports/lifecycle-0.1.12-20261115-003/.
Capture SHA-256 ecf2196c8cdbf0730f3b120810f8ae6ff9e6725d0919eb943f14c1353e51c805.
Trace SHA-256 001238d808c3d156d1a3277f0b23b274f49e6e24f498b5de0bea82e004ee5ab3.
Witness SHA-256 1d3e4d45831a9f833453c8ae150012f9271268ac1c27c47a0c2dc06b6ca5e419.
Frozen as-used inputs, exact offline lifecycle evidence replay and public result:
build/phase-2/lifecycle-trial-0.1.12-20261115-003/.
Replay passed installed/build/package/launch/metadata/raw alias/stage/bounds/owner
bindings, 271 preservation pins, 43 source pins and 21 original IPKs. Existing
native/ABI/sanitizer/archive acceptance reused unchanged. Lifecycle evidence
accepted; **physical acquisition stays closed without fresh separate owner scope**
and the existing same-boot check. No more setup package is needed for this result.


## 0.1.12 physical HDMI-4 — moving picture and sound

2026-11-15, LG OLED C1 / firmware 03.53.45: owner authorized one bounded physical
HDMI-4 trial, installed/admission checks and scheduled collection, no retries.
Owner reported moving video on HDMI 4, Glasshouse preview closed, remote/timer
ready. Normal PowerShell foreground runner passed same-artifact lifecycle evidence,
fresh same-boot authority, installed/generated/utility/app-absence/four-fresh-slot
checks and two exact read-only permission maps. One SAM attempt acknowledged.
Submission cue delivered promptly; actual owner timer start not separately confirmed.

**First physical picture verified:** owner reported HDMI-4 picture and audible
sound, then explicitly confirmed **continuously moving video in the centered box**.
After collection, owner confirmed normal picture/sound/remote, **no recovery needed**.
This is one short single-port result, not dual HDMI, long-term stability, independent
audio routing or hardware-release proof.

Both app aliases identical/valid **588 bytes**; witness aliases identical/valid
**204 bytes**, exact physical action/gate/launch binding. Timings: setup416 ms,
open23 ms, select242 ms, observation8,003 ms, stop12 ms, close215 ms, local cleanup
172 ms. Status candidate_interval_completed; open/select/stop/close/localCleanup
true, ownerRetained false, exit intent0, final issue age9,453 ms. Independent
termination observed; app absent at collection. Numeric exit status, signal/alarm
cause and hardware release remain unknown. acquisitionUncertain remains true by
design after any dispatched open; acknowledgments do not clear backend uncertainty.

Submission/collection connections closed in **4.568/3.370 s**; collection connection
opened dispatch+**27.003 s**. Post-run ELF/appinfo matched. Log size_cap; no extra
retrieval. All native/host/report bounds unchanged; no second attempt, policy/mode
change, restart, power, build or package. Grant consumed; no further TV action.

Original capture/stages/private launch authority/map replies/raw alias pairs and
separate capture-bound owner observations:
build/reports/picture-0.1.12-20261115-001/.
Capture SHA-256 88713048c9bb137c2cb147eda546ee11455b8a1087f5bffa9026e25f2c2965b2.
Trace SHA-256 9c9d000e2d7683699317665215552c5b2e44614b1bbe8a72c7f9ba48e14a4809.
Witness SHA-256 8249d08bacc6ab7d1ea6151523ef2a75b80ed2d779125705f87444913bc085e9.
Frozen as-used inputs and saved-evidence validation:
build/phase-2/picture-trial-0.1.12-20261115-001/.
Exact raw trace/witness/launch/lifecycle/boot/package/stage/closure checks passed;
43 candidate source pins and the 0.1.12 package remained exact. Existing native/
ABI/sanitizer/archive acceptance reused unchanged.

Preservation exception: all 21 original IPKs matched immediately before the run.
Post-run local audit found 11 older hdmiwindow IPKs absent from dist, with 274
other unique preservation pins matching and no changed contents. The owner then
confirmed intentionally removing those packages. The agent issued no deletion/move. Current
0.1.12 IPK and all current/lifecycle evidence remain present and matched. No files
were recreated or package rebuilt. This exception does not invalidate the observed
picture; exact historical package reinstall/replay is unavailable for those versions.
The owner does not need them for current work; leave them absent, retaining hashes.

## Passive HDMI collection

15–17 November 2026. The read-only campaign collected HDMI element, resource-client, allocator, video-output and media-service evidence. Configuration reported two video receiver resources and listed `MAIN` and `SUB0`. Independent per-port allocation and concurrent motion remained unknown. The final ResourceManager mapping lookup timed out before authentication. The archive preserves the individual outcomes, bounds and original hashes. [Collection records](archive/c1-hdmi-collection-2026-11-15-to-17.md)
