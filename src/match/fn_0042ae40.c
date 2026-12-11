// MATCH: exact
// Oracle function at virtual address 0x0042ae40. Workflow: docs/MATCHING.md

extern unsigned char DAT_0069ef14[];

int FUN_0042ae40(int param_1, int param_2)
{
    return DAT_0069ef14[param_1 * 3704 + (param_2 + 4) * 52];
}
