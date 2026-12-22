# Model assumptions and open decisions

## Working scope

Commercial aircraft are mobile nodes. Ground gateways are stationary nodes providing access to terrestrial infrastructure. The initial abstraction considers directed optical terminals and candidate links based on distance, with separate configurable air-to-air and air-to-ground ranges.

Distance eligibility and active-link selection are separate operations. Aircraft degree limits apply to the active topology. The representation of bidirectional links and terminal use must be specified before implementation.

## Decisions to confirm

| Topic | Decision needed |
| --- | --- |
| Mobility | Flight dataset, deterministic waypoints, or synthetic trajectories |
| Coordinates | Common Cartesian system, units, conversion, and treatment of Earth geometry |
| Node activity | Entry, exit, missing records, altitude filtering, and end of a trajectory |
| Links | Ranges, aircraft terminal limit, gateway constraints, link capacity and delay |
| Topology | Algorithm, update interval, tie-breaking, and behavior during disconnection |
| Routing | Protocol and response to link activation and removal |
| Traffic | UDP flows, file-transfer experiments, or both as separate scenarios |
| Measurements | Metric definitions, denominators, measurement windows, and failed transfers |

Values from literature are candidate experiment settings until explicitly adopted and cited.

## Limits of a distance-based optical abstraction

A distance threshold alone does not explicitly represent terminal acquisition, pointing delay, atmospheric attenuation, or airframe blockage. State which effects each experiment includes.

Periodic topology updates can miss contacts shorter than the update interval. Assess this with a controlled contact scenario.

Graph reachability, installed routes, and successful packet delivery are distinct measurements. A geographically eligible link may remain inactive because of terminal constraints.
