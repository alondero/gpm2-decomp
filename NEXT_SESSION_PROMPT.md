# Next session

Car-menu row four now stores genuine driver indices and resolves helmet image block numbers through byte-pinned `FUN_00414580`; the 4,096-byte image block read remains the controlled boundary.

## Next milestone-6 target

Propagate genuine `FUN_004508f0` beyond row four one tested finish chain at a time, or implement the row-four `FUN_00403460` helmet-image block read if the source asset/path ownership can be established narrowly. Write the failing executable test first.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.
