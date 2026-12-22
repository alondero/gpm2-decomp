// MATCH: exact
// Oracle function at virtual address 0x004c3230.

unsigned int
FUN_004c3230(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7,
    int param_8)
{
    if (param_1 < param_5) return 1;
    else if (param_5 < param_1) return 0;
    if (param_2 < param_6) return 1;
    else if (param_6 < param_2) return 0;
    if (param_3 < param_7) return 1;
    else if (param_7 < param_3) return 0;
    if (param_8 > (param_4 + 0)) return 1;
    return 0;
}
