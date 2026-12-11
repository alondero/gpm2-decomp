// MATCH: exact
// Oracle function at virtual address 0x005022a0. Workflow: docs/MATCHING.md

void FUN_00506c40();

void FUN_005022a0(int param_1, int param_2, int param_3)
{
    int aa[3];

    aa[0] = param_1;
    aa[1] = param_2;
    aa[2] = param_3;
    FUN_00506c40(0x35, 0, 0xfc, 0, aa, 0xc);
}
