# Host refresh divisor

Behavior adapted from [Simon W. Jackson's MM8 fork commit 66fe7a1](https://github.com/recompithecus/psxrecomp/commit/66fe7a1fc2f758bcfcc10eeb8ad0c0a6fdf0faac).
The commit trailer credits Simon. This port modifies master's shared display
probe and present-sync tests rather than using the fork's startup-only 120 Hz
check. Drawable scaling and other rendering changes are excluded.
