# DevLab I2C Photointerrupter Sensor Examples

## Available Examples

| Example | Wiring | Serial output |
|---|---|---|
| [beam_state](gpio/cpp_examples/beam_state/beam_state.ino) | J2 pin 1 to a GPIO input, pin 2 to common ground, pin 3 to VSYS | Raw HIGH/LOW and expected beam state on transitions |
| [i2c_scanner](i2c/cpp_examples/i2c_scanner/i2c_scanner.ino) | J1, J3 or J4 in pin order GND, VSYS, SDA, SCL | Acknowledged 7-bit addresses |

## Running the Examples

Open Serial Monitor at 115200 baud. In `beam_state`, set `SIGNAL_PIN` to the GPIO wired to J2. Test with the slot clear and with an opaque flag in the slot. The schematic predicts LOW with the slot clear and HIGH with the beam blocked. Confirm both states on your assembly.

The scanner uses `Wire` and the host's default SDA and SCL pins. Run it with only the UE0174 attached to isolate its response. Firmware is required for the controller to acknowledge.
