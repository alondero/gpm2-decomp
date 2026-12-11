// MATCH: exact
// Oracle function at virtual address 0x0044c7c0. Workflow: docs/MATCHING.md

void FUN_00506c40();

void FUN_0044c7c0(int param_1)
{
    int aa;

    if (param_1 == 0) {
        FUN_00506c40(0xf, 0, 0xfe, 0, &aa, 1);
    }
}
