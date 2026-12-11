// MATCH: exact
// Oracle function at virtual address 0x00403630. Workflow: docs/MATCHING.md

extern int DAT_006be730;
extern int DAT_006be734;

char FUN_00403630(int param_1, int param_2, int param_3, int param_4)
{
    if (param_1 > (DAT_006be730 + 0)) {
        return 0;
    }
    if (param_3 < (DAT_006be730 + 0)) {
        return 0;
    }
    if (DAT_006be734 < (param_2 + 0)) {
        return 0;
    }
    if (DAT_006be734 > (param_4 + 0)) {
        return 0;
    }
    return 1;
}
