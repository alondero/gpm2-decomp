# Next session

Car-menu row four now performs its genuine file loading: `general.edy`, `chasbutt.edy`, `colflags.edy`, indexed `redbloks.edy` blocks and helmet-indexed `helm1.edy` blocks all flow through reconstructed `FUN_00403340`/`FUN_00403460` into the oracle allocation-backed buffers. Row car-number bytes at team record `+0xaee` are still zero because that career initialization write is not yet reconstructed.

## Next milestone-6 target

Reconstruct the team-record car-number initialization at `+0xaee` so row-four `redbloks.edy` block selection uses genuine nonzero car numbers, or propagate genuine `FUN_004508f0` beyond row four one tested finish chain at a time. Write the failing executable test first.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.
