// MATCH: exact
// Oracle function at virtual address 0x00429720.

extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb29;

unsigned int FUN_00429720(int param_1)
{
    if (0xe <= (unsigned char)(&DAT_006adb21)[param_1 * 0xae]) {
        return 1;
    }
    if (8 < (unsigned char)(&DAT_006adb29)[param_1 * 0xae]) {
        return 0;
    }
    return 1;
}
