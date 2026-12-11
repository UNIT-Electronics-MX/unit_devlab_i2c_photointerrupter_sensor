# DevLab I2C Photointerrupter Sensor

**UE0174** detects when an object interrupts the light beam in the slot of the onboard photointerrupter. Use the direct `SIGNAL` output to observe beam transitions or the shared I²C bus to check for a response from the onboard controller.

![UE0174 top view](hardware/resources/unit_top_v_1_1_0_ue0174_i2c_photointerrupter_sensor_3d.png)

| Resource | Description |
|---|---|
| [Hardware](hardware/README.md) | Schematic, connector mapping, and board views |
| [Software](software/README.md) | Direct GPIO example, I²C scanner and firmware status |
| [Product Reference source](tools/product-reference/README.md) | Electrical interfaces, operation and bench verification |
| [Hardware downloads](docs/index.html) | Generated manual, pinouts and board resources |

## Applications

- Optical endstop or reference position sensing
- Counting flags or encoder slots that pass through the sensor
- Detecting the presence of an object in the optical slot
