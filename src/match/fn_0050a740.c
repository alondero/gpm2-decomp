// MATCH: partial
// Oracle function at virtual address 0x0050a740. Workflow: docs/MATCHING.md
// STUCK: oracle threads both success paths through shared return-1 with
// jump-on-true emission and tests the version high byte with `cmp ah, 0x5f`
// after and-masking 0xffff; tried flat independent returns and the ||
// restructuring - neither reproduces the threading or the cmp-ah shape.
// Best 81.5%.

__declspec(dllimport) int __stdcall GetVersion();

int FUN_0050a740()
{
    int pp;

    pp = GetVersion();
    if ((unsigned char)pp >= 4) {
        return 1;
    }
    if (((pp & 0xffff) >> 8) == 0x5f) {
        return 1;
    }
    return 0;
}
