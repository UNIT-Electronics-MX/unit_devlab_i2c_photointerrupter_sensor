# DevLab I2C Photointerrupter Sensor Hardware

The **UE0174** exposes the conditioned optical signal at J2 and connects its onboard controller to the shared I2C bus at J1, J3 and J4.

## Key Technical Specifications

| Item | UE0174 |
|---|---|
| Photointerrupter (IC2) | 8ITR523S02FB0002 |
| Microcontroller (IC1) | PY32F003L24D6TR |
| I2C connectors | Four positions, 1 mm pitch |
| Direct header (J2) | 2.54 mm pitch |
| Indicators | Red `PWR1` and orange `USR_LED`. Firmware v1.1 exposes no DDP commands for `USR_LED`. |
| Factory I2C address | `0x32` (7-bit) |
| DDP Device ID | `0x0112` |
| Schematic / PCB fabrication | Rev 1.0 / V1.1 |

## Hardware Architecture

The emitter operates from `VSYS` through R1. When the beam is blocked, R8 pulls the base of Q1 low and Q1 drives `SIGNAL` high. With the slot clear, the phototransistor raises the base voltage through R6, turning Q1 off so R7 pulls `SIGNAL` low. These are the expected electrical levels from the schematic. Verify both levels on the assembly during bring-up.

| Readout | Signal path |
|---|---|
| Direct GPIO | IC2 → Q1/R7 → J2 `SIG` → host GPIO |
| I2C | IC2 → Q1/R7 → `SIGNAL` link → IC1 PA2 → shared I2C bus |

### Power and Signal Levels

The schematic calls the supply `VSYS` and the board labels it `VCC`. SDA and SCL each have a 10 kΩ pull-up to this rail. Use a common ground and verify the supply and host logic limits before connecting the module. If several modules share the bus, account for their pull-ups in parallel.

[UE0174 Rev 1.0 schematic](unit_sch_v_1_0_0_ue0174_i2c_photointerrupter_sensor.pdf)

## Pinout

| Pin | I2C (J1, J3, J4) | Direct Header (J2) |
|---|---|---|
| 1 | `GND` | `SIGNAL` (`SIG`) |
| 2 | `VSYS` (`VCC`) | `GND` |
| 3 | `SDA` | `VSYS` (`VCC`) |
| 4 | `SCL` | — |

Identify pin 1 using the board markings and the schematic. When using both interfaces, power the common rail from a single source.

[English pinout (PDF)](unit_pinout_v_1_0_ue0174_i2c_photointerrupter_sensor_en.pdf) · [Spanish pinout (PDF)](unit_pinout_v_1_0_ue0174_i2c_photointerrupter_sensor_es.pdf)

## Board Views and Topology

| Top | Bottom |
|---|---|
| ![UE0174 top view](resources/unit_top_v_1_1_0_ue0174_i2c_photointerrupter_sensor_3d.png) | ![UE0174 bottom view](resources/unit_btm_v_1_1_0_ue0174_i2c_photointerrupter_sensor_3d.png) |

## Dimensions and CAD

| Feature | Nominal Dimension |
|---|---|
| PCB outline | 27 × 10 mm |
| PCB thickness | 1.57 mm |
| H2 drill diameter | 3.10 mm |

A CAD model is pending.

## References

- [Product Reference source](https://github.com/UNIT-Electronics-MX/unit_devlab_i2c_photointerrupter_sensor/blob/main/tools/product-reference/README.md)
- [Connectors and pinouts](https://github.com/UNIT-Electronics-MX/unit_devlab_i2c_photointerrupter_sensor/blob/main/tools/product-reference/chapters/04-connectors-pinouts.md)
- [Mounting and integration clearances](https://github.com/UNIT-Electronics-MX/unit_devlab_i2c_photointerrupter_sensor/blob/main/tools/product-reference/chapters/06-mechanical.md)
- [Software setup](https://github.com/UNIT-Electronics-MX/unit_devlab_i2c_photointerrupter_sensor/blob/main/software/README.md)
