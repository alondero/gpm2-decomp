// MATCH: exact
// Oracle function at virtual address 0x0046ee70. Workflow: docs/MATCHING.md

extern unsigned char DAT_0069f978[];

int FUN_0046ee70(int param_1, int param_2, int param_3)
{
    return DAT_0069f978[param_1 * 3704 + param_2 + param_3 * 3];
}
