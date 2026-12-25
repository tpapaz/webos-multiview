# Scope, privacy and device safety

[Status](../STATUS.md) · [Current procedure](device-tests/current-plan.md) · [Contributor rules](../AGENTS.md)

## Authorization and scope

Status owns the latest dated TV state. The owner's standing permission below
supersedes earlier blanket no-connection/per-file approval instructions for
read-only research. Saved scripts, roadmap gates and completed tests do not
authorize an active experiment. Picture-mode launch requires explicit owner
scope and the conditions in the current plan.

### Standing read-only permission

On2026-11-16 the owner explicitly loosened read-only permissions, explaining that
the earlier restrictions came from a generated prompt. The governing requirement
is to keep the TV operational and avoid bricking it or deleting files crucial
to its operation. This standing permission persists across chats until changed
by the owner; it is not consumed by one collection.

Proceed autonomously with relevant bounded read-only evidence gathering at the
existing configured TV endpoint using its saved SSH pin. This includes targeted
file/metadata reads, dependency collection when analysis identifies a need,
bounded directory lookup, process/mapping inspection and read-only shell/status
commands whose behavior is understood to be passive. Use existing evidence first
when it answers the question. Standing permission covers each relevant bounded
read. Follow the [TV readiness rules](device-tests/current-plan.md#tv-readiness)
to decide when live evidence is needed and when to defer.

Protect normal operation: keep work small and finite, use cancellation/time/byte
bounds and confirmed cleanup, and stop on unexpected behavior or uncertain
closure. Retain private results in fresh local slots and preserve0.1.12 and
original evidence. A name such as get/query/read is not enough to classify an
unknown service or device operation as passive; establish its behavior first.
Do not treat opening a receiver, allocating/capturing hardware, changing a sink
or executing vendor initialization as read-only inspection.

This permission does not authorize TV writes/deletions, deployments, input or
permission changes, service restarts, firmware/flash work or power actions.
The owner's separate [unattended testing and Home Assistant permission](device-tests/current-plan.md#tv-readiness)
covers a wake and restoration for an eligible check. The current plan owns practical read bounds
and the single next research task, without adding another per-read approval gate.

Report permission coverage, actual admission and app execution separately.
Use the latest observed C1 disposition in [Status](../STATUS.md) for the
one-app/four-method grant. Archive entries record prior observations. Do not
repeat activation, removal, mode repair or a boot because an archived
instruction says to do so.

Acquisition is active: explicit picture mode opens a hardware session/selects
HDMI 4 and can affect existing viewing. Admission-only modes make permission
predictions without SDL/UTP target calls; even a foreground app can affect
viewing/lifecycle. Never label acquisition passive or infer unchanged viewing
merely from denied admission.

## SSH trust belongs to development transport

The saved host-key pin and endpoint binding protect the host's evidence/deployment
connection. They are not TV application credentials and do not belong in the IPK.
The runtime app uses the reviewed local interfaces; it does not need a TV SSH
host key. TOFU remains explicitly first-use trust, not independent verification;
a mismatch stops without replacing the pin or changing the TV.

## Device boundaries

No flash/device-node writes, kernel modules, firmware patches, protection bypass,
hooks/injection, critical service restarts, factory resets, arbitrary-command
endpoints or unvalidated privileged Luna APIs. No automatic input switching during
passive discovery. Root-only operations must stay isolated and reviewed.

The reviewed grant adds only four exact methods to the own app/group. No broad
all/private entitlement, borrowed identity, replacement generated role or new
backend/pause grant. Existing generated-policy context is read, not appropriated.
No new persistent system modification or permission/file deployment is authorized
by source availability or by a local plan.

## Bounds, failure and restoration

Active probes require opt-in, fixed allowlists, payload/time bounds, cancellation,
local cleanup, sanitized capture and accepted restoration access. Use only IDs
returned by the current attempt. Preserve partial/failed outcomes; never infer
ownership from an old ID or retry on uncertainty. Do not bypass expiring normal
launch with a root ELF invocation, edited lease or old unbounded payload.

Stop/close acknowledgments, unregister, process absence and alarms do not prove
hardware release. Backend resource release is unbounded in saved evidence; no
software reset is proven. Owner timing/UI recovery and contingency live only in
the current plan. Collection never extends the owner timer or delays recovery.

No routine cold boot, live-remove retry or service restart is part of the trial.
Any emergency power recovery requires separate scope, safe physical access and
no interruption of updates/panel maintenance. If the accepted contingency is
unavailable, acquisition remains unsafe_to_test; do not improvise a reset.

## Privacy and evidence

Export fixed allowlisted outcomes/counts and known categories. Never publish or
print credentials, tokens, SSH material, serial/device/network identifiers, raw
window/pipeline/boot IDs, private launch authority or unrestricted vendor logs.
Raw stdout/stderr is not a sanitized report; schema validation does not redact it.

Machine reports remain immutable; owner observations remain separate. Preserve
private firmware, original hashes and old IPKs in ignored build/dist. Do not ship
vendor libraries or refetch saved evidence unnecessarily. Local tests/builds
and static exports do not establish physical HDMI behavior.

Phase 1 controls and their unresolved limits remain available as references.
Screensaver and Glasshouse/Home are closed/separate; neither is a dependency of
the single-picture milestone unless the owner explicitly reopens it.

## Public repository

Publish project-authored source, synthetic host fixtures and concise findings
in original wording. Include the model, firmware, observed result and evidence
limits. Use LG names to identify the tested products and public references.
This project is independent of LG Electronics.

Keep firmware images, extracted stock files, detailed disassembly or
decompilation, vendor SDK files and libraries, stock UI assets, raw device logs
and research chats in local ignored storage. Preserve original records locally.
Review pending changes and release archive contents for those items and private
device identifiers before publishing.

Link to third-party material at its source. For any material proposed for
redistribution, check the exact component's license or obtain permission, and
preserve required notices and attribution. LG's developer terms point to
separate licenses for individual SDKs and tools. The open-source portal covers
components released under their stated licenses.
[LG developer terms, section 2.7](https://forum.webostv.developer.lge.com/tos) · [LG Open Source](https://opensource.lge.com/)
