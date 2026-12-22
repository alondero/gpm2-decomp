// MATCH: exact
// Oracle function at virtual address 0x00442a60.

extern unsigned char DAT_0069cf0c;
extern short DAT_0069cf0e;
extern short DAT_0069eb24;
extern char DAT_0069eb58;

unsigned int FUN_00442a60(int param_1, unsigned int param_2)
{
    int local_8;

    if ((unsigned char)(&DAT_0069eb58)[param_1 * 0xe78] == param_2) {
        return 1;
    }
    if (DAT_0069eb24 == 0) {
        return 1;
    }
    for (local_8 = 0; local_8 < DAT_0069eb24; local_8 = local_8 + 1) {
        if ((int)(short)(&DAT_0069cf0e)[local_8] == param_2) {
            return 1;
        }
    }
    for (local_8 = 0; local_8 < (int)(unsigned int)DAT_0069cf0c; local_8 = local_8 + 1) {
        if ((int)(short)(&DAT_0069cf0e)[local_8] == param_2) {
            return 0;
        }
    }
    return 1;
}
