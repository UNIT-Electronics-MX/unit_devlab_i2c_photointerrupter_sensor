# DevLab I2C Photointerrupter Sensor

The **DevLab I2C Photointerrupter Sensor** (UE0174) detects when an object interrupts the infrared beam in its slot.

<div align="center">
  <img src="hardware/resources/unit_top_v_1_1_0_ue0174_i2c_photointerrupter_sensor_3d.png" width="450px" alt="DevLab I2C Photointerrupter Sensor top view">
  <p><em>DevLab I2C Photointerrupter Sensor</em></p>
</div>

<div align="center">

### Quick Setup

[<img src="https://img.shields.io/badge/Product%20Wiki-blue?style=for-the-badge" alt="Product Wiki">](hardware/README.md)
[<img src="https://img.shields.io/badge/Datasheet-green?style=for-the-badge" alt="Datasheet">](docs/hardware/unit_product_reference_v_1_1_0_ue0174_i2c_photointerrupter_sensor.pdf)
[<img src="https://img.shields.io/badge/Buy%20Now-orange?style=for-the-badge" alt="Buy Now">](https://uelectronics.com/)
[<img src="https://img.shields.io/badge/Getting%20Started-purple?style=for-the-badge" alt="Getting Started">](software/)

</div>

## Overview

| Feature | Description |
|---|---|
| Product | DevLab I2C Photointerrupter Sensor |
| MPN | UE0174 |
| Main component | 8ITR523S02FB0002 (IC2) |
| Controller | PY32F003L24D6TR |
| Interface | I2C (J1, J3, J4) |
| Function | Slotted photointerrupter |
| Signals | J2 · `SIGNAL` |
| Factory I2C Address | `0x32` (7-bit) |
| DDP Device ID | `0x0112` |
| Indicators | Red power LED and orange controller-driven user LED |
| Documentation | Firmware 1.1 · DDP 1.0 |

A flag in the slot changes the conditioned signal at J2. Compatible DDP firmware reports beam state, raw ADC samples and pulse count over I2C.

See the [functional overview](tools/product-reference/chapters/03-functional-overview.md) and [Product Reference source](tools/product-reference/README.md).

## Applications

- Optical endstop or reference-position sensing.
- Counting flags or encoder slots.
- Detecting an object in the slot.

## 📝 License

All hardware and documentation in this project are licensed under the **MIT License**.
See the [repository license](LICENSE) for details.
