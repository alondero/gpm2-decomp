// MATCH: exact
// Oracle function at virtual address 0x0044f460. Workflow: docs/MATCHING.md

void FUN_0044eb90();

void FUN_0044f460(int param_1, int param_2)
{
    if (param_1 != 0) {
        if (param_2 != 0) {
            FUN_0044eb90(param_1, 0);
        } else {
            FUN_0044eb90(param_1, 4);
        }
    }
}
