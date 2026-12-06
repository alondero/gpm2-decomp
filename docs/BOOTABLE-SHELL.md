## Calendar seat eligibility - genuine, and the corrected season model

`FUN_004a8dd0` is implemented genuinely: the mask word at seat record
`+0x14` (`team*432 + seat*144` from `0x6b4780`) ANDed against global mask
word `0x69cefc`; a nineteen-iteration loop per seat reusing the
attribute-zero fetcher, the contract-byte (`0x715f80[i]-1`) sentinel-scan
substitution and the development-byte (`0x69ced4[i]`) comparison, setting
bit `(1 << (i+9))` per failing seat; then the `FUN_00459eb0` suitability
score below threshold word `0x69cefa` sets bit `0x10000000`. The mask is
written to the output pointer and the pass/fail returned. Byte-pinned at
`0x4a8dee`/`0x4a8e51`/`0x4a8ea9`/`0x4a8ed2`.

Consequence - the corrected season model: in the shell's flat career
state the seat-record region is never initialised (the genuine
initialiser lives deep in the career-setup chain - partial decode at
`0x42fdxx` memsets name fields and zeroes words at `+0x3e/+0x40` inside
team/seat loops), so every seat computes eligible=1 and **no type-0xa
events append**. This is faithful: type-0xa events are exception events
(prior inventory evidence: the illegal-parts user action appends type-10
calendar events - they fire for seats needing attention), not the season
spine. The season spine is the big generator `FUN_004b82a0` - 17 base
events plus per-team events in single player (byte-pinned count model).
The event-detail-screen interactive loop machinery remains implemented
and correct but is dormant until genuine seat data exists; the advance
test now asserts the genuine flat-state chain (empty build, immediate
exhaustion into the context-one controlled-team scan).

`FUN_00459eb0` suitability scoring - fully decoded, blocked on data:
nineteen byte-columns of the seat record each index a three-word group in
the weight table at `0x6b2254` (column strides of `0x30` bytes in the
scrambled oracle order - bytes `0,1,2,3,4,5,6,0xa,7,8,9,0xc,0xb,0xd..0x12`
map to strides `0,0x30,...,0x120,0x1e0,0x180,0x150,0x1b0,0x240,0x210,
0x270...0x360` - the same 7/8 (and here also b/c) swap family as the
fetcher); plus the seat-record word at `+0x76`; plus team-record byte `+5`
(`team*3704+0x69eb35`) times sixteen indexing a second table at
`0x69def4`; plus mask-bit bonuses (+8 for bit0, +3 for bit1, continuing).
**Both weight tables are runtime-populated `.bss`** - implementing the
scoring genuinely requires decoding their initialisation chain first.
Until then it stays controlled (modelled as passing), the last controlled
seam in the eligibility path.

Race-weekend launcher wiring probe: no direct calls to the race-weekend
chain (`FUN_0050bf00`/`FUN_0050bf20`/`FUN_004a77e0`) exist inside the
event-type dispatcher `0x4c3df0-0x4c4700`; the four launcher call sites
`0x483e25`/`0x48bd79`/`0x50beda`/`0x52e042` live elsewhere - the race
weekend is reached indirectly through screens or the master loop, decode
pending.

