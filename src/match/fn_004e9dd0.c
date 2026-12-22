// MATCH: exact
// Oracle function at virtual address 0x004e9dd0.

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb21;
extern char DAT_006adb22;
extern unsigned char DAT_006adb58;
extern unsigned char DAT_006adb5a;
extern int DAT_006b7430;

int FUN_004e9dd0(void)
{
    int local_10;
    int local_c;
    int local_8;

    for (local_c = 0, local_10 = 0; (int)local_c < 0x1a; local_c = local_c + 1) {
        for (local_8 = 0; (int)local_8 < 0x4e; local_8 = local_8 + 1) {
            if (((unsigned char)(&DAT_006adb58)[local_8 * 0xae] == local_c) &&
                (((((unsigned char)(&DAT_006adb22)[local_8 * 0xae] < 2 &&
                ((&DAT_006adb21)[local_8 * 0xae] != 14)) &&
                ((&DAT_0069eb3b)[(unsigned int)(unsigned char)(&DAT_006adb21)[local_8 * 0xae] * 0xe78] != 2)) ||
                (*(unsigned short *)(&DAT_006adb5a + local_8 * 0xae) > 0)))) {
                (&DAT_006b7430)[local_10] = (unsigned int)(unsigned short)local_c << 0x10 | local_8 & 0xffff;
                local_10 = local_10 + 1;
            }
        }
    }
    return local_10;
}
