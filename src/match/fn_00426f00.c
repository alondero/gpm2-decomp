// MATCH: exact
// Oracle function at virtual address 0x00426f00.

extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb38;
extern unsigned char DAT_006adb3c;
extern unsigned int DAT_006b7430;
extern unsigned int DAT_006b7434;

void FUN_00426f00(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
        if ((&DAT_006adb21)[local_8 * 0xae] != 2) {
            if (DAT_006b7430 < *(unsigned int *)(&DAT_006adb38 + local_8 * 0xae)) {
                DAT_006b7430 = *(unsigned int *)(&DAT_006adb38 + local_8 * 0xae);
            }
            if (DAT_006b7434 < *(unsigned int *)(&DAT_006adb3c + local_8 * 0xae)) {
                DAT_006b7434 = *(unsigned int *)(&DAT_006adb3c + local_8 * 0xae);
            }
        }
    }
}
