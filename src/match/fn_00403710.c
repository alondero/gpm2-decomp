// MATCH: exact
// Oracle function at virtual address 0x00403710. Workflow: docs/MATCHING.md

extern int DAT_006be6e4;

int FUN_00403710(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    if (param_3 < param_1) {
        param_1 -= param_3;
    } else {
        param_1 = param_3 - param_1;
    }
    if (param_4 < (param_2 + 0)) {
        param_2 -= param_4;
    } else {
        param_2 = param_4 - param_2;
    }
    DAT_006be6e4 = param_1;
    if (param_2 > param_1) {
        DAT_006be6e4 = param_2;
    }
    if (param_5 < (param_1 + 0)) {
        return 0;
    }
    if (param_5 < (param_2 + 0)) {
        return 0;
    }
    return 1;
}
