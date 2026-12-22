// MATCH: exact
// Oracle function at virtual address 0x004f0f90.

extern short DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_0069c99c;
extern short DAT_006dc7e0;
extern char DAT_006e8b10;
extern char DAT_0071b2b4;
int FUN_00407550(void);
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_004e06a0(int param_1);
int FUN_004f1110(void);
int FUN_004f17c0(void);
int rand();

void FUN_004f0f90(void)
{
    DAT_0069c994 = (int)DAT_006dc7e0;
    if (DAT_00645d02 == 10) {
        FUN_0044e0e0(FUN_004f1110, FUN_004f17c0, FUN_00407550);
    }
    else {
        FUN_0044e0e0(FUN_004f1110, FUN_004f17c0, FUN_0040bd00);
    }
    FUN_0044e240(0, &DAT_0071b2b4, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    FUN_0044e240(0, &DAT_006e8b10, 0x1c, 0x57, 5, 0, 0, 0, 0);
    FUN_0044e240(1, &DAT_006e8b10 + 36, 0x1c, 0x7f, 5, 0, 0, 0, 0);
    FUN_0044e240(2, &DAT_006e8b10 + 72, 0x1c, 0xa7, 5, 0, 0, 0, 0);
    FUN_0044e240(3, &DAT_006e8b10 + 108, 0x1c, 0xcf, 5, 0, 0, 0, 0);
    FUN_0044e240(4, &DAT_006e8b10 + 144, 0x1c, 0xf7, 5, 0, 0, 0, 0);
    if (DAT_00645d02 == 10) {
        FUN_00450010(0);
    }
    else {
        FUN_004508b0();
    }
    DAT_0069c99c = (rand() * 5) / 0x7fff;
    FUN_0044ead0(0);
    FUN_004e06a0(0x1f);
}
