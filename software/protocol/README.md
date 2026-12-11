# UE0174 I²C Interface

The schematic shows the PY32F003 controller on a shared I²C bus exposed through J1, J3 and J4. SDA and SCL each have a 10 kΩ pull-up to VSYS.

| Firmware detail | Status |
|---|---|
| Factory address and device ID | Awaiting UE0174 firmware specification |
| Clock limits and response timing | Awaiting UE0174 firmware specification |
| DDP selectors and sensor payload | Awaiting UE0174 firmware specification |
| User LED commands | Awaiting UE0174 firmware specification |

Use the [scanner](../examples/i2c/cpp_examples/i2c_scanner/i2c_scanner.ino) to record acknowledged addresses. A bus acknowledgment alone cannot identify the sensor firmware. Use the [direct GPIO example](../examples/gpio/cpp_examples/beam_state/beam_state.ino) to verify beam transitions independently.
