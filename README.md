# Smart Street Light System

An Arduino-based smart street light prototype that uses an LDR for ambient light detection and a PIR sensor for motion detection. Three PWM-controlled LEDs brighten on motion at night, dim when idle, and stay off during daylight.

## Features

- Automatic day/night detection using an LDR
- Motion-triggered full brightness using a PIR sensor
- Dim mode when no motion is detected at night
- Controls 3 LEDs with PWM output
- Serial debug output for easy tuning during demo

## Hardware Used

- Arduino board (Uno/Nano compatible)
- LDR sensor
- PIR motion sensor
- 3 LEDs
- 3 current-limiting resistors
- Breadboard and jumper wires

## Hardware Photos

Reference photos for the build are included in the `Hardware Photos` folder.

## Pin Mapping

- LDR -> A0
- PIR -> D2
- LED 1 -> D9
- LED 2 -> D10
- LED 3 -> D11

## How It Works

1. The LDR checks whether the environment is dark or bright.
2. The PIR sensor detects motion.
3. If it is daylight, all LEDs stay off.
4. If it is dark and motion is detected, all LEDs switch to full brightness.
5. If it is dark and no motion is detected, LEDs stay dim to save energy.

## Tuning

You can adjust these values in the sketch:

- `LDR_DARK_THRESHOLD` to match your room lighting
- `DIM_BRIGHTNESS` for the idle night brightness
- `FULL_BRIGHTNESS` for the motion brightness
- `MOTION_HOLD_TIME` for how long the LEDs remain bright after motion stops

## Uploading to Arduino

1. Open `smart_street_light.cpp` in your editor or import the logic into an Arduino sketch.
2. Select the correct board and COM port.
3. Upload the sketch.
4. Open Serial Monitor at 9600 baud to view sensor readings.

## Notes

- The PIR sensor usually needs a short warm-up delay after power-on.
- If the LEDs behave opposite to what you expect, adjust the LDR threshold.
