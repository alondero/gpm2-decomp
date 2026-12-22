// MATCH: exact
// Oracle function at virtual address 0x00461900.

extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned char DAT_00717a70;
extern unsigned char DAT_00717a74;
extern unsigned char DAT_00717a78;
extern unsigned char DAT_00717a7c;
extern unsigned char DAT_00717a80;
extern unsigned char DAT_00717a84;
extern unsigned char DAT_00717a88;
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e980(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_0044ead0(unsigned int param_1);
int FUN_004508b0(void);
int FUN_00461b80(void);
int FUN_00462210(void);
int FUN_004e06a0(int param_1);

void FUN_00461900(void)
{
    struct frame {
        int local_60;
        int local_5c;
        int xbase;
        int ypos;
        int local_50 [19];
    } f;

    f.local_60 = 0;
    f.local_50[0x12] = DAT_0069c994;
    f.local_50[0] = 0x31;
    f.local_50[1] = 0x71;
    f.local_50[2] = 0x32;
    f.local_50[3] = 0x77;
    f.local_50[4] = 0x33;
    f.local_50[5] = 0x65;
    f.local_50[6] = 0x34;
    f.local_50[7] = 0x72;
    f.local_50[8] = 0x35;
    f.local_50[9] = 0x74;
    f.local_50[10] = 0x36;
    f.local_50[0xb] = 0x79;
    f.local_50[0xc] = 0x37;
    f.local_50[0xd] = 0x75;
    f.local_50[0xe] = 0x38;
    f.local_50[0xf] = 0x69;
    f.local_50[0x10] = 0x39;
    f.local_50[0x11] = 0x6f;
    FUN_0044e0e0((void *)FUN_00461b80, (void *)FUN_00462210, (void *)FUN_0040bd00);
    FUN_0044e240(0, &DAT_00717a70, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    if (DAT_0069c994 == 0) {
        FUN_0044e240(0, &DAT_00717a74, 500, 0x199, 2, 0x4027, 1, 9, 0);
    }
    else {
        FUN_0044e240(0, &DAT_00717a78, 500, 0x199, 2, 0x4025, 1, 7, 0);
    }
    FUN_0044e240(0, &DAT_00717a7c, 0xf3, 0x50, 0, 0x3d, 0, 0, 8);
    FUN_0044e240(0, &DAT_00717a80, 0xdf, 0x50, 0, 0x2d, 0, 0, 0x10);
    for (f.local_5c = 0; f.local_5c < DAT_0069c998; f.local_5c = f.local_5c + 1, f.local_50[0x12] = f.local_50[0x12] + 1) {
        if ((((f.local_50[0x12] != 8) && (f.local_50[0x12] != 9)) && (f.local_50[0x12] != 10)) &&
            (f.local_50[0x12] != 0x10)) {
            f.xbase = 0x32;
            f.ypos = f.local_60 * 0x14 + 0x91;
            FUN_0044e240(f.local_5c, &DAT_00717a84, f.xbase + 0xdc, f.ypos - 3, 0, f.local_50[f.local_60 * 2], 0, 0, 8);
            FUN_0044e240(f.local_5c, &DAT_00717a88, f.xbase + 0xc8, f.ypos - 3, 0, f.local_50[f.local_60 * 2 + 1], 0, 0, 0x10);
            FUN_0044e980(f.local_5c, f.xbase + 0x46, f.ypos - 2, 0x82, 0x10);
            f.local_60 = f.local_60 + 1;
        }
    }
    FUN_004508b0();
    FUN_0044ead0(0);
    FUN_004e06a0(0x29);
}
