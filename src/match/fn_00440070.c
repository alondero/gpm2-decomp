// MATCH: exact
// Oracle function at virtual address 0x00440070.

extern unsigned char DAT_0069f61e;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;

int FUN_00440070(unsigned int param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
        if (((unsigned char)(&DAT_006adb21)[local_8 * 0xae] < 0xd) &&
            ((unsigned char)(&DAT_0069f61e)
            [(unsigned int)(unsigned char)(&DAT_006adb21)[local_8 * 0xae] * 0xe78 +
            (unsigned int)(unsigned char)(&DAT_006adb22)[local_8 * 0xae]] == param_1)) {
            return local_8;
        }
    }
    return -1;
}
