// MATCH: exact
// Oracle function at virtual address 0x00418e90.

extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb28;
extern unsigned char DAT_006adb29;

int FUN_00418e90(int param_1)
{
    int local_8;

    if ((&DAT_006adb28)[0 + param_1 * 0xae] == (&DAT_006adb29)[param_1 * 0xae]) {
        local_8 = *(int *)(&DAT_006adb24 + param_1 * 0xae);
    }
    else {
        local_8 = (*(unsigned int *)(&DAT_006adb24 + param_1 * 0xae) /
            (unsigned int)(unsigned char)(&DAT_006adb28)[param_1 * 0xae]) *
            (unsigned int)(unsigned char)(&DAT_006adb29)[param_1 * 0xae];
    }
    return local_8;
}
