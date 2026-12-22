// MATCH: exact
// Oracle function at virtual address 0x004f9f40.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char DAT_0069ec0d;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned int DAT_006f7348;
extern int DAT_0071760c;
extern char DAT_0071b59c;
extern char DAT_0071b5a0;
extern char DAT_0071b5a4;
extern char DAT_0071b5a8;
extern char DAT_0071b5ac;
extern char DAT_0071b5b0;
extern char DAT_0071b5b4;
extern char DAT_0071b5b8;
extern char DAT_0071b5bc;
extern char DAT_0071b5c0;
extern char DAT_0071b5c4;
extern char DAT_0071b5c8;
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);
int FUN_0046f600(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int FUN_004fa1c0(void);
int FUN_004fa210(void);
int FUN_004fa5e0(void);
int sprintf();

void FUN_004f9f40(void)
{
    int iVar1;

    char local_18 [20];

    FUN_0044e0e0(FUN_004fa210, FUN_004fa5e0, FUN_004fa1c0);
    FUN_0044e240(0, &DAT_0071b59c, 0x23a, 0xd1, 0, 0x69, 0, 7, 0);
    FUN_0044e240(0, &DAT_0071b5a0, 0x23a, 0x103, 0, 0x65, 0, 9, 0);
    FUN_0044e240(0, &DAT_0071b5a4, 0x23a, 0x135, 0, 0x61, 0, 0xb, 0);
    FUN_0044e240(0, &DAT_0071b5a8, 0x23a, 0x167, 0, 99, 0, 0x11, 0);
    FUN_00450010(DAT_0071760c - 2);
    FUN_00450010(DAT_0071760c - 3);
    FUN_00450010(DAT_0071760c - 4);
    FUN_0044e240(0, &DAT_0071b5ac, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    FUN_0044e240(0, &DAT_0071b5b0, 500, 0x199, 0, 0x72, 0, 5, 0);
    FUN_0044e240(0, &DAT_0071b5b4, 0x1ae, 0x199, 0, 0x73, 0, 0x13, 0);
    LoadStringA(DAT_006f7348, 0x1c93, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_0044e240(0, iVar1, 0x113, 0x90, 2, 100, 1, 0, 0);
    sprintf(local_18, &DAT_0071b5b8, (unsigned int)(unsigned char)(&DAT_0069ec0d)[DAT_006dc7e0 * 0xe78]);
    FUN_0046f600(0x83, 100, 0xab, 0x78, 0, 3, local_18, 0);
    FUN_0044e240(0, &DAT_0071b5bc, 0xc0, 100, 2, 0, 0, 0, 8);
    FUN_0044e240(0, &DAT_0071b5c0, 0xac, 100, 2, 0, 0, 0, 0x10);
    FUN_0044e240(0, &DAT_0071b5c4, 0x82, 0x80, 2, 0, 0, 0, 0x20);
    FUN_0044e240(0, &DAT_0071b5c8, 0x82, 0x96, 2, 0, 0, 0, 0x20);
    FUN_0044ead0(0);
}
