// MATCH: exact
// Oracle function at virtual address 0x0041a8f0.

extern char DAT_006adb21;
extern char DAT_006adb8b;
extern int DAT_006b7430;

int FUN_0041a8f0(void)
{
    int local_c;
    int local_8;

    for (local_c = 0, local_8 = 0; local_c < 0x4e; local_c = local_c + 1) {
        if (((&DAT_006adb8b)[local_c * 0xae] != 0) && ((unsigned char)(&DAT_006adb21)[local_c * 0xae] < 0xd))
        {
            (&DAT_006b7430)[local_8] = local_c;
            local_8 = local_8 + 1;
        }
    }
    return local_8;
}
