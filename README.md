# Inverted Pendulum Control Stabilization

Hardware and control-design project for stabilizing an inverted pendulum with an Arduino-based feedback controller.

This repository combines:
- MATLAB control-design scripts for modeling and compensator design
- Arduino firmware for real-time pendulum stabilization
- encoder and motor test sketches for hardware bring-up
- saved control plots for closed-loop analysis

## Overview

The project uses an angle sensor and a motor-driven actuation loop to stabilize an inverted pendulum near the upright equilibrium.

High-level workflow:
1. Model the pendulum dynamics in MATLAB.
2. Design a controller using transfer-function / loop-shaping methods.
3. Convert the controller to a discrete-time implementation.
4. Run the controller on Arduino at a fixed sample time.
5. Use the encoder and motor helper sketches to calibrate hardware and verify wiring.

## Repository Structure

```text
InvertedPend/
  InvertedPend.ino            # Main embedded stabilization controller

EncoderCalibration/
  EncoderCalibration.ino      # Find the vertical encoder offset

EncoderTest/
  EncoderTest.ino             # Basic encoder verification sketch

MotorTest/
  MotorTest.ino               # Forward/reverse motor test

controller_loop_derivation.m  # State-space / loop-shaping design workflow
PID_invertedpend.m            # PID-based transfer function experiment
No_cart.m                     # Simplified no-cart pendulum model and compensator design
controller_siso_tool.m        # MATLAB Control System Designer helper
no_cart_siso.m                # SISO tuning script variant

bode_clsoedloop.png
rootlocus_closedloop.png
step_closedloop.png
ControlSystemDesignerSession.mat
```

## Main Embedded Controller

The real-time controller lives in `InvertedPend/InvertedPend.ino`.

Key implementation details:
- angle sensing via the AS5600 magnetic encoder
- upright reference defined by `VERTICAL_OFFSET`
- controller implemented as a discrete difference equation using stored error and control histories
- sample time of 10 ms
- motor drive output converted to PWM and direction commands
- safety stop when pendulum angle exceeds about 0.35 rad (about 20 degrees)

The controller coefficients currently embedded in firmware are:
- numerator: `b = {59.9289, 17.8472, -59.1687, -17.0870}`
- denominator: `a = {1.0, 0.3814, -0.8554, -0.5260}`

## Hardware Notes

The Arduino code indicates the following hardware stack:
- Arduino-compatible board
- AS5600 magnetic encoder over I2C
- DC motor with driver
- pendulum mechanism with upright-angle calibration

Motor pins in the main sketch:
- `ENA_PIN = 9`
- `IN1_PIN = 4`
- `IN2_PIN = 5`

## Calibration and Bring-Up

### 1. Calibrate the vertical encoder offset

Upload:

```bash
EncoderCalibration/EncoderCalibration.ino
```

Then:
- hold the pendulum upright
- read the raw encoder value from the serial monitor
- copy that value into `VERTICAL_OFFSET` in `InvertedPend.ino`

### 2. Verify the motor driver

Upload:

```bash
MotorTest/MotorTest.ino
```

This runs the motor forward and reverse with a fixed PWM for quick wiring validation.

### 3. Verify encoder readings

Upload:

```bash
EncoderTest/EncoderTest.ino
```

Use this to confirm the encoder is connected and reporting consistent angle values.

### 4. Run the stabilization controller

Upload:

```bash
InvertedPend/InvertedPend.ino
```

On boot, the sketch initializes the encoder, zeros the motor command, and starts the 10 ms control loop.

## MATLAB / Control Design Scripts

The repository includes multiple controller-design paths.

### `controller_loop_derivation.m`

This script:
- defines a state-space model for the inverted pendulum on a cart
- converts the plant to transfer-function form
- evaluates open-loop margins
- designs a lead compensator
- optionally adds integrator action
- searches over gain values
- plots margins, sensitivity, poles/zeros, and closed-loop response

### `PID_invertedpend.m`

This script explores a PID controller on a transfer-function model using:
- `Kp = 80`
- `Ki = 1`
- `Kd = 8`

### `No_cart.m`

This script uses a simplified no-cart pendulum model and demonstrates:
- unstable pole calculation
- crossover selection
- lead compensation
- integral action
- sensitivity / complementary sensitivity analysis
- alternate `zpk` experimentation

## Generated Plots

The repository already includes saved control-analysis figures:
- `step_closedloop.png`
- `rootlocus_closedloop.png`
- `bode_clsoedloop.png`

These appear to document the closed-loop behavior and frequency-domain tuning results.

## Software Requirements

### Embedded side
- Arduino IDE or PlatformIO
- AS5600 Arduino library
- standard Arduino `Wire` support

### Modeling side
- MATLAB
- Control System Toolbox
- Control System Designer / SISO tooling for the `.m` workflows

## Use Cases

This project is useful for:
- embedded control demonstrations
- inverted pendulum stabilization experiments
- controller discretization practice
- loop-shaping and classical control coursework
- hardware/software integration for real-time feedback control

## Practical Notes

- Start with the calibration sketch before running the main controller.
- Keep the pendulum near upright when enabling control.
- The firmware includes a hard safety cutoff for large-angle deviations.
- Motor direction may need to be flipped using `REVERSE_MOTOR` depending on hardware assembly.
