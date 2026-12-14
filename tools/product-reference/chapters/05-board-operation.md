## **5 Board Operation**

### **5.1 Hardware Setup**

With the host and module unpowered, select either the I2C connection or the
direct J2 connection described in Section 4. Confirm a common ground and verify
the supply and signal levels before applying power.

### **5.2 Arduino Library Installation**

Install `DevLab_PhotoInterrupter` and its dependencies `DevLabDDP` and
`DevLab_Interface`. Section 8 lists their repositories. Select the host board
and serial port in Arduino IDE.

### **5.3 Host I2C Settings**

| Setting | Bring-Up Check |
|---|---|
| Bus and pins | Select the host's hardware I2C instance and the SDA/SCL pins wired to the module |
| Scan clock | The repository's scanner uses the default hardware `Wire` bus at 100 kHz |
| Address | The factory address is `0x32`. Scan the module on its own to check for a saved address. |
| Identity | Check that the driver detects DDP Device ID `0x0112` |

### **5.4 Arduino Examples and Serial Output**

| Example | Expected Output at 115200 Baud |
|---|---|
| `readBlocked` in the module library | DDP device information, `FREE` or `BLOCKED` transitions, and the pulse count |
| `beam_state` in this repository | Initial J2 input level, followed by changes as the beam is blocked and cleared |
| `i2c_scanner` in this repository | Acknowledged I2C addresses and device count |

Set `SIGNAL_PIN` to the GPIO wired to J2. In the library example, a physical
interruption should report `BLOCKED` and increment the counter.

### **5.5 Troubleshooting**

| Symptom | Check |
|---|---|
| Scan or initialization fails | Check power, ground and bus wiring. If an address responds, check the DDP identity. |
| SIGNAL stays fixed | Measure SIGNAL at J2 relative to GND and pass an opaque flag through the beam |
| J2 works while DDP is fixed or inverted | Inspect the PA2 link and compare the raw ADC with the firmware polarity |
