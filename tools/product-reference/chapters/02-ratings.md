## **2 Ratings**

### **2.1 Board Supply and Signal Levels**

| Parameter | Schematic information |
|---|---|
| Supply | VSYS feeds the controller, emitter and pull-ups |
| SDA and SCL pull-ups | 10 kΩ each to VSYS |
| SIGNAL | Q1 sources from VSYS and R7 provides a 10 kΩ pull-down |

Confirm the approved VSYS range, current budget and host logic compatibility before applying power. The UE0174 source package provides the circuit but does not specify guaranteed voltage limits, supply current or environmental ratings.

### **2.2 Controller and Optical Front End**

| Circuit | Confirmed design information |
|---|---|
| IC1 | PY32F003L24D6TR supplied from VSYS, with a 1 µF bypass capacitor at C2 |
| IC2 emitter | Powered through the 220 Ω series resistor R1 |
| IC2 receiver | Drives the Q1 stage through R6 (1.1 kΩ) |
| SIGNAL | Exposed at J2 and routed to PA2 through the schematic link |

### **2.3 Digital Interface and Firmware Characteristics**

Match the host I/O voltage limits to the VSYS-referenced signal and bus pull-ups
before connecting the host. Firmware v1.1 supports an I2C clock of up to
400 kHz. Section 3 lists the response timing and DDP commands. Verify operation
on the assembled module during bring-up.
