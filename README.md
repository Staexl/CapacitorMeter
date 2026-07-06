# CapacitorMeter

![Arduino](https://img.shields.io/badge/Arduino-00979D?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/Arduino%20C-00599C?logo=cplusplus&logoColor=white)
![Proteus](https://img.shields.io/badge/simulated-Proteus%20%2F%20SimulIDE-lightgrey)

> An Arduino-based capacitance meter using **RC charge-time measurement**, with auto-ranging across nF → µF → mF → F and 3-decimal precision. Validated in Proteus before hardware deployment.

<!-- Replace with a photo of the build or the Proteus schematic: -->
<!-- ![build](docs/build.jpg) -->

## Features

- **RC charge-time** capacitance measurement on Arduino Uno
- **Auto-ranging**: nF → µF → mF → F
- **3-decimal precision** readout on I2C LCD
- **Open-circuit timeout** (no cap connected → clean fallback)
- Validated in **Proteus** simulation prior to real hardware

## How It Works

```mermaid
flowchart LR
    START[Start charge] --> T[Measure time to reach threshold]
    T --> CALC["C = t / (R × ln factor)"]
    CALC --> RANGE[Select unit: nF / µF / mF / F]
    RANGE --> LCD[Display on I2C LCD]
    START -.no cap.-> TO[Open-circuit timeout]
    TO --> LCD
```

## Ranging

| Range | Typical R used | Unit shown |
|---|---|---|
| Small | high R | nF |
| Mid | medium R | µF |
| Large | low R | mF |
| Very large | low R | F |

*Tune resistor values to your build.*

## Hardware

- Arduino Uno
- I2C 16×2 LCD
- Reference resistor(s) for RC timing
- Breadboard / test leads

## Notes

Simulate in Proteus/SimulIDE first to confirm timing and ranging logic before wiring hardware. If powering the LCD from a 12V barrel jack, allow extra power-on delay before `lcd.init()` for a stable display.

## License

MIT
