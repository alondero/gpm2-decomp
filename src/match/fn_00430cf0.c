// MATCH: exact
// Oracle function at virtual address 0x00430cf0.

extern unsigned char DAT_0069eb6d;
extern unsigned char DAT_0069ebcc;
extern unsigned char DAT_0069ebdf;
extern unsigned char DAT_0069ebf2;
extern unsigned char DAT_0069ed1e;
extern unsigned char DAT_0069f2b2;
extern unsigned char DAT_0069f2b3;
extern unsigned char DAT_0069f2b4;
extern unsigned char DAT_0069f624;
extern unsigned char DAT_0069f626;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_00715f80;
int FUN_00430f10(void);
int FUN_00474f00(unsigned int param_1);
unsigned char * FUN_004c9950(int param_1, int param_2);
int memset();

void FUN_00430cf0(void)
{
    int local_c;
    int local_8;

    for (local_8 = 0; local_8 < 0xe; local_8 = local_8 + 1) {
        *(unsigned short *)(&DAT_0069f626 + local_8 * 0xe78) = 0;
        *(unsigned short *)(&DAT_0069f624 + local_8 * 0xe78) = 0;
        (&DAT_0069ed1e)[local_8 * 0xe78] = 0;
        for (local_c = 0; local_c < 0x13; local_c = local_c + 1) {
            (&DAT_0069ebcc)[local_8 * 0xe78 + local_c] = 0;
            (&DAT_0069ebf2)[local_8 * 0xe78 + local_c] = 0;
            if ((&DAT_0069eb6d)[local_8 * 0xe78 + local_c + 0] == (&DAT_0069ebdf)[local_8 * 0xe78 + local_c]) {
                if ((&DAT_00715f80)[local_c] - 1 == FUN_004c9950(local_8, local_c)) {
                }
                else {
                    (&DAT_0069eb6d)[local_8 * 0xe78 + local_c] = 0;
                }
            }
        }
        FUN_00474f00(local_8);
        (&DAT_0069f2b2)[local_8 * 0xe78] = 0;
        (&DAT_0069f2b3)[local_8 * 0xe78] = 0;
        (&DAT_0069f2b4)[local_8 * 0xe78] = 0;
    }
    FUN_00430f10();
    for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
        memset(&DAT_006adb20 + local_8 * 0xae + 0x3c, -1, 0x11);
    }
}
