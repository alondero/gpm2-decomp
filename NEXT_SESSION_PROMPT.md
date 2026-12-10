# Next session

The team-record `+0x771` writer is now pinned and executable-proven. Calendar event types one through four dispatch to the rules-infringement choice screen `FUN_004c4720`; action `FUN_004c54d0` reads argument dwords three/four/five as fine, exclusion byte and severe-penalty flag, and the shared tail writes a nonzero exclusion byte into team record `+0x771` at oracle instruction `0x4c58dc`. The `--transporttest` harness seeds that event because the per-player generator middle is still controlled, then proves the byte write and the resulting conditional transport screen.

Byte-pinned `FUN_004a4ed0`/`FUN_004a5140` are now reflected in the shell: the entry counts nonzero `+0x771` bytes, bypasses transport directly into `FUN_004a5360` when the count is zero, and otherwise creates only the image-five Enter control at `(570,409)` before direct activation. The old seven-row live-capture transport model was removed; those rows belong to session-select. Fresh-career weekend tests therefore use two Enters from race announcement to the first hub. Appeal-dialog randomization, detailed rules-screen drawing, and the money/severe/news helpers remain controlled seams.

## Next milestone-6 target

Reconstruct the `FUN_004a5360` team scan and tail branch in executable depth: availability byte versus controlled-team byte, the `FUN_004a7600` helper/write for uncontrolled teams, the `0x515d4` stride-`0x62` exclusion marker, and the direct `FUN_00480000(4)` versus session-select outcome. Then continue into session-row state mutations or the accept validation/copy cascade. Write the failing executable test first; genuinely populated screens are interactive, so keep multi-row tests in separate boot processes unless a genuine back path exists.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.
