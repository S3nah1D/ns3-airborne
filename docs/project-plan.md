# Project plan

Target simulator version: ns-3.42. Initial execution environment: Ubuntu, pending access and validation.

| Milestone | Deliverables | Completion criteria |
| --- | --- | --- |
| M1 — Repository and module setup | Documentation, module CMake definitions, minimal example | Module builds and example runs on ns-3.42, with commands recorded |
| M2 — Mobility and topology | Mobility input, candidate links, active-link selection, periodic updates | Deterministic scenarios verify link changes and degree limits |
| M3 — Traffic and measurements | Traffic applications, routing integration, result export | A connected scenario delivers traffic and exported measurements agree with expected values |
| M4 — Evaluation and release | Experiment configurations, figures, report, release | Selected experiments can be reproduced from recorded inputs and commands |

## Next tasks

- Confirm the Ubuntu toolchain and exact ns-3.42 installation.
- Generate a module skeleton in contrib/airborne and register a minimal example.
- Agree on mobility data, topology algorithm, traffic model, and experiment scope.
- Turn implementation tasks into GitHub issues with owners and completion criteria.
- Add automated build verification once local build commands have been validated.

No milestone is complete merely because its documents exist.
