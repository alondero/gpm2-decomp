// MATCH: exact
// Oracle function at virtual address 0x00508000. Workflow: docs/MATCHING.md

void FUN_00507e90();
void FUN_00504ca0();
void FUN_0043b8a0();

void FUN_00508000(int param_1)
{
    if (param_1 == 0) {
        FUN_00507e90();
        FUN_00504ca0();
        FUN_0043b8a0();
    }
}
