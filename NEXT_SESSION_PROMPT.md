# Next session

`FUN_004a5360` team scan and tail branch are now reconstructed in executable depth. The transport accept path scans teams zero through twelve after the controlled allocation/field-initialization seams: nonzero team availability byte `+0x771` writes the stride-`0x62` session exclusion marker word `+0x24=1`; a clear availability byte with controlled-team byte `+0xb==1` selects the first controlled team in dword `0x69c994`; otherwise the shell runs the genuine `FUN_004a7600`/`FUN_004a76f0` weighted-score arithmetic and writes the score to team-record dword `+0x9e2`. `--transporttest` seeds the required controlled data, proves team-zero exclusion, proves the deterministic score `6780`/write, and follows the no-controlled-team tail directly into `FUN_00480000(4)`; the fresh-career path still selects team zero and opens session-select. `FUN_004a8310` internals and the initial scan-field population loop remain controlled.

## Next milestone-6 target

Reconstruct the session-select OK control validation/copy cascade in executable depth. Start from oracle action `FUN_004a68a0` control 22 and decode the validation/copy chain that ends in `FUN_00480000(4)` for the single-player path. Cover selected row-state mutations first if the cascade depends on them. Write the failing executable test before changing the shell. Genuinely populated screens are interactive, so keep multi-row tests in separate boot processes unless a genuine back path exists.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.
