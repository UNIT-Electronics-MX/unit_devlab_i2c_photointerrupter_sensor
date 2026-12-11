# UE0174 Software

Use the direct output to read beam transitions without a device-specific I²C library. The scanner checks whether a controller responds on the bus.

- [Arduino examples](examples/README.md)
- [I²C protocol status](protocol/README.md)

Connect the host and module grounds. Verify the board's VSYS rating and the host GPIO limits before powering the module. The direct output and I²C pull-ups are referenced to VSYS.
