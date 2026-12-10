// MATCH: exact
// Oracle function at virtual address 0x0046d020. Workflow: docs/MATCHING.md

extern short DAT_006b47f4;

int FUN_0046d020(int first, int second)
{
    int local;

    local = (*(short *)((char *)&DAT_006b47f4 + first * 432 + second * 144) - 0x1f4) / 2;
    local = 0x84 - local;
    return local;
}
