// MATCH: exact
// Oracle function at virtual address 0x00464cd0.

extern unsigned int DAT_00695f00;
extern unsigned char DAT_0069f050;
int FUN_00459110(void);
unsigned char * FUN_004c9950(int param_1, int param_2);

int FUN_00464cd0(int param_1, int param_2, int param_3)
{
    int pp;
    int mm;
    int gg;
    int ww;
    int jj;

    gg = 0;
    jj = 0;
    ww = -1;
    if (DAT_00695f00 == (void *)FUN_00459110) {
        for (gg = 0x13; gg < 0x1c; gg = gg + 1) {
            pp = (int)(unsigned char)(&DAT_0069f050)[param_2 * 0xe78 + gg];
            mm = (int)(unsigned char)(&DAT_0069f050)[param_1 * 0xe78 + gg];
            if (((mm <= pp) && (jj < pp - mm)) && ((&gg)[0] != param_3)) {
                jj = pp - mm;
                ww = gg;
            }
        }
    }
    else {
        for (; gg < 0x13; gg = gg + 1) {
            pp = FUN_004c9950(param_2, gg);
            mm = FUN_004c9950(param_1, gg);
            if (((((mm <= pp) && (jj < pp - mm)) && (gg != 8)) &&
                ((gg != 9 && (gg != 10)))) && (gg + 0 != param_3)) {
                jj = pp - mm;
                ww = gg;
            }
        }
    }
    return ww;
}
