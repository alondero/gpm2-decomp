// MATCH: exact
// Oracle function at virtual address 0x004c32f0.

unsigned int
FUN_004c32f0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7,
    int param_8)
{
    if (param_5 < param_1) {
        return 1;
    }
    else if (param_1 < param_5) {
        return 0;
    }
    if (param_6 < (param_2 + 0)) {
        return 1;
    }
    else if ((param_2 + 0) < param_6) {
        return 0;
    }
    if (param_7 < (param_3 + 0)) {
        return 1;
    }
    else if ((param_3 + 0) < param_7) {
        return 0;
    }
    if (param_8 < (param_4 + 0)) {
        return 1;
    }
    return 0;
}
