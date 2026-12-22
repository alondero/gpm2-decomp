// MATCH: exact
// Oracle function at virtual address 0x0042b350.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb21;
extern char DAT_006adb34;
extern unsigned char DAT_006adb40;

int FUN_0042b350(int param_1)
{
    if ((&DAT_006adb34)[param_1 * 0xae] != 0) {
        return 1;
    }
    if (*(unsigned short *)(&DAT_006adb40 + param_1 * 0xae) != 0) {
        return 1;
    }
    if (((unsigned char)(&DAT_006adb21)[param_1 * 0xae] < 0xd) &&
        ((&DAT_0069eb3b)[(unsigned int)(unsigned char)(&DAT_006adb21)[param_1 * 0xae] * 0xe78] != 2)) {
        return 1;
    }
    return 0;
}
