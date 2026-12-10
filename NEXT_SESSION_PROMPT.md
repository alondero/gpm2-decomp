# Next session

Car-menu row four and Car Internals now both run genuine `FUN_004508f0(0x15,0)` icon-strip creation through their `FUN_004508b0` tails. The row-four asset path is also genuine through car-number-indexed `redbloks.edy` and helmet-indexed `helm1.edy` block reads.

## Next milestone-6 target

Propagate genuine `FUN_004508f0` to the next tested finish chain (Car Externals or car-menu rows two/three/five/six) one screen at a time, watching for mode gating and control-capacity interactions. Write the failing executable test first.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.
