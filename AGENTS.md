# Courier

A small actor-model library in C. Build system is `nob` (see `README.md`).

## Cursor Cloud specific instructions

- Requires the `third_party/nob.h` git submodule. The startup update script runs `git submodule update --init --recursive`; if the submodule is missing, run that before building.
- Build: `cc -o nob nob.c && ./nob`. Run tests: `./nob test` (builds and runs the 5 test binaries; all pass). This matches CI (`.github/workflows/nob.yml`).
- Runtime uses POSIX message queues, so builds link `-lrt -lpthread` (already handled by `nob.c`). Queues appear under `/dev/mqueue`.
- Hello-world / demo: `./build/example_thermostat` wires Sensor -> Supervisor -> Heater actors over message queues and prints readings/heater state. It sends 20 ticks at 1s intervals, so it runs for ~20s before exiting.
