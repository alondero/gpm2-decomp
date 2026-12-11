// MATCH: exact
// Oracle function at virtual address 0x004d1da0. Workflow: docs/MATCHING.md

int FUN_004d1da0(int param_1)
{
    if (param_1 > 0x3c) {
        return 0;
    } else {
        if (param_1 < 0x1f) {
            return 2;
        }
    }
    return 1;
}
