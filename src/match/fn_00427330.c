// MATCH: exact
// Oracle function at virtual address 0x00427330.

extern char DAT_0069ec20;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb28;
extern unsigned char DAT_006adb29;
extern unsigned char DAT_006adb38;
extern unsigned char DAT_006adb3c;
extern unsigned char DAT_006adb50;
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_00475390(unsigned int param_1, int param_2, int param_3);

int FUN_00427330(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned char param_5,
    unsigned int param_6, unsigned int param_7)
{
    int local_c[3];

    local_c[0] = (unsigned int)(unsigned char)(&DAT_006adb21)[param_1 * 0xae];
    local_c[1] = FUN_004417d0(param_2, param_3) - 1;
    local_c[2] = 1;
    if ((local_c[1] >= 0) && (local_c[1] < 0x4e)) {
        (&DAT_006adb22)[local_c[1] * 0xae] = (&DAT_006adb22)[param_1 * 0xae];
        (&DAT_006adb21)[local_c[1] * 0xae] = (unsigned char)local_c[0];
    }
    if ((local_c[2] != 0) && ((((&DAT_0069ec20)[(unsigned int)(unsigned char)(&DAT_006adb22)[param_1 * 0xae] * 4 + local_c[0] * 0xe78] & 4) == 4)
        && (local_c[0] + 0 != param_2)) && ((&DAT_006adb29)[param_1 * 0xae] != 0)) {
        FUN_00475390(local_c[0], 0xe, *(unsigned int *)(&DAT_006adb24 + param_1 * 0xae));
    }
    (&DAT_006adb22)[param_1 * 0xae] = (unsigned char)param_3;
    (&DAT_006adb21)[param_1 * 0xae] = (unsigned char)param_2;
    *(unsigned int *)(&DAT_006adb24 + param_1 * 0xae) = param_4;
    if ((&DAT_006adb50)[param_1 * 0xae] != 0) {
        param_7 = 0;
        param_6 = param_7;
    }
    *(unsigned int *)(&DAT_006adb38 + param_1 * 0xae) = param_6;
    *(unsigned int *)(&DAT_006adb3c + param_1 * 0xae) = param_7;
    (&DAT_006adb28)[param_1 * 0xae] = param_5;
    (&DAT_006adb29)[param_1 * 0xae] = param_5;
    return local_c[1];
}
