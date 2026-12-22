// MATCH: exact
// Oracle function at virtual address 0x004de790.

extern unsigned char DAT_005c9488;
extern unsigned char DAT_005c9489;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0071a8c0;
extern unsigned char DAT_0071a8c4;
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_004de820(void);
int FUN_004de850(void);

void FUN_004de790(unsigned char param_1, unsigned int param_2)
{
    DAT_005c9489 = param_1;
    DAT_005c9488 = (unsigned char)param_2;
    DAT_0069c99c = param_2;
    FUN_0044e0e0(FUN_004de820, FUN_004de850, FUN_0040bd00);
    FUN_0044e240(1, &DAT_0071a8c0, 0x23a, 0x167, 0, 0x402e, 0, 7, 0);
    FUN_0044e240(2, &DAT_0071a8c4, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    FUN_0044ead0(0);
}
