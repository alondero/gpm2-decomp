# Next session

Car-menu row four, Car Internals and Car Externals now run genuine `FUN_004508f0(0x15,0)` icon-strip creation through their `FUN_004508b0` tails. Row-four asset loading is also genuine through car-number-indexed `redbloks.edy` and helmet-indexed `helm1.edy` block reads.

## Next milestone-6 target

Propagate genuine `FUN_004508f0` to car-menu rows two, three, five or six one tested screen at a time, watching for mode gating and control-capacity interactions. Write the failing executable test first.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.
