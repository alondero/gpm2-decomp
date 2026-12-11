// MATCH: exact
extern unsigned char DAT_006789d0[];
extern unsigned char DAT_00645db0[];
extern unsigned char DAT_00645e10[];
extern unsigned char DAT_00638b80[];
extern unsigned char DAT_00651b20[];
extern unsigned char DAT_0066e510[];
extern unsigned char DAT_00646080[][151];
extern short DAT_0067dbd4;

void FUN_00511a30()
{
    int pp;
    int mm;

    for (pp = 0; pp < 39; pp++) {
        DAT_006789d0[pp] = 0;
        DAT_00645db0[pp] = 0;
        DAT_00645e10[pp] = 0;
        DAT_00638b80[pp] = 0;
        DAT_00651b20[pp] = 0;
        DAT_0066e510[pp] = 0;
    }
    for (pp = 0; pp < 10; pp++) {
        for (mm = 0; mm < 151; mm++) {
            DAT_00646080[pp][mm] = 0;
        }
    }
    DAT_0067dbd4 = 9;
}
