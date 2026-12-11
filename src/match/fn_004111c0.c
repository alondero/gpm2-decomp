// MATCH: exact
// Oracle function at virtual address 0x004111c0. Workflow: docs/MATCHING.md

extern short DAT_0069f3e0[];

int FUN_004111c0(int param_1, int param_2)
{
    return *(short *)((char *)DAT_0069f3e0 + param_1 * 3704 + param_2 * 28);
}
