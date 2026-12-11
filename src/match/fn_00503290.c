// MATCH: exact
// Oracle function at virtual address 0x00503290. Workflow: docs/MATCHING.md

void FUN_00508290();
void FUN_0044c2b0();
void FUN_0044b210();

void FUN_00503290(int param_1)
{
    FUN_00508290();
    if (param_1 != 0) {
        FUN_0044c2b0();
    } else {
        FUN_0044b210();
    }
}
