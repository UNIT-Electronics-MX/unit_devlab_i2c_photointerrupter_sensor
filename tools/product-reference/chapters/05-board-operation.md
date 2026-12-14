## **5 Board Operation**

### **5.1 Beam Detection**

The DevLab Device Protocol (DDP) profile uses the 7-bit factory address `0x32` and Device ID `0x0112`. Firmware 1.1 samples PA2 every millisecond. Three consecutive samples at or above 2800 qualify a blocked slot. Three at or below 1300 qualify a clear slot. The host writes a selector, issues STOP and waits approximately 2 ms before reading.

| Condition or data | Interpretation |
| --- | --- |
| Clear slot | J2 is low and bit 0 of the state byte is clear. |
| Opaque flag enters | J2 rises. A qualified interruption sets bit 0 and increments the counter. |
| Flag leaves | J2 returns low. The accepted state clears after qualification. |

### **5.2 Application Behavior**

Selector `0x80` returns the state and `0x83` returns the little-endian count. The counter wraps after 65535 and clears on restart. Reading `0x82` clears the edge flag, so applications sharing that flag benefit from a single status reader.
