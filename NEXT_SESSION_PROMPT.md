# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,789/2,277 functions and 590,700/1,262,784 bytes (46.78%) are byte-exact. About 40,692 more exact bytes are needed for 50%.

Best next steps: continue the large parked `FUN_0051ae30` network rows output starter (2,645 bytes): reconstruct its 0x1bc-byte ordered frame, dword booleans and string-pointer caches. Other byte-mass targets are `FUN_00482880` (3,752), `FUN_00510680` (2,903), and `FUN_0050cd80` (10,352). The tiny 122-byte cluster `FUN_004ebcf0` / `FUN_004ec130` / `FUN_004ec2a0` remains available for quick incremental progress.

Useful new lesson: unsigned threshold booleans can produce `cmp value,1; mov eax,0; adc eax,-1; and eax,2`; declare the tested parameter `uint` and omit compiler-generated switch temporaries from explicit ordered frames.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.
