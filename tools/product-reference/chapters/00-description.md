## **Description**

The DevLab I2C Photointerrupter Sensor (MPN **UE0174**) detects an opaque object passing through a slot. The object interrupts the infrared beam between the emitter and phototransistor. The conditioning stage converts the change in photocurrent into a logic level.

### **Applications**

- Optical end stops
- Counting flags on a moving mechanism
- Detection of a reference position

### **DevLab Format Compatibility**

J1, J3 and J4 share the same I2C bus. A compatible host GPIO can monitor SIGNAL at J2. The PA2 link routes the same signal to the onboard controller.

### **Hardware Features**

- Slotted infrared emitter and phototransistor
- MMBT3906LP-7B conditioning stage
- PY32F003 controller with ADC acquisition
- Beam state, edge detection and 16-bit interruption counter
- Power and user indicators

The DevLab Device Protocol (DDP) profile uses the 7-bit factory address `0x32` and Device ID `0x0112`.
