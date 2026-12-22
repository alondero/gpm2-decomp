// MATCH: exact
// Oracle function at virtual address 0x004c1580.

extern unsigned char DAT_006ad160;
extern unsigned char DAT_006ad16c;

int FUN_004c1580(int param_1)
{
    int local_c;
    int local_8;

    local_c = 0;
    if ((param_1 < 0) || (param_1 >= 0x20)) {
        param_1 = 0;
    }
    local_8 = (char)(&DAT_006ad160)[param_1 * 0x4c] * 0x32;
    for (; local_c < 5; local_c = local_c + 1) {
        local_8 = local_8 + (int)*(short *)(&DAT_006ad16c + param_1 * 0x4c + local_c * 2) *
            (local_c + 1) * 0x14;
    }
    return local_8;
}
