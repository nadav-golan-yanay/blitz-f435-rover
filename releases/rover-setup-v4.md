# BLITZ F435 two-wheel drive, V4

V4 retains Betaflight's BI motor initialization and standard disarmed motor test. It uses logical motor outputs 1 and 2 with identity output ordering, as in the working dump. It has been compiled for IFLIGHT_BLITZ_F435 and tested in a simulated mixer harness. Physical operation has not been verified.

## Flash and configure

1. Disconnect ESC power and save your current configuration with `diff all`. Keep the working stock dump.
2. Flash `rover-blitz-f435-v4.hex` using Betaflight Configurator, Firmware Flasher, Load Firmware [Local].
3. Restore the working stock BI configuration if available. Do not restore the V1/V2 CUSTOM mixer or output reordering.
4. With ESC power disconnected, verify or enter the following CLI settings, then save.

```text
mixer BI
feature 3D
set motor_pwm_protocol = PWM
set motor_pwm_rate = 480
set motor_output_reordering = 0,1,2,3,4,5,6,7
set 3d_deadband_low = 1406
set 3d_deadband_high = 1514
set 3d_neutral = 1460
set 3d_limit_low = 1000
set 3d_limit_high = 2000
set runaway_takeoff_prevention = OFF
save
```

The working dump uses CRSF on UART2 and ARM on AUX1 in the 1300–2100 range. Verify these in Ports, Receiver and Modes. Keep the stock motor resources that worked with BI. The firmware intentionally requires BI, standard PWM, 3D and identity ordering for the first two motor outputs.

## Controls and testing

ELI/PITCH controls speed and direction. Center (within 50 receiver units of mid_rc) stops both motors. Moving farther from center increases speed, up to full speed at the endpoint. Positive PITCH drives forward and negative PITCH drives backward. Reverse the transmitter's ELI channel if needed. ALI/ROLL steers, with a 30-unit center deadband. Steering is scaled by drive speed, so centered ELI stops both wheels. THR is unused by the drive mixer. There is no acceleration ramp. Center ELI before reversing.

Lift and secure the wheels. Keep ARM off for the Motors tab test. Test sliders 1 and 2 individually and press Stop motors when finished. Disconnect ESC power before unplugging USB. For radio driving tests, disconnect USB, keep wheels lifted, arm with ELI centered, then move ELI slightly. Verify ARM off and radio-loss stopping before driving on the ground.

This is a ground-only build. Flight runaway detection is disabled for this use. A detected link loss while armed commands neutral and requires cycling ARM after the link recovers. The receiver must report link loss to the FC.

## Source

The source archive contains Betaflight 4.5.1 under GPL-3.0-or-later, the modifications, board config and a standalone simulated mixer test. Build on Linux with the Betaflight toolchain using `make arm_sdk_install` and `make -j8 CONFIG_DIR="$PWD/rover-config" CONFIG=IFLIGHT_BLITZ_F435` from the source root.
