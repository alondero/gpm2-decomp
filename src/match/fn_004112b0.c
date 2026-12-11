// MATCH: exact
// Oracle function at virtual address 0x004112b0. Workflow: docs/MATCHING.md

extern short DAT_007161fa[];

int FUN_004112b0(int param_1, int param_2)
{
    DAT_007161fa[param_1] = param_2;
    return param_2;
}
