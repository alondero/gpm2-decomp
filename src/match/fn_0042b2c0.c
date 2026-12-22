// MATCH: exact
// Oracle function at virtual address 0x0042b2c0.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb21;

unsigned int FUN_0042b2c0(unsigned int param_1)
{
    if (((unsigned char)(&DAT_006adb21)[param_1 * 0xae] >= 0xd) ||
        ((&DAT_0069eb3b)[(unsigned int)(unsigned char)(&DAT_006adb21)[param_1 * 0xae] * 0xe78] == '')) {
        return 1;
    } else {
        return 0;
    }
}
