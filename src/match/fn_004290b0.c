// MATCH: exact
// Oracle function at virtual address 0x004290b0.

extern unsigned char DAT_00690a10;
extern unsigned char DAT_0069cf0c;
extern short DAT_0069eb24;
extern unsigned char DAT_006adb29;
int atoi();

unsigned int FUN_004290b0(int param_1)
{
    int local_c;
    unsigned int iVar1;

    local_c = atoi(&DAT_00690a10 + 0x64);
    if (param_1 >= 0) {
        iVar1 = (unsigned int)(unsigned char)(&DAT_006adb29)[param_1 * 0xae];
    }
    else {
        iVar1 = 0;
    }
    if ((int)((&DAT_0069cf0c)[0] + 1) < (int)((int)DAT_0069eb24 + iVar1)) {
        return 1;
    }
    if ((int)((unsigned int)DAT_0069cf0c + (unsigned int)DAT_0069cf0c) < (int)(DAT_0069eb24 + local_c + iVar1)) {
        return 0;
    }
    return 1;
value_done:
    ;
}
