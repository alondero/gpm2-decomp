// MATCH: exact
// Oracle function at virtual address 0x004417d0.

extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;

int FUN_004417d0(unsigned int param_1, unsigned int param_2)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
        if (((unsigned char)(&DAT_006adb21)[local_8 * 0xae] == param_1) &&
            ((unsigned char)(&DAT_006adb22)[local_8 * 0xae] == param_2)) {
            return local_8 + 1;
        }
    }
    return 0;
}
