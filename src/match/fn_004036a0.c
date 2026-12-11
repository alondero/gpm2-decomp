// MATCH: exact
// Oracle function at virtual address 0x004036a0. Workflow: docs/MATCHING.md

extern int DAT_006be730;
extern int DAT_006be734;

char FUN_004036a0(int param_1, int param_2)
{
    if (param_1 > (DAT_006be730 + 0)) {
        return 0;
    }
    if (param_1 + 0x20 < DAT_006be730) {
        return 0;
    }
    if (DAT_006be734 < (param_2 + 0)) {
        return 0;
    }
    if (param_2 + 0x20 < DAT_006be734) {
        return 0;
    }
    return 1;
}
