# DevLab I2C Photointerrupter Sensor

The DevLab I2C Photointerrupter Sensor (UE0174) detects when an object interrupts the infrared beam in its slot. A host can read the conditioned output at J2 or use the DevLab Device Protocol (DDP) over I2C with compatible firmware.

<div align="center">
  <img src="hardware/resources/unit_top_v_1_1_0_ue0174_i2c_photointerrupter_sensor_3d.png" width="450" alt="DevLab I2C Photointerrupter Sensor top view">
</div>

<div align="center">

### Quick Setup

[<img src="https://img.shields.io/badge/Hardware-blue?style=for-the-badge" alt="Hardware guide">](hardware/README.md)
[<img src="https://img.shields.io/badge/Product%20Reference-green?style=for-the-badge" alt="Product Reference and hardware downloads">](docs/index.html)
[<img src="https://img.shields.io/badge/Getting%20Started-purple?style=for-the-badge" alt="Getting Started">](software/README.md)

</div>

## Overview

| Feature | Description |
|---|---|
| Product | DevLab I2C Photointerrupter Sensor |
| MPN | UE0174 |
| Sensor | 8ITR523S02FB0002 slotted photointerrupter |
| Controller | PY32F003L24D6TR |
| Direct output | Conditioned `SIGNAL` at J2 |
| I2C readout | Beam state, raw ADC sample and pulse count with compatible DDP firmware |
| Factory I2C address | `0x32` (7-bit) |
| DDP Device ID | `0x0112` |
| Firmware / protocol | 1.1 / DDP 1.0 |
| Indicators | Red power LED and orange controller-driven user LED |

See the [Product Reference source](tools/product-reference/README.md) and the [Arduino setup](software/README.md) for wiring, firmware identity and examples.

## Applications

- Optical endstop or reference-position sensing.
- Counting flags or encoder slots that move through the sensor.
- Detecting the presence of an object in the slot.

## License

See the [MIT License](LICENSE) for the repository terms.
