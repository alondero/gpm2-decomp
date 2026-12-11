// MATCH: exact
// Oracle function at virtual address 0x00411260. Workflow: docs/MATCHING.md

extern short DAT_0071615a[];

int FUN_00411260(int param_1, int param_2)
{
    DAT_0071615a[param_1] = param_2;
    return param_2;
}
