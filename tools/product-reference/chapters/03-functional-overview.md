## **3 Functional Overview**

### **3.1 Functional Block Diagram**

```text
IR emitter → slot → phototransistor → Q1 / R7 → SIGNAL → J2 SIG
                                                   └→ link → PA2 (IC1)
I2C host ↔ J1 / J3 / J4 ↔ IC1
```

| Block | Reference | Function |
|---|---|---|
| Optical path | IC2, R1 | Produces a receiver change when an object blocks the beam |
| Signal conditioning | Q1, R6, R7, R8 | Produces the voltage on `SIGNAL` |
| Direct output | J2 | Exposes `SIGNAL`, `GND` and `VSYS` |
| Controller | IC1, PA2 link | Routes the conditioned level to the controller for firmware processing |
| I2C bus | J1, J3, J4, R2, R3 | Exposes the same bus at three connectors, with 10 kΩ pull-ups to `VSYS` |

### **3.2 Operating Modes**

| Mode | Module Connection | Host Operation |
|---|---|---|
| Direct GPIO | J2 `SIGNAL`, `GND` and `VSYS` | Read a voltage-compatible GPIO input |
| I2C | J1, J3 or J4 `GND`, `VSYS`, `SDA` and `SCL` | Read beam state, ADC samples and count through compatible DDP firmware |

### **3.3 Beam State and Measurement**

| Optical Condition | Expected J2 Level From the Schematic | Expected DDP State With Correct Polarity |
|---|---|---|
| Clear slot | LOW through R7 | `readBlocked()` returns a state of false |
| Opaque flag blocks the beam | HIGH as Q1 sources current | `readBlocked()` returns a state of true |

For each call, check the return value before using the state passed by reference.
The library decodes `readRaw()` as a 12-bit ADC sample from the controller. Use
it to compare clear and blocked levels during bring-up.

### **3.4 I2C Communication Model and DDP Identity**

| Item | Value |
|---|---|
| Factory 7-bit address | `0x32` |
| DDP Device ID | `0x0112` |
| Firmware / protocol | 1.1 / DDP 1.0 |
| Capabilities | `0x0000019B` |
| Controller bus pins | PB6 (SCL), PA10 (SDA) |
| Bus speed | Up to 400 kHz |
| Typical query delay | Approximately 2 ms before reading |

An address stored in Flash takes precedence over the factory address. To read
a value, write the selector, send STOP, wait approximately 2 ms, and read the
specified byte count in a separate transaction. The module may stretch SCL.
Use the protocol notes in Section 8 for address assignment and common commands.

### **3.5 DDP Functions**

| Selector | Library Method | Response |
|---|---|---|
| `0x80` (`0x40` alias) | `readBlocked()` | One byte. Bit 0 reports a blocked slot. |
| `0x81` (`0x60` alias) | `readRaw()` | 12-bit ADC sample in a two-byte little-endian value. |
| `0x82` | `readStatus()`, `poll()` | Bit 0 reports blocked, bit 1 reports an edge and bit 2 reports an ADC error. Reading clears the edge flag. |
| `0x83` | `readCount()` | 16-bit little-endian count of beam interruptions. It rolls over after 65535 and clears on restart. |
| `0x84` | `resetCount()` | Resets the count. Returns `0x1C` while blocked or `0x0C` while clear. |

For command acknowledgments, mask with `0x0F` to obtain the result. The upper
nibble reports whether the slot is blocked. Read replies use the byte format
specified for each selector.

### **3.6 Indicators**

| Indicator | Circuit | Operation |
|---|---|---|
| `PWR1` | Red LED connected to `VSYS` through R5 | Indicates supply power |
| `USR_LED` | Orange LED connected to IC1 PB5 through R4 | Firmware v1.1 exposes no DDP LED control |

### **3.7 Optical Signal Integration**

Compare the direct output, PA2 path and software state under the same optical
conditions. The UE0174 schematic predicts HIGH at J2 when the beam is blocked.
R8 turns Q1 on when the phototransistor stops conducting. When the slot is clear,
the phototransistor raises the base through R6 and R7 pulls the output low.
The firmware defaults to `ITR_BLOCKED_IS_HIGH = 1`. It samples PA2 every 1 ms
and requires three consecutive samples at or beyond the applicable threshold to
accept a change. Counts of 2800 or higher qualify as blocked and counts of 1300
or lower qualify as free. Between thresholds, the accepted state is retained.

| Check | Expected Observation |
|---|---|
| Probe J2 `SIGNAL` against `GND` | A clear slot and a blocked slot produce different logic levels |
| Check continuity along the `SIGNAL` link to PA2 with power off | The conditioned signal reaches the controller when the link is closed |
| Compare J2 with ADC and DDP state | The ADC changes at each transition and `readBlocked()` agrees with the physical slot state |

If direct GPIO works but DDP reports a fixed or inverted state, check the
PA2 link, ADC values and installed firmware polarity against the observed levels.

### **3.8 Host Application Behavior**

Poll according to the shortest time an object blocks the beam. Compare that
pulse width with the host polling interval and the filtering in the installed
firmware.

| Concern | Host Behavior |
|---|---|
| Polling and filtering | The firmware summary estimates about 150 interruptions per second. Verify the shortest required interruption on the assembly. |
| Counting | Use the device counter for accumulated interruptions, or count the clear-to-blocked transition in a direct GPIO application |
| Edge events | Use one status reader if multiple host routines need the edge flag, because status reads clear it |
| Invalid reads | Discard failed commands and samples flagged with an ADC error. Preserve the last valid state separately if needed. |

If counts are missed, measure the pulse at J2 and compare it with the ADC and
device count before changing the host interval.

### **3.9 Bench Verification**

Test the direct signal first, then verify that the same physical event is
reported by the installed firmware.

| Step | Expected Result |
|---|---|
| 1. Confirm pin 1, VSYS and common ground | Connector orientation and supply agree with the schematic |
| 2. Measure J2 `SIGNAL` with the slot clear | Stable LOW per the schematic |
| 3. Insert and remove an opaque flag | `SIGNAL` goes HIGH and returns LOW |
| 4. Scan with only UE0174 connected | Record the acknowledged 7-bit address and scan rate |
| 5. Initialize the library and repeat the test | Device ID is `0x0112`. The state reports free, blocked and free. The count advances once for one interruption. |

If scanning fails, check the supply, host bus assignment and idle SDA/SCL
levels. If only the DDP state fails, compare the J2 signal and ADC readings
with the firmware polarity.

#### **3.9.1 Support Capture and Handoff**

Record the board revision, firmware and library versions, VSYS, host and bus
settings, connector used, scanner output, device identity and the J2, ADC and
DDP readings for both slot states.
