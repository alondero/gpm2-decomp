// MATCH: exact
// Oracle function at virtual address 0x004e4810. Workflow: docs/MATCHING.md

int FUN_004039a0();

int FUN_004e4810(int param_1, int param_2, int param_3, int param_4)
{
    param_3 = FUN_004039a0(param_1, param_3, param_4, 4);
    param_3 = FUN_004039a0(param_2, param_3 + 3, param_4, 6);
    return param_3;
}
