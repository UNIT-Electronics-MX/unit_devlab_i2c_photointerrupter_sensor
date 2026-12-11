# DevLab I2C Photointerrupter Sensor Hardware

| Field | Value |
|---|---|
| MPN | UE0174 |
| Photointerrupter (IC2) | 8ITR523S02FB0002 |
| Microcontroller (IC1) | PY32F003L24D6TR |
| Supply rail | VSYS |
| Schematic revision | 1.0 |
| Board image version | 1.1.0 |

## Board Views

![UE0174 top view](resources/unit_top_v_1_1_0_ue0174_i2c_photointerrupter_sensor_3d.png)

![UE0174 bottom view](resources/unit_btm_v_1_1_0_ue0174_i2c_photointerrupter_sensor_3d.png)

- [Top 2D view](resources/unit_top_v_1_1_0_ue0174_i2c_photointerrupter_sensor_2d.png)
- [Bottom 2D view](resources/unit_btm_v_1_1_0_ue0174_i2c_photointerrupter_sensor_2d.png)
- [Electrical schematic](./unit_sch_v_1_0_0_ue0174_i2c_photointerrupter_sensor.pdf)

## Pinout

| Pin | J1 / J3 / J4 | J2 |
|---|---|---|
| 1 | GND | SIGNAL |
| 2 | VSYS | GND |
| 3 | SDA | VSYS |
| 4 | SCL | — |

J1, J3 and J4 share the I²C bus and VSYS. J2 exposes the conditioned sensor signal and the same supply rail. Identify pin 1 from the board markings and [schematic](./unit_sch_v_1_0_0_ue0174_i2c_photointerrupter_sensor.pdf) before connecting a host.

## Functional Description

The IR emitter operates from VSYS through R1. Light reaching the phototransistor drives Q1, which sources current into `SIGNAL`. R7 pulls `SIGNAL` down when the beam is blocked. The schematic shows a link between `SIGNAL` and the controller's PA2 input. Verify the link on the actual assembly when comparing direct and I²C readings.

## References

- [English pinout](./unit_pinout_v_1_0_ue0174_i2c_photointerrupter_sensor_en.pdf)
- [Spanish pinout](./unit_pinout_v_1_0_ue0174_i2c_photointerrupter_sensor_es.pdf)
- [Product Reference source](../tools/product-reference/README.md)
- [Software usage](../software/README.md)
