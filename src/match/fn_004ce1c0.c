// MATCH: exact
// Oracle function at virtual address 0x004ce1c0.

extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb29;
extern char DAT_006adb8b;
int FUN_004417d0(unsigned int param_1, unsigned int param_2);

unsigned int FUN_004ce1c0(int param_1)
{
    int mm;
    int pp;
    int jj;
    int ww;

    if ((&DAT_006adb8b)[param_1 * 0xae] != 0) {
        return 0;
    }
    if ((unsigned char)(&DAT_006adb29)[param_1 * 0xae] < 4) {
        return 0;
    }
    mm = (&DAT_006adb21)[param_1 * 0xae];
    if (mm >= 0xe) {
        return 0;
    }
    pp = FUN_004417d0(mm, 0);
    jj = FUN_004417d0(mm, 1);
    ww = FUN_004417d0(mm, 2);
    if (((((&DAT_006adb22)[param_1 * 0xae] == 0) &&
        ((&DAT_006adb8b)[(jj - 1) * 0xae] == 0)) && (ww != 0)) &&
        ((&DAT_006adb8b)[(ww - 1) * 0xae] == 0)) {
        return 1;
    }
    if ((((&DAT_006adb22)[param_1 * 0xae] == 1) &&
        ((&DAT_006adb8b)[(pp - 1) * 0xae] == 0)) &&
        ((ww != 0 && ((&DAT_006adb8b)[(ww - 1) * 0xae] == 0)))) {
        return 1;
    }
    if ((((&DAT_006adb22)[param_1 * 0xae] == 2) &&
        ((&DAT_006adb8b)[(pp - 1) * 0xae] == 0)) &&
        ((&DAT_006adb8b)[(ww - 1) * 0xae] == 0)) {
        return 1;
    }
    return 0;
}
