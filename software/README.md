# Using the DevLab UE0174 Photointerrupter

## I2C Bring-Up

1. With power off, connect the host to J1, J3 or J4. Use the [hardware pinout](../hardware/README.md#pinout) and confirm the supply and logic levels.
2. Run the [Arduino I2C scanner](examples/i2c/cpp_examples/i2c_scanner/i2c_scanner.ino) with only the UE0174 on the bus. Record its 7-bit address.
3. Install [DevLab_PhotoInterrupter](https://github.com/UNIT-Electronics-MX/unit_devlab_photointerrupter_library) with [DevLabDDP](https://github.com/UNIT-Electronics-MX/unit_devlab_ddp_library) and [DevLab_Interface](https://github.com/UNIT-Electronics-MX/unit_devlab_interface_library).
4. Run the library's [readBlocked example](https://github.com/UNIT-Electronics-MX/unit_devlab_photointerrupter_library/tree/v1.0.1/examples/digital/readBlocked). Adjust the bus, pins and address to match your setup. Use the module's DDP Device ID `0x0112` to verify identity.
5. Open Serial Monitor at 115200 baud and verify that the example reports `FREE` with the slot clear and `BLOCKED` with an opaque flag in the slot.

Firmware v1.1 and the Arduino driver v1.0.1 both use `0x32` as the default address. If a custom address is saved in Flash, pass the scanned address to the driver constructor. See the [I2C protocol notes](protocol/README.md).

## Direct GPIO Bring-Up

Connect a voltage-compatible host GPIO input to J2 pin 1, ground to pin 2 and `VSYS` to pin 3 if using J2 to power the module. Run [beam_state](examples/gpio/cpp_examples/beam_state/beam_state.ino) and set `SIGNAL_PIN` to the actual host GPIO. The schematic predicts LOW with the slot clear and HIGH with an opaque flag blocking the beam.

## Troubleshooting

| Symptom | Check |
|---|---|
| No address responds | Check power, connector orientation, common ground, idle SDA/SCL levels and the installed firmware. |
| An address responds but DDP initialization fails | Try the scanned address and verify that the module reports Device ID `0x0112`. |
| DDP state stays fixed or reads backward | Compare J2 levels with the physical slot state. Check the PA2 link and the firmware polarity setting. |

See the [examples index](examples/README.md) for wiring and Serial Monitor settings.
