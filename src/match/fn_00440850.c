// MATCH: exact
// Oracle function at virtual address 0x00440850.

extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069d241;
extern unsigned char DAT_0069d250;
extern unsigned char DAT_0069df01;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006ac4e1;
extern unsigned char DAT_006ac4f0;
extern unsigned char DAT_006ad151;
extern unsigned char DAT_006ad160;
extern unsigned char DAT_006b3d31;
extern unsigned char DAT_006b3d40;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e57a4;
extern unsigned int DAT_006e57ac;
extern unsigned int DAT_006e8eec;
extern unsigned char *PTR_s_Fair_0071cd30;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00440850(int param_1, int param_2)
{
    struct {
        int height;
        int iVar1;
        unsigned char *local_c;
        unsigned char *local_8;
    } s;

    s.height = 0x14;
    switch(DAT_0069c998) {
    case 1:
        s.local_8 = &DAT_0069e0f0 +
            (unsigned int)(unsigned char)(&DAT_0069eb30)[(char)(&DAT_006b3d31)[param_1 * 0x4c] * 0xe78] * 0x14;
        s.local_c = (&PTR_s_Fair_0071cd30)[(char)(&DAT_006b3d40)[param_1 * 0x4c]];
        break;
    case 2:
        s.local_8 = &DAT_0069e0f0 +
            (unsigned int)(unsigned char)(&DAT_0069eb30)[(char)(&DAT_006ac4e1)[param_1 * 0x4c] * 0xe78] * 0x14;
        s.local_c = (&PTR_s_Fair_0071cd30)[(char)(&DAT_006ac4f0)[param_1 * 0x4c]];
        break;
    case 3:
        s.local_8 = &DAT_0069e0f0 +
            (unsigned int)(unsigned char)(&DAT_0069eb30)[(char)(&DAT_006ad151)[param_1 * 0x4c] * 0xe78] * 0x14;
        s.local_c = (&PTR_s_Fair_0071cd30)[(char)(&DAT_006ad160)[param_1 * 0x4c]];
        break;
    case 4:
        s.local_8 = &DAT_0069e0f0 +
            (unsigned int)(unsigned char)(&DAT_0069eb30)[(char)(&DAT_0069d241)[param_1 * 0x4e] * 0xe78] * 0x14;
        s.local_c = (&PTR_s_Fair_0071cd30)[(char)(&DAT_0069d250)[param_1 * 0x4e]];
        break;
    case 5:
        s.local_c = (&PTR_s_Fair_0071cd30)[(char)(&DAT_0069df01)[param_1 * 0x20]];
        break;
    }
    DAT_006dd4f8 = 0xb;
    s.iVar1 = s.height * param_1 + 0x4f;
    if (DAT_0069c998 != 5) {
        FUN_004039a0(s.local_8, DAT_006e8eec + 200, s.iVar1, 0);
        FUN_004039a0(s.local_c, 0x15d, s.iVar1, 0);
    }
    else {
        FUN_004039a0(s.local_c, 0x1c1, s.iVar1, 0);
    }
    FUN_00405530(DAT_006e57a4, s.iVar1 + 0x10, DAT_006e57ac, s.iVar1 + 0x10, 0xe);
    if (param_2 != 0) {
        FUN_0044d6a0(0x15d, s.iVar1, 200, s.height);
    }
}
