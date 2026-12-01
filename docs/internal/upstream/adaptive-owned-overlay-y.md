# Adaptive owned overlay Y

Behavior follows [Simon W. Jackson's reference tree at 66fe7a1](https://github.com/recompithecus/psxrecomp/commit/66fe7a1fc2f758bcfcc10eeb8ad0c0a6fdf0faac).
The commit trailer credits Simon. This port reuses master's guarded packet
identity and flat mask mechanisms, not the old global HUD mode or any
assumption about which title owns a packet.
