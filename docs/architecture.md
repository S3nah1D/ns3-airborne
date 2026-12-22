# Planned architecture

The repository root will serve as the ns-3.42 contribution module root under `contrib/airborne`.

| Component | Responsibility |
| --- | --- |
| Mobility input | Provide positions and simulation timestamps using an existing ns-3 mobility model where suitable |
| Candidate-link calculation | Determine eligible aircraft and gateway pairs from the configured rules |
| Topology control | Select active links within degree constraints and update them over time |
| Network integration | Translate active links into usable network connectivity and update routing as needed |
| Traffic and measurements | Generate and receive traffic and export the agreed metrics |

Reusing existing mobility models does not require a new mobility implementation.

## Planned source layout

| Path | Contents |
| --- | --- |
| model/ | Module behavior and any project-specific applications |
| helper/ | Installation and configuration helpers when needed |
| examples/ | Executable scenarios and examples/CMakeLists.txt |
| test/ | Focused ns-3 test suites |
| CMakeLists.txt | Library sources, direct dependencies, headers, tests, and examples |

The link/channel abstraction and its interaction with routing remain to be designed. Position changes alone do not establish network links. Updating a topology graph must be connected to the data plane before packet delivery can be evaluated.

Official reference: [Adding a New Module to ns-3](https://www.nsnam.org/docs/release/3.42/manual/html/new-modules.html).
