// MATCH: exact
// Oracle function at virtual address 0x00453530.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_0069c874;
extern unsigned char DAT_0069def6;
extern unsigned char DAT_0069defd;
extern unsigned char DAT_006b60d0;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006e8b04;
extern int DAT_006f7348;
extern unsigned char DAT_00717674;
extern unsigned char DAT_00717678;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
char * FUN_00477ad0(char *param_1, char *param_2);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();

void FUN_00453530(void)
{
    int iVar1;
    int local_e8;
    unsigned int uVar1;
    int ff;
    int cc;
    int ss;
    int cccc;
    char local_e4 [132];
    unsigned char local_60 [92];

    uVar1 = 0;
    LoadStringA(DAT_006f7348, 0x2222, &DAT_006dace0, 0xff);
    cccc = (int)&DAT_006dace0;
    sprintf(local_e4, cccc, FUN_00477ad0(&DAT_006b60d0 + (char)(&DAT_0069defd)[DAT_006e8b04 * 0x20] * 0x14, local_60));
    FUN_00406de0(local_e4, 0x14, 0x1e, 0, 100);
    if (*(int *)(&DAT_0069def6 + DAT_006e8b04 * 0x20) == 0) {
        LoadStringA(DAT_006f7348, 0x2223, &DAT_006dace0, 0xff);
        iVar1 = (int)&DAT_006dace0;
        FUN_00406de0(iVar1, 0x14, 0x3c, 0, 0xdc);
    }
    else {
        LoadStringA(DAT_006f7348, 0x2224, &DAT_006dace0, 0xff);
        ff = (int)&DAT_006dace0;
        FUN_00406de0(ff, 0x14, 0x3c, 0, 0xdc);
        LoadStringA(DAT_006f7348, 0x2225, &DAT_006dace0, 0xff);
        ss = (int)&DAT_006dace0;
        sprintf(local_e4, ss, (unsigned int)DAT_0069c874);
        local_e8 = FUN_00406de0(local_e4, 0x14, 0x4b, 0, 0xdc);
        DAT_006dd4f8 = 0xb;
        local_e8 = FUN_004a61e0(&DAT_00717674, *(unsigned int *)(&DAT_0069def6 + DAT_006e8b04 * 0x20), local_e8,
            DAT_006be744 + 0x4b, 0);
        FUN_00406de0(&DAT_00717678, local_e8, 0x4b, 0, 0xdc);
        LoadStringA(DAT_006f7348, 0x2226, &DAT_006dace0, 0xff);
        cc = (int)&DAT_006dace0;
        FUN_00406de0(cc, 0x14, 0x6e, 0, 0xdc);
    }
}
