# Two-wheel drive firmware for BLITZ F435, v2

This is a custom Betaflight 4.5.1 build for IFLIGHT_BLITZ_F435 (AT32F435G). It is intended for two independently controlled, reversible standard-PWM ESCs and a chassis that does not balance itself. It has been compiled and checked with a simulated mixer test. It has not been tested on your FC or ESCs.

## Controls

- THR sets speed from min_check to the high endpoint.
- ELI/ELE (Betaflight PITCH) selects forward or reverse. Center within 50 receiver units stops both motors.
- ALI (Betaflight ROLL) steers. Center within 30 receiver units goes straight.
- THR low stops both motors, even with steering held. Steering is scaled by speed and does not pivot at zero throttle.
- Forward is positive PITCH and right is positive ROLL in the code. Reverse the corresponding radio channel if the physical stick moves the wrong way.
- Motor output 1 is left and output 2 is right. A positive motor command must drive each wheel forward. Verify each wheel individually with the chassis lifted.
- Signal loss or failsafe commands neutral. After a detected loss while armed, switch ARM off and back on to resume. The receiver must report loss to the FC; do not configure it to hold the last valid command.
- Arming requires low THR and centered ELI. Use an ARM switch. There is no acceleration ramp or automatic braking logic. Return THR to zero before changing direction.

## Before flashing

1. Remove power from the ESCs or disconnect their signal wires. Lift and secure the chassis before any powered test.
2. In the current Betaflight CLI, save the output of diff all and dump all to files. Record the working PWM rate, receiver settings, motor output order, and 3D values. Keep the original firmware available for recovery.
3. Confirm that the board identifier is IFLIGHT_BLITZ_F435. Flash rover-blitz-f435-v2.hex using Betaflight Configurator Firmware Flasher, Load Firmware [Local]. Keep ESC power disconnected during setup. This is a custom firmware and may not be recognized as an official release.
4. Restore the working receiver, resource and PWM settings from the backup as appropriate. Do not restore a different board's dump. Confirm the Receiver tab responds correctly and configure an ARM switch in Modes.

## Configure the two outputs

In the CLI, with ESC power still disconnected, enter these commands. The 3D values below match the supplied screenshot. Verify them against your working ESC settings before powering the motors.

```text
feature 3D
set motor_pwm_protocol = PWM
set motor_output_reordering = 2,3,0,1,4,5,6,7
set 3d_deadband_low = 1406
set 3d_deadband_high = 1514
set 3d_neutral = 1460
set 3d_limit_low = 1000
set 3d_limit_high = 2000
mixer custom
mmix reset
mmix 0 1 0 0 0
mmix 1 1 0 0 0
set runaway_takeoff_prevention = OFF
save
```

Use your previously working motor_pwm_rate and output limits if they differ. The mixer uses direct RC commands, so flight-specific runaway takeoff detection is disabled for this ground build. Do not use it to fly. Check that the configured first two motor outputs correspond to the two ESC signal wires. Keep the ARM switch off and THR low during setup.

## Motor test in v2

V2 restores Betaflight's disarmed motor-test output. Keep ARM off and secure the chassis with the wheels lifted or removed. With the ESC supply connected, use the Motors tab's safety acknowledgement and move one slider slightly above the verified 1460 µs neutral. The first logical slider drives physical M3 and the second drives M4 after the remap. Press Stop motors and confirm neutral. Disconnect ESC power before unplugging USB. Motor testing can run with USB connected.

## First powered driving test

With the wheels clear of the ground and an accessible power disconnect, connect ESC power. Verify neutral while disarmed, then arm with THR low and ELI centered. Apply a small amount of THR and move ELI in each direction. Return THR to zero before reversing. Check ALI in both directions at low speed. If steering or wheel direction is wrong, disarm and correct the radio channel direction or motor mapping before trying again. Switch the radio off while running slowly and verify both wheels stop. Restore the link and cycle ARM before resuming. Do not put the chassis on the ground until these checks pass.

## Source and build

The accompanying source archive contains Betaflight 4.5.1, the modifications, the board configuration and the standalone mixer test. Betaflight is licensed under GPL-3.0-or-later. See LICENSE and the source headers.

Build on Linux using the Betaflight 4.5.1 toolchain instructions. From the source root, install the SDK with make arm_sdk_install. The included board config is in rover-config/configs/IFLIGHT_BLITZ_F435/config.h. Then run

```sh
make -j8 CONFIG_DIR="$PWD/rover-config" CONFIG=IFLIGHT_BLITZ_F435
```

The original board configuration comes from betaflight/config commit d6644d10a62c706075aa5ae328f4e553e620e0a5. The standalone test uses simulated receiver and motor state and does not replace on-board testing.
