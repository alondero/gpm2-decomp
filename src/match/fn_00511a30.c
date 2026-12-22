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
    int i;
    int j;

    for (i = 0; i < 39; i++) {
        DAT_006789d0[i] = 0;
        DAT_00645db0[i] = 0;
        DAT_00645e10[i] = 0;
        DAT_00638b80[i] = 0;
        DAT_00651b20[i] = 0;
        DAT_0066e510[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 151; j++) {
            DAT_00646080[i][j] = 0;
        }
    }
    DAT_0067dbd4 = 9;
}
