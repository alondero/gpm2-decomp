// MATCH: exact
// Oracle function at virtual address 0x004ef440.

extern short DAT_00645d02;
extern int DAT_0069c994;
extern unsigned short DAT_006b4754;
extern char DAT_006be750;
extern short DAT_006dc7e0;
extern char DAT_0071b298;
int FUN_00407550(void);
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_004e06a0(int param_1);
int FUN_004ef570(void);
int FUN_004efa60(void);

void FUN_004ef440(void)
{
    int local_8;

    DAT_0069c994 = (int)DAT_006dc7e0;
    if (DAT_00645d02 == 10) {
        FUN_0044e0e0(FUN_004ef570, FUN_004efa60, FUN_00407550);
    }
    else {
        FUN_0044e0e0(FUN_004ef570, FUN_004efa60, FUN_0040bd00);
    }
    FUN_0044e240(0, &DAT_0071b298, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
        FUN_0044e240(local_8, &DAT_006be750 + local_8 * 0x24, 0x1c, local_8 * 0x26 + 0x58, 5, 0, 0, 0, 0);
    }
    if (DAT_00645d02 == 10) {
        FUN_00450010(0);
    }
    else {
        FUN_004508b0();
    }
    FUN_0044ead0(0);
    if ((DAT_006b4754 & 8) != 0) {
        FUN_004e06a0(0x1a);
    }
}
