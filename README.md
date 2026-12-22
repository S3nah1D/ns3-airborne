# ns3-airborne

Simulation of commercial airborne networks, dynamic optical-link topology, and connectivity to ground gateways.

Developed for Simulacija procesa u telekomunikacijskim mrežama (SPTM), Faculty of Electrical Engineering, University of Sarajevo.

## Status

Repository preparation and model design. The target simulator version is **ns-3.42**. Build compatibility and simulation results are pending verification on Ubuntu.

## Planned scope

- Aircraft mobility and stationary ground gateways.
- Candidate links determined from positions and configured air-to-air and air-to-ground ranges.
- Selection and periodic updating of active links with a configurable aircraft degree limit.
- Traffic generation, reception, and measurement of connectivity and delivery performance.

Algorithm selection, traffic configuration, datasets, and parameter values remain project decisions. See [model assumptions](docs/model-assumptions.md).

## Repository guide

| Location | Purpose |
| --- | --- |
| [Project plan](docs/project-plan.md) | Milestones and completion criteria |
| [Architecture](docs/architecture.md) | Planned components and module layout |
| [Model assumptions](docs/model-assumptions.md) | Scope, limitations, and open decisions |
| [Testing](docs/testing.md) | Planned verification scenarios |
| [Contributing](CONTRIBUTING.md) | Team workflow and review guidance |
| [Data](data/README.md) | Dataset provenance and reproducibility |

Implementation will use the repository root as the module root under `contrib/airborne`. The planned source directories are `model/`, `helper/`, `examples/`, and `test/`.

## Local checkout

From the root of an existing ns-3.42 source tree:

```bash
git clone https://github.com/S3nah1D/ns3-airborne.git contrib/airborne
```

Build and run instructions will be added alongside the first verified module example.

## Reproducibility

Record the ns-3 version, module commit, input dataset, parameters, random seed and run number when applicable, and exact command for each reported experiment. Keep generated outputs in a dedicated `results/` directory.

## License

A project license has not yet been selected.
