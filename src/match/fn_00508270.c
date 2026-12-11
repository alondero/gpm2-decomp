// MATCH: exact
// Oracle function at virtual address 0x00508270. Workflow: docs/MATCHING.md

void FUN_00508290();

void FUN_00508270(int param_1, int *param_2)
{
    if (param_2[4] == 1) {
        FUN_00508290();
    }
}
