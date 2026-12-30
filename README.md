# BLITZ F435 two-wheel rover

Custom Betaflight 4.5.1 firmware for IFLIGHT_BLITZ_F435. V5 is the current build.

## Controls

- ELI/PITCH controls speed and direction. Center stops drive.
- ALI/ROLL steers. With ELI centered, ALI pivots the wheels in opposite directions.
- THR is unused by the drive mixer.
- Center ELI and ALI before arming. Pivot command is capped at 35% of the normalized motor range.

## Files

- [V5 firmware](firmware/rover-blitz-f435-v5.hex)
- [Setup and flashing guide](docs/rover-setup-v5.md)
- Source is the Betaflight tree in this repository, with rover changes in `src/main/flight/mixer.c` and `src/main/fc/rc_controls.c`.
- `rover-config/` contains the board configuration used for this build.
- `rover_test.c` contains the standalone simulated mixer checks.
- `releases/` contains the earlier builds, guides and source archives for reference.

## Build

Install the Betaflight 4.5.1 toolchain on Linux and run from the repository root.

```sh
make arm_sdk_install
make -j8 CONFIG_DIR="$PWD/rover-config" CONFIG=IFLIGHT_BLITZ_F435
cc -std=gnu11 -Wall -Wextra rover_test.c -lm -o /tmp/rover_test
/tmp/rover_test
```

The board configuration is from betaflight/config commit d6644d10a62c706075aa5ae328f4e553e620e0a5. Upstream Betaflight documentation is in [README-BETAFLIGHT.md](README-BETAFLIGHT.md).

## Safety and validation

The firmware compiled and the simulated mixer checks passed. Hardware operation has not been verified. Follow the setup guide, keep wheels lifted for initial tests, and verify the stop and radio failsafe behavior. This build is for ground use.

Betaflight is GPL-3.0-or-later. See [LICENSE](LICENSE) and the source headers.
