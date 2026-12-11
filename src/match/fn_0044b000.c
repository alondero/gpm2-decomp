// MATCH: exact
// Oracle function at virtual address 0x0044b000. Workflow: docs/MATCHING.md

int FUN_00409ad0();
int FUN_0044b050();

void FUN_0044b000(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    FUN_00409ad0(param_1, param_2, param_3, param_4, param_5);
    return;
    FUN_0044b050(param_1, param_2, param_3, param_4, 0xd, 0xc);
}
