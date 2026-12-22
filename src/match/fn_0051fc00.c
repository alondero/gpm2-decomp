// MATCH: exact
// Oracle function at virtual address 0x0051fc00.

extern unsigned char DAT_0066d19c;
extern unsigned char DAT_0066d19d;
extern unsigned short DAT_0066d19e;
extern unsigned char DAT_0066d3e0;
extern unsigned char DAT_0066d3e2;
extern unsigned char DAT_0066d3e4;
extern unsigned char DAT_0066d3e6;
extern unsigned char DAT_0066d3e8;
extern char DAT_006adb8b;
extern unsigned char DAT_006ba645;
extern unsigned char DAT_0071c2e0;
int FUN_00407550(void);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_004b3530(int param_1);
int FUN_0051fe30(void);
int FUN_00520420(void);
int rand();

void FUN_0051fc00(void)
{
    struct frame {
        unsigned int hour_carry;
        int loop;
        unsigned int local_18;
        unsigned int local_14;
        unsigned int local_10;
        int local_c;
        unsigned int local_8;
    } f;

    f.loop = 0;
    f.hour_carry = 0;
    DAT_006ba645 = 0;
    f.local_18 = (unsigned int)DAT_0066d19c;
    f.local_8 = (unsigned int)DAT_0066d19d;
    f.local_10 = (unsigned int)DAT_0066d19e;
    for (; f.loop < 4; f.loop = f.loop + 1) {
        if (*(unsigned short *)(&DAT_0066d3e4 + f.loop * 10) == 9999) {
            f.local_10 = f.local_10 + (rand() * 2000) / 0x7fff;
            while ((int)f.local_10 >= 1000) {
                f.local_10 = f.local_10 - 1000;
                f.local_8 = f.local_8 + 1;
                if (f.local_8 == 0x3c) {
                    f.local_8 = 0;
                    f.local_18 = f.local_18 + 1;
                    if (f.local_18 == 0x3c) {
                        f.local_18 = 0;
                        f.hour_carry = f.hour_carry + 1;
                    }
                }
            }
            if ((rand() * 10) / 0x7fff == 0) {
                f.local_8 = f.local_8 - 1;
            }
            *(short *)(&DAT_0066d3e4 + f.loop * 10) = (short)f.local_18;
            *(short *)(&DAT_0066d3e6 + f.loop * 10) = (short)f.local_8;
            *(short *)(&DAT_0066d3e8 + f.loop * 10) = (short)f.local_10;
            f.local_14 = (unsigned int)((rand() << 2) / 0x7fff == 0);
            f.local_c = FUN_004417d0((&DAT_0066d3e0)[f.loop * 10], f.local_14) - 1;
            if ((&DAT_006adb8b)[f.local_c * 0xae] != 0) {
                f.local_c = FUN_004417d0((&DAT_0066d3e0)[f.loop * 10], 1 - f.local_14) - 1;
            }
            (&DAT_0066d3e2)[f.loop * 10] = (unsigned char)f.local_c;
        }
    }
    FUN_004b3530(0x22, 0);
    FUN_0044e0e0((void *)FUN_0051fe30, (void *)FUN_00520420, (void *)FUN_00407550);
    FUN_0044e240(0, &DAT_0071c2e0, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    FUN_0044ead0(0);
}
