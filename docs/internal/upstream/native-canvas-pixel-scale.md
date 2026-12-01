# Native canvas pixel scale

Adapted from the native canvas solver and presentation policy in [Simon W. Jackson's 66fe7a1](https://github.com/recompithecus/psxrecomp/commit/66fe7a1fc2f758bcfcc10eeb8ad0c0a6fdf0faac).
The commit trailer credits Simon. The existing adaptive resize path and GL
wide target own the drawable and scanout; cadence and HUD policy are separate.
