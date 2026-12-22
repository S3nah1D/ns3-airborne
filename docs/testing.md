# Verification plan

Target simulator version: ns-3.42. Execution status: pending Ubuntu access.

| Scenario | Verification |
| --- | --- |
| Two fixed nodes | Candidate link eligibility follows the chosen distance boundary rule |
| Separate A2A and A2G ranges | Each node pair uses the appropriate configured range |
| Constant-velocity contact | Nodes enter and leave range at predictable times, with observed updates explained by the update interval |
| Degree constraint | Active aircraft degree never exceeds the configured terminal limit |
| Node entry and exit | Inactive nodes do not retain active links or enter metric denominators |
| Disconnected components | Reachability and largest-component metrics match a small hand-checked graph |
| Packet delivery | A connected active topology and valid routes deliver traffic |
| Link removal | Traffic and routing behavior follow the documented disconnection policy |

For each executed scenario, record the module commit, ns-3 version, inputs, parameters, command, expected result, actual result, and pass/fail outcome. For stochastic scenarios also record seed and run number.

Unit tests cover calculation and selection rules. Integration scenarios cover mobility, active links, routing, and traffic together.

Comparison with published numerical results requires matching scenario assumptions and metric definitions. Record differences when interpreting trends.
