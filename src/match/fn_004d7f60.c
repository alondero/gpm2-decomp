// MATCH: exact
// Oracle function at virtual address 0x004d7f60.

extern char DAT_005c80e0;
extern unsigned int DAT_0069c998;
extern int DAT_0069c99c;
extern short DAT_006dc7e0;
extern int DAT_0071760c;
extern char DAT_0071a878;
extern char DAT_0071a87c;
extern char DAT_0071a880;
extern char DAT_0071a884;
extern char DAT_0071a888;
int FUN_00407550(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_00450010(int param_1);
int FUN_004c3df0(void);
int FUN_004d7af0(void);
int FUN_004d8130(int param_1, int param_2, unsigned int param_3);
int FUN_004d81c0(void);

void FUN_004d7f60(void)
{
    if (*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) >= 1) {
        DAT_0069c998 = (int)*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) | DAT_0069c99c << 8;
        FUN_0044e0e0(FUN_004d7af0, FUN_004d81c0, FUN_00407550);
        FUN_0044e240(1, &DAT_0071a878, 500, 0x199, 0, 0x4027, 0, 5, 0);
        FUN_0044e240(2, &DAT_0071a87c, 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
        if (*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) < 2) {
            FUN_00450010(DAT_0071760c - 1);
            FUN_00450010(DAT_0071760c - 2);
        }
        else {
            if (DAT_0069c99c <= 0) {
                FUN_0044fe20(2, 0);
            }
            if (*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) - 1 <= DAT_0069c99c) {
                FUN_0044fe20(1, 0);
            }
        }
        FUN_0044e240(3, &DAT_0071a880, 0x23a, 0x135, 0, 0x20, 0, 0xf, 0);
        FUN_004d8130((int)DAT_006dc7e0, DAT_0069c99c, DAT_0071760c - 1);
        FUN_0044e240(1, &DAT_0071a884, 0x23a, 0x167, 0, 0x402e, 0, 7, 0);
        FUN_0044e240(2, &DAT_0071a888, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
        FUN_0044ead0(0);
    }
    else {
        FUN_004c3df0();
    }
}
