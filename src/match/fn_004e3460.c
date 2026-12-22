// MATCH: exact
// Oracle function at virtual address 0x004e3460.

extern int DAT_0069c994;
extern short DAT_006dc7e0;
extern char DAT_0071aaa0;
extern char DAT_0071aaa4;
extern char DAT_0071aaa8;
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_004508b0(void);
int FUN_004e3510(void);
int FUN_004e46f0(void);

void FUN_004e3460(void)
{
    DAT_0069c994 = (int)DAT_006dc7e0;
    FUN_0044e0e0(FUN_004e3510, FUN_004e46f0, FUN_0040bd00);
    FUN_0044e240(0, &DAT_0071aaa0, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    FUN_0044e240(0, &DAT_0071aaa4, 500, 0x199, 0, 0x4027, 0, 5, 0);
    FUN_0044e240(0, &DAT_0071aaa8, 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
    FUN_004508b0();
    FUN_0044ead0(0);
}
