// MATCH: exact
// Oracle function at virtual address 0x004a76f0.

extern unsigned char DAT_0065160f;
extern unsigned char DAT_00651610;
extern unsigned char DAT_00651611;

int FUN_004a76f0(int param_1)
{
    int result;

    int local_8;

    local_8 = (unsigned int)(unsigned char)(&DAT_0065160f)[param_1 * 0x62];
    if ((&DAT_00651611)[param_1 * 0x62] == 1) {
        local_8 = local_8 + 2;
    }
    result = (unsigned char)(&DAT_00651610)[param_1 * 0x62] * local_8 * 1000;
    return result;
}
