// MATCH: exact
// Oracle function at virtual address 0x004ee6d0. Workflow: docs/MATCHING.md

void FUN_004ee6c0();

void FUN_004ee6d0(int param_1, int param_2, int param_3)
{
    int aa;

    aa = param_3 + param_1;
    FUN_004ee6c0(param_1, param_2, param_3);
}
