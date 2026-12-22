// MATCH: exact
// Oracle function at virtual address 0x00414580.

extern unsigned char DAT_0069eb33;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb88;
extern short DAT_006dc7e0;

unsigned int FUN_00414580(int param_1)
{
    unsigned int local_3c [14];

    local_3c[0xd] = (unsigned int)(unsigned char)(&DAT_006adb88)[param_1 * 0xae];
    if (local_3c[0xd] == 99) {
        local_3c[0] = 6;
        local_3c[1] = 10;
        local_3c[2] = 0xe;
        local_3c[3] = 0x11;
        local_3c[4] = 0x12;
        local_3c[5] = 0x20;
        local_3c[6] = 0x21;
        local_3c[7] = 0x22;
        local_3c[8] = 0x23;
        local_3c[9] = 0x24;
        local_3c[10] = 0x25;
        local_3c[0xb] = 0x2b;
        local_3c[0xc] = 0x2c;
        if (((unsigned char)(&DAT_006adb21)[param_1 * 0xae] < 0xd) &&
            ((&DAT_0069eb3b)[(unsigned int)(unsigned char)(&DAT_006adb21)[param_1 * 0xae] * 0xe78] != 2)) {
            local_3c[0xd] =
                (unsigned int)(unsigned char)(&DAT_0069eb33)[(unsigned int)(unsigned char)(&DAT_006adb21)[param_1 * 0xae] * 0xe78];
        }
        else {
            local_3c[0xd] = (unsigned int)(unsigned char)(&DAT_0069eb33)[DAT_006dc7e0 * 0xe78];
        }
        local_3c[0xd] = local_3c[local_3c[0xd]];
    }
    return local_3c[0xd];
}
