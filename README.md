# PID-Controlled AC Bulb Dimming

An Arduino-based experiment that uses a PID controller and temperature sensing to control the brightness of an AC bulb. The system demonstrates temperature regulation and phase-controlled AC dimming for a textile material dryer process.

![AC dimmer circuit diagram](docs/images/circuit-diagram.png)

## Project Structure

```text
SNS/
├── README.md
├── src/
│   └── PID_AC_Bulb_Dimming.ino
└── docs/
    ├── Project-report.docx
    ├── Dimming-of-bulb.pdf
    └── images/
        ├── circuit-diagram.png
        ├── report-page-1.png
        └── report-page-2.png
```

## Project Overview

The Arduino measures temperature, calculates a PID output, and uses that output to control an AC dimmer module. The included source can run in either simulated-temperature mode or with a K-type thermocouple and MAX6675 sensor.

The project materials include:

- [`src/PID_AC_Bulb_Dimming.ino`](src/PID_AC_Bulb_Dimming.ino) - Arduino control sketch
- [`docs/images/circuit-diagram.png`](docs/images/circuit-diagram.png) - component wiring diagram
- [`docs/Dimming-of-bulb.pdf`](docs/Dimming-of-bulb.pdf) - project report and sensor comparison
- [`docs/Project-report.docx`](docs/Project-report.docx) - editable project report

<p>
  <img src="docs/images/report-page-1.png" alt="Project report page 1" width="49%">
  <img src="docs/images/report-page-2.png" alt="Project report page 2" width="49%">
</p>

## Hardware

- Arduino Uno
- MAX6675 thermocouple amplifier
- K-type thermocouple
- RobotDyn AC dimmer module, rated up to 8 A
- AC bulb or other suitable resistive load
- Zero-crossing-enabled AC dimmer connection
- Appropriate AC wiring and insulation

The report also discusses the DS18B20 and PT100 temperature sensors. The provided Arduino sketch, however, is currently configured for the MAX6675 and K-type thermocouple.

## Pin Connections

| Function | Arduino pin |
| --- | --- |
| MAX6675 serial output (SO) | D4 |
| MAX6675 chip select (CS) | D5 |
| MAX6675 serial clock (SCK) | D6 |
| Dimmer zero-cross input | D2 |
| AC dimmer control output | D3 |

The dimmer module must share a common ground with the Arduino. Follow the included circuit diagram and the dimmer manufacturer's isolated wiring instructions.

## How It Works

1. The Arduino reads temperature from the MAX6675 or uses a simulated temperature value.
2. It compares the measured temperature with a setpoint of `60°C`.
3. A PID controller calculates a brightness-delay output.
4. A zero-crossing interrupt times a short trigger pulse for the dimmer.
5. Temperature and PID output values are printed to the serial monitor.

The PID gains in the sketch are:

```cpp
Kp = 2.0
Ki = 0.5
Kd = 0.1
```

The PID output is limited to `10-200`, and the simulated temperature is reported once per second.

## Running the Sketch

1. Install the Arduino IDE.
2. Install the `PID_v1` and `MAX6675` Arduino libraries.
3. Open [`src/PID_AC_Bulb_Dimming.ino`](src/PID_AC_Bulb_Dimming.ino) in the Arduino IDE.
4. Select **Arduino Uno** under the board settings.
5. Select the correct serial port.
6. Upload the sketch.
7. Open Serial Monitor at `9600` baud.

The sketch starts in simulated-temperature mode:

```cpp
bool useSimulatedTemperature = true;
```

Set this value to `false` to read the real temperature from the MAX6675:

```cpp
bool useSimulatedTemperature = false;
```

## Code Status

The sketch is organized as a standard Arduino `.ino` file. Review the library installation and pin assignments before uploading.
