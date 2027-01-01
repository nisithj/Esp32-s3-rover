# ESP32-S3 Obstacle-Avoiding Rover

A two-wheel-drive rover that drives forward, detects obstacles with an ultrasonic sensor, and steers around them on its own. Built with an ESP32-S3 and programmed in C++ (Arduino framework) using PlatformIO.

This is my first robotics build, made while following a Physical AI & Robotics bootcamp.

## Features

- Autonomous obstacle detection and avoidance
- Motor direction control through an L298N H-bridge
- Motor speed control with PWM
- Battery powered, with a rocker switch

## How it works

The rover repeatedly measures the distance ahead.

- **30 cm or more:** it drives forward in short steps, checking again after each one.
- **Less than 30 cm:** it stops, reverses, turns right, and carries on.

Short stops between movements let the motors settle before changing direction.

## Hardware

- ESP32-S3 DevKitC-1 (N16R8)
- L298N motor driver
- HC-SR04 ultrasonic sensor
- 2WD chassis with two TT gear motors and a caster wheel
- 2 × 18650 cells in series with a holder
- Rocker switch
- 3 × 1 kΩ resistors, breadboard and jumper wires

## Wiring

| ESP32-S3 pin | Connects to                     | Purpose               |
| ------------ | ------------------------------- | --------------------- |
| GPIO4, GPIO5 | L298N IN1, IN2                  | Left motor direction  |
| GPIO6, GPIO7 | L298N IN3, IN4                  | Right motor direction |
| GPIO15       | L298N ENA                       | Left motor speed      |
| GPIO16       | L298N ENB                       | Right motor speed     |
| GPIO8        | HC-SR04 Trig                    | Starts a measurement  |
| GPIO9        | HC-SR04 Echo, through a divider | Returns the pulse     |
| 5Vin         | L298N +5V                       | Power                 |
| GND          | L298N GND                       | Common ground         |

Remove the ENA and ENB jumper caps on the L298N to control speed from the ESP32.

### Echo voltage divider

The HC-SR04 Echo pin outputs 5 V, but ESP32-S3 pins are rated for 3.3 V. Three 1 kΩ resistors bring it down to about 3.3 V:

```
Echo ── 1 kΩ ──┬── GPIO9
               │
             1 kΩ
               │
             1 kΩ
               │
              GND
```

## Getting started

1. Install [VS Code](https://code.visualstudio.com/) and the PlatformIO extension.
2. Clone the repository:
   ```bash
   git clone https://github.com/nisithj/Esp32-s3-rover.git
   ```
3. Open the folder in VS Code.
4. Switch off the battery and disconnect the L298N +5V wire from 5Vin.
5. Connect the board over USB and click **Upload** in PlatformIO.
6. Unplug USB, reconnect the 5V wire, place the rover on the floor and switch on. It starts after 3 seconds.

## Project structure

```
src/main.cpp      Rover logic
platformio.ini    Board and build settings
```

## Roadmap

- [x] Motor control and basic movements
- [x] Ultrasonic obstacle avoidance
- [x] PWM speed control
- [ ] IR wheel speed sensors to match wheel speeds and drive straight
- [ ] Live video from an ESP32-CAM
- [ ] Person detection with an AI model on a laptop
- [ ] Person following over Wi-Fi, with the ultrasonic sensor as a safety stop
