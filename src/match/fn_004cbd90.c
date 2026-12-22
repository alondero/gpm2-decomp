// MATCH: exact
// Oracle function at virtual address 0x004cbd90.

extern unsigned char DAT_0069cf0c;
extern unsigned char DAT_0069df02;
extern short DAT_0069eb24;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb3c;
extern unsigned char DAT_0069eb3e;
extern unsigned char DAT_0069eb3f;
extern unsigned char DAT_0069eb44;
extern unsigned char DAT_0069eb48;
extern unsigned char DAT_0069eb4a;
extern unsigned char DAT_0069eb4b;
extern unsigned char DAT_0069eb50;
extern unsigned char DAT_0069eb51;
extern unsigned char DAT_0069eb52;
extern unsigned char DAT_0069f2a3;
extern unsigned char DAT_0069f970;
extern unsigned char DAT_0069f971;
extern unsigned char DAT_006adb1e;
int FUN_004c3c40(unsigned char param_1, unsigned char param_2, unsigned char param_3);
unsigned int FUN_004de2e0(int param_1, unsigned int param_2, unsigned short param_3);
int FUN_004f0da0(unsigned char param_1);
int FUN_004f1c20(unsigned char param_1);
int FUN_004f1f20(int param_1);

void FUN_004cbd90(int param_1)
{
    --(&DAT_0069eb4b)[param_1 * 0xe78];
    if ((&DAT_0069eb4b)[param_1 * 0xe78] == 0) {
        if ((&DAT_0069eb3b)[param_1 * 0xe78] == 1) {
            FUN_004de2e0(param_1, 0, 0xe, 4, (&DAT_0069eb48)[param_1 * 0xe78], 0xffffffff);
            if ((DAT_006adb1e != 9) || (DAT_0069eb24 + 1 < (int)(unsigned int)(&DAT_0069cf0c)[0])) {
                FUN_004c3c40(0x12, param_1, 1, 0xffffffff);
            }
            (&DAT_0069eb48)[param_1 * 0xe78] = 5;
        }
        else if ((&DAT_0069eb3b)[param_1 * 0xe78] == 0) {
            (&DAT_0069eb48)[param_1 * 0xe78] =
                (&DAT_0069df02)[(unsigned int)(unsigned char)(&DAT_0069eb35)[param_1 * 0xe78] * 0x20];
            (&DAT_0069eb4a)[param_1 * 0xe78] = FUN_004f1c20((&DAT_0069eb48)[param_1 * 0xe78]);
            (&DAT_0069eb4b)[param_1 * 0xe78] = (&DAT_0069eb4a)[param_1 * 0xe78];
        }
    }
    --(&DAT_0069eb3f)[param_1 * 0xe78];
    if ((&DAT_0069eb3f)[param_1 * 0xe78] == 0) {
        if ((&DAT_0069eb3b)[param_1 * 0xe78] == 1) {
            FUN_004de2e0(param_1, 0, 0xe, 1, (&DAT_0069eb3c)[param_1 * 0xe78], 0xffffffff);
            if ((DAT_006adb1e != 9) || (DAT_0069eb24 + 1 < (int)(unsigned int)(&DAT_0069cf0c)[0])) {
                FUN_004c3c40(0x16, param_1, 1, 0xffffffff);
            }
            (&DAT_0069eb3c)[param_1 * 0xe78] = 5;
        }
        else if ((&DAT_0069eb3b)[param_1 * 0xe78] == 0) {
            (&DAT_0069eb3c)[param_1 * 0xe78] =
                (char)((int)(unsigned int)(unsigned char)(&DAT_0069f2a3)[param_1 * 0xe78] >> 1);
            (&DAT_0069eb3e)[param_1 * 0xe78] = FUN_004f0da0((&DAT_0069eb3c)[param_1 * 0xe78]);
            (&DAT_0069eb3f)[param_1 * 0xe78] = (&DAT_0069eb3e)[param_1 * 0xe78];
        }
    }
    --(&DAT_0069f971)[param_1 * 0xe78];
    if ((&DAT_0069f971)[param_1 * 0xe78] == 0) {
        if ((&DAT_0069eb3b)[param_1 * 0xe78] == 1) {
            FUN_004de2e0(param_1, 0, 0xe, 0, (&DAT_0069eb44)[param_1 * 0xe78], 0xffffffff);
            if ((DAT_006adb1e != 9) || (DAT_0069eb24 + 1 < (int)(unsigned int)(&DAT_0069cf0c)[0])) {
                FUN_004c3c40(0x23, param_1, 1, 0xffffffff);
            }
            (&DAT_0069eb44)[param_1 * 0xe78] = 5;
        }
        else if ((&DAT_0069eb3b)[param_1 * 0xe78] == 0) {
            (&DAT_0069eb44)[param_1 * 0xe78] =
                (char)((int)(unsigned int)(unsigned char)(&DAT_0069f2a3)[param_1 * 0xe78] >> 1);
            (&DAT_0069f970)[param_1 * 0xe78] = FUN_004f1f20((&DAT_0069eb44)[param_1 * 0xe78]);
            (&DAT_0069f971)[param_1 * 0xe78] = (&DAT_0069f970)[param_1 * 0xe78];
        }
    }
    --(&DAT_0069eb52)[param_1 * 0xe78];
    if ((&DAT_0069eb52)[param_1 * 0xe78] == 0) {
        if ((&DAT_0069eb3b)[param_1 * 0xe78] == 1) {
            FUN_004de2e0(param_1, 0, 8, 0, (&DAT_0069eb50)[param_1 * 0xe78], 0xffffffff);
            if ((DAT_006adb1e != 9) || (DAT_0069eb24 + 1 < (int)(unsigned int)(&DAT_0069cf0c)[0])) {
                FUN_004c3c40(0x24, param_1, 1, 0xffffffff);
            }
            (&DAT_0069eb50)[param_1 * 0xe78] = 5;
        }
        else if ((&DAT_0069eb3b)[param_1 * 0xe78] == 0) {
            (&DAT_0069eb50)[param_1 * 0xe78] =
                (char)((int)(unsigned int)(unsigned char)(&DAT_0069f2a3)[param_1 * 0xe78] >> 1);
            (&DAT_0069eb51)[param_1 * 0xe78] = 0x10;
            (&DAT_0069eb52)[param_1 * 0xe78] = (&DAT_0069eb51)[param_1 * 0xe78];
        }
    }
}
