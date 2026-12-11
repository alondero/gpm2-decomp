// MATCH: exact
// Oracle function at virtual address 0x004e26c0. Workflow: docs/MATCHING.md

extern short DAT_0069cefa;
extern short DAT_006b47f4;

int FUN_004e26c0(int first, int second)
{
    int local;

    local = (*(short *)((char *)&DAT_006b47f4 + first * 432 + second * 144) - DAT_0069cefa) / 10;
    return local + 0x37;
}
