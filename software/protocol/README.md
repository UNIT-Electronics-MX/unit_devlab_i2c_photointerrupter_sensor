# UE0174 I2C Interface

This reference follows the supplied firmware summary for `unit_firmware_i2c_itr523s_py32` v1.1. The [Arduino driver v1.0.1](https://github.com/UNIT-Electronics-MX/unit_devlab_photointerrupter_library/tree/v1.0.1) uses the same factory address and provides the sensor commands.

## Bus and Identity

J1, J3 and J4 share the same bus. The controller uses PB6 for SCL and PA10 for SDA. Each bus line has a 10 kΩ pull-up to `VSYS`.

| Item | UE0174 |
|---|---|
| Factory I2C address (7-bit) | `0x32` |
| Device ID | `0x0112` |
| Firmware version | 1.1 |
| Reported hardware version | 1.0 |
| Protocol | DDP 1.0 |
| Capabilities | `0x0000019B` |
| Bus speed | Up to 400 kHz |

The capabilities are I2C configuration, digital input, analog input, sensor data, watchdog and persistent configuration. A saved address takes precedence over the factory address. Scan at 100 kHz with only the UE0174 connected if its current address is unknown, then verify the Device ID.

## Transactions

- For a read, write the selector and send STOP. Wait approximately 2 ms, then read exactly the documented number of bytes in a separate transaction. The controller may stretch SCL while it prepares the response.
- For a command with a one-byte acknowledgment, mask the response with `0x0F` to get the result. The upper nibble is `0x1` while the slot is blocked and `0x0` while it is clear. This packing applies to acknowledgments. Decode sensor data using the payload table below.
- For a deferred write, read the initial acknowledgment, write the data in a separate transaction within 250 ms, then read the final acknowledgment. Do not interleave another command while the controller is waiting for the data.
- Multibyte integers in the UE0174 replies are little-endian.

## Common Commands

| Selector | Command | Reply |
|---|---|---|
| `0x00` | GET_DEVICE_ID | 2 bytes. `[0x12, 0x01]`. |
| `0x01` | GET_FIRMWARE_VERSION | 2 bytes. `[1, 1]`. |
| `0x02` | GET_HARDWARE_VERSION | 2 bytes. `[1, 0]`. |
| `0x03` | GET_CAPABILITIES | 4 bytes. `[0x9B, 0x01, 0x00, 0x00]`. |
| `0x04` | GET_PROTOCOL | 2 bytes. `[1, 0]`. |
| `0x20` | GET_I2C_ADDR | 1 byte containing the current address. |
| `0x21` | SET_I2C_ADDR | Deferred write. Initial result `0x0D`. Final result `0x0D` for acceptance or `0x0B` for rejection. |
| `0x22` | SAVE_CONFIG | 1 byte, result `0x00`. Address updates already persist automatically. |
| `0x23` | RESET_FACTORY | 1 byte, result `0x0E`. Clears the saved address. The factory address takes effect on restart. |
| `0x24` | GET_I2C_STATUS | 1 byte. `0` for the factory address, `1` for an address loaded from Flash. |
| `0xF0` | RESET | 1 byte, result `0x0F`. The firmware restarts after approximately 5 ms. |
| `0xF1` | WATCHDOG_RESET | 1 byte, result `0x0A`, followed by a watchdog reset. |
| `0xF3` | DISABLE_NRST | 1 byte, result `0x00` after masking. Firmware provides an acknowledgment with no hardware change. |
| `0xF4` | CHECK_NRST | 1 byte. The masked result is `0x01` for GPIO or `0x02` for active reset. |

The valid address range is `0x08`–`0x77`. Read the final acknowledgment for an accepted address change at the old address. The module restarts when the host reads that acknowledgment. Wait about 100 ms, then reconnect at the new address and verify the Device ID.

The legacy selectors `0x3D` and `0x3E` alias address assignment and factory reset. Legacy `0x3F` reports an address source as result `0x0A` for factory or `0x0F` for Flash. `0x30`/`0x31` alias the NRST commands and `0xFE`/`0xFF` alias reset and watchdog reset. `0x3A` stores one user byte in Flash as a deferred write with two `0x0C` results, and `0x3B` reads that byte.

## Sensor Commands

On the UE0174 schematic, PA2 receives the conditioned `SIGNAL` net through the board link. The firmware samples that input and derives the digital state from the ADC value.

| Selector | Command | Reply |
|---|---|---|
| `0x80` or `0x40` | READ_STATE | 1 byte. Bit 0 is set when the slot is blocked. Other bits are zero. |
| `0x81` or `0x60` | READ_RAW | 2 bytes. The PA2 ADC value as a little-endian integer from 0 to 4095. |
| `0x82` | READ_STATUS | 1 byte. Bit 0 is BLOCKED, bit 1 is EDGE and bit 2 is ADC_ERROR. Reading clears EDGE. |
| `0x83` | READ_COUNT | 2 bytes. A little-endian count of times the slot was blocked. It rolls over after 65535 and clears on restart. |
| `0x84` | RESET_COUNT | Sets the counter to zero. The full acknowledgment is `0x1C` while blocked or `0x0C` while clear. |

The firmware samples PA2 every 1 ms. It accepts a change after three consecutive samples at or beyond the applicable threshold. The default configuration considers the slot blocked at 2800 counts or higher and free at 1300 counts or lower. Between thresholds it retains the accepted state. `ITR_BLOCKED_IS_HIGH = 1` selects the default polarity. The firmware summary estimates about 150 interruptions per second. Verify the usable rate on the assembly.

Firmware v1.1 returns result `0x0B` for unsupported commands, including user LED control (`0xA0`–`0xA4`) and ADC averaging (`0x62`/`0x63`). The supplied summary reports successful firmware builds and host tests. Hardware validation is pending.

See the [Functional Overview](../../tools/product-reference/chapters/03-functional-overview.md) for the signal path and bench procedure.
