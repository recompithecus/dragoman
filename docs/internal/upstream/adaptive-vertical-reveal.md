# Vertical reveal

Behavior follows [Simon W. Jackson's MM8 reference tree at 66fe7a1](https://github.com/recompithecus/psxrecomp/commit/66fe7a1fc2f758bcfcc10eeb8ad0c0a6fdf0faac).
This port credits Simon in the commit trailer. It extends the existing GL
wide target rather than copying the fork's alternate canvas, cull, or HUD
paths. Title-owned commands still supply the actual tile rows.
