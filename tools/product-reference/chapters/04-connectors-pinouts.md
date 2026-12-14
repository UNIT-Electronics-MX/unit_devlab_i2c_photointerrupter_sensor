## **4 Connectors and Pinouts**

### **4.1 Connector and Pin Assignments**

| Pin | J1 / J3 / J4 | J2 |
|---|---|---|
| 1 | GND | SIGNAL |
| 2 | VSYS | GND |
| 3 | SDA | VSYS |
| 4 | SCL | — |

### **4.2 I2C Connector Positions and Orientation**

J1, J3 and J4 are 1 mm pitch connector positions on the same I2C bus.
The shields are tied to GND. Use the 3D board view and the pinout PDFs
in Section 8 to identify pin 1 before connecting power.

![UE0174 top view showing VCC, SIG, SDA and SCL markings](../../../hardware/resources/unit_top_v_1_1_0_ue0174_i2c_photointerrupter_sensor_3d.png){width=3.5in}

### **4.3 Direct Signal and Service Pads**

| Group | Connections |
|---|---|
| J2 | 2.54 mm header with SIGNAL, GND and VSYS |
| TP1 | Reset |
| TP2 / TP3 | SDA / SCL |
| TP4 / TP5 | TX / RX |
| TP6 / TP7 | TX / RX |
| TP8 / TP9 | VSYS / GND |

Confirm the pad location against the schematic before probing. When using J2
alongside an I²C connection, use a common ground and one source for VSYS.
