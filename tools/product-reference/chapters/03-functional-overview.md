## **3 Functional Overview**

### **3.1 Functional Block Diagram**

```text
IR emitter → slot → phototransistor → Q1 / R7 → SIGNAL → J2
                                                   └→ link → PA2 (IC1)
I²C host ↔ J1 / J3 / J4 ↔ IC1
```

| Block | Reference | Function |
|---|---|---|
| Optical path | IC2, R1 | Converts beam interruption to a receiver change |
| Signal conditioning | Q1, R6, R7, R8 | Produces the direct electrical state |
| Controller | IC1 | Receives SIGNAL through the link to PA2 and connects to the bus |

### **3.2 Operating Modes**

| Mode | Module connection | Host operation |
|---|---|---|
| Direct | J2 SIGNAL, GND and VSYS | Read a voltage-compatible GPIO input |
| I²C | J1, J3 or J4 | Connect GND, VSYS, SDA and SCL and use the installed firmware protocol |

### **3.3 Beam State**

| Optical condition | Expected SIGNAL from schematic |
|---|---|
| Clear slot | HIGH as Q1 sources current |
| Opaque flag blocks the beam | LOW through R7 |

### **3.4 I2C Communication Model and DDP Identity**

The connectors share the same bus. Confirm the controller acknowledgment with a host scanner. A factory address, device ID, supported bus rate and command timing require the UE0174 firmware specification.

### **3.5 DDP Functions**

| Function | Selector or payload |
|---|---|
| Device identification | Pending firmware specification |
| Beam state | Pending firmware specification |
| User LED | Pending firmware specification |

### **3.6 Indicators**

The red PWR1 LED is connected to VSYS through R5. The orange USR_LED is driven from IC1 PB5 through R4.

### **3.7 Optical Signal Integration**

Compare direct output transitions with the controller state when a confirmed firmware reader is available.

| Check | Expected observation |
|---|---|
| Probe J2 SIGNAL against GND | Clear and blocked positions produce different levels |
| Inspect the link to PA2 | The controller's signal path is populated or closed on the assembly |
| Compare direct and I²C samples | The decoded I²C state tracks repeated optical transitions |

If the direct output changes while the controller reports a constant state, check the PA2 link and verify the firmware payload definition.

### **3.8 Host Application Behavior**

Sample the state at a rate appropriate for the object's speed and the time it blocks the beam.

| Concern | Host behavior |
|---|---|
| Counting | Count one chosen edge per pass |
| Edge stability | Measure pulse widths before choosing a filter or polling period |
| I²C read error | Record the error and mark the sample invalid |

If counts are missed, compare the shortest observed pulse with the polling interval and any filtering delay.

### **3.9 Bench Verification**

Verify the optical path independently of the firmware before testing I²C.

| Step | Expected result |
|---|---|
| Identify J2 pin 1 and verify VSYS and common ground | Wiring agrees with the schematic |
| Observe SIGNAL with the slot clear | Stable HIGH |
| Insert an opaque flag and remove it several times | SIGNAL goes LOW and returns HIGH |
| Scan with only the UE0174 on the bus | Record any responding address and the scan rate |

If no address responds, check wiring, idle bus levels and whether the controller has UE0174 firmware loaded.

#### **3.9.1 Support Capture and Handoff**

Record the module revision, firmware version if known, VSYS, host model, connector used, clear and blocked SIGNAL levels, and I²C scan output.
