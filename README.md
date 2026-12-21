# webOS MultiView

> **Experimental prototype for research and controlled testing only.**
> [Device safety and disclaimer](#device-safety-and-disclaimer)

webOS MultiView is an experimental homebrew project for LG TVs. The goal is
a standalone foreground app where you choose two or more of the TV's inputs
and watch them advance independently in a split-screen, grid or inset layout.
Research starts with physical HDMI and the built-in tuner.

## What works today

On the **LG OLED55C14LB running firmware 03.53.45**, our app can show a
physical HDMI picture. Native probe 0.1.12 displayed the PS5 on HDMI 4
with sound and restored normal viewing on exit. Browser pair probe 0.1.2
could show HDMI 4 and laptop HDMI 1 in turn. **Two independently live
HDMI pictures in the app remain unproven.**
[Native control](docs/device-tests/c1-journal.md#0112-physical-hdmi-4--moving-picture-and-sound) · [In-app pair trial](docs/device-tests/c1-journal.md#browser-hdmi-pair--40-second-retry)

## Which sources play together?

| Pair tested on this C1 | Observed outcome |
|---|---|
| HDMI 4 + HDMI 1 | HDMI 4 froze when HDMI 1 played and resumed when HDMI 1 closed. [Pair trial](docs/device-tests/c1-journal.md#browser-hdmi-pair--40-second-retry) |
| HDMI 4 + built-in tuner | The live channel replaced HDMI 4. HDMI 4 resumed when the tuner closed. [Tuner trial](docs/device-tests/c1-journal.md#hdmi-4-and-live-tuner-playback) |
| Two local clips | [Native playback](docs/device-tests/archive/lg-c1-phase-1.md#current-conclusion-and-handoff) showed both clocks advancing for 8.056 s in the final smoke test. The [browser MP4 test](docs/device-tests/archive/lg-c1-phase-1.md#browser-html5-comparison) recorded no overlap. |

Other combinations, including IPTV, have separate evidence and readiness
records. [Source combinations](docs/research/c1-hdmi-evidence-ledger.md#source-combinations)

## Where Phase 2 stands

**The physical target is a moving HDMI 1 picture on SUB0 with MAIN free.**
The [local clip control](docs/device-tests/archive/lg-c1-phase-1.md#mainsub-010-b-only-control--tv-tested-2026-11-11)
already showed motion on SUB0 alone. HDMI uses a different player.
The native HDMI 4 + local clip prototype stopped before playback at its
permission check. No active trial is ready.

Start with [Status](STATUS.md#one-next-step) for the single offline check
and [the roadmap](ROADMAP.md#phase-2-route-to-two-pictures) for the route
from one physical inset to independently live **HDMI 1 + HDMI 2**.

## Concept layouts

These mockups illustrate planned layouts. The source combinations shown are
still unverified on the TV.

| Four-source grid | Three-source split | Picture-in-picture |
| --- | --- | --- |
| ![Concept grid with HDMI 1, a stream, HDMI 2 and live TV](docs/images/concepts/four-source-grid.jpg) | ![Concept split with HDMI 1 on the left and a stream above HDMI 2 on the right](docs/images/concepts/three-source-split.jpg) | ![Concept with a stream in a corner over HDMI 1](docs/images/concepts/picture-in-picture.png) |

## Run the host checks

Run these commands from the repository root in PowerShell. The quick start
was verified with Node.js 24 and npm 11. The monitor tests use Git for Windows
Bash and AWK.

```powershell
npm ci
npm test
npm run lint
```

The tests run offline after dependency installation. Native builds use the
webOS SDK and retained device libraries. Tested IPKs live under local
`dist/`. [Build and package details](docs/build.md)

## Follow or contribute to the research

- Find the active source, tests and artifact rules in the [documentation index](docs/README.md).
- See what was tried, what worked and why each investigation stopped in the [research history](docs/research/c1-hdmi-evidence-ledger.md#research-history).
- Review the [contributor rules](AGENTS.md) and [device safety](docs/safety.md) before a TV experiment.

## Device safety and disclaimer

**Use the [host checks](#run-the-host-checks) if you just want to try the project.**
Root-assisted experiments can interrupt normal viewing or leave a TV unusable.
Keep experimental builds off any TV you rely on. Before a device trial, confirm
the exact model and firmware, get the owner's explicit permission, and make sure
you have a way to restore normal operation. Stop if the TV behaves unexpectedly.
Follow the [device safety rules](docs/safety.md) and [current test procedure](docs/device-tests/current-plan.md).

webOS MultiView is an independent homebrew project unaffiliated with LG
Electronics. webOS is a trademark of LG Electronics. See the
[publication rules](docs/safety.md#public-repository) for research material
and third-party files. The software is provided as is, without express or implied
warranties. Use it at your own risk. To the extent permitted by applicable law,
the maintainers disclaim liability for device damage, data loss, or other
losses arising from use of the project.
