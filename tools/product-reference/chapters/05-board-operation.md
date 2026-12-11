## **5 Board Operation**

### **5.1 Hardware Setup and Direct GPIO Bring-Up**

With the host and module unpowered, connect ground and route J2 pin 1 to a compatible GPIO. After checking supply and logic compatibility, power the module and observe the input while passing an opaque flag through the slot.

### **5.2 Host I2C Setup**

Connect a host to one of the common I²C connectors and scan with only this module on the bus. Record the 7-bit address if it responds. Use the installed firmware's documented command set for beam-state reads.

### **5.3 Arduino Examples and Serial Output**

| Example | Serial output at 115200 baud |
|---|---|
| Direct GPIO | Initial input level, then changes as the beam is blocked and cleared |
| I²C scanner | Acknowledged 7-bit addresses and device count |

Select the host board and port, then use the GPIO or bus pins assigned by that
board. The scan sketch uses the default hardware `Wire` bus at 100 kHz.

### **5.4 Troubleshooting**

| Symptom | Check |
|---|---|
| SIGNAL stays fixed | Measure SIGNAL relative to J2 GND and move an opaque flag through the beam |
| Scan returns no devices | Verify VSYS, common ground, idle SDA/SCL levels and installed firmware |
| Direct output works but the decoded controller state stays fixed | Inspect the signal link to PA2 and verify the installed firmware's payload format |
