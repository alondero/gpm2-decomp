// MATCH: exact
// Oracle function at virtual address 0x00446130.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb31;
extern unsigned int DAT_006be738;
extern unsigned char DAT_006dace0;
extern int DAT_006dc704;
extern unsigned short DAT_006dc7e0;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern unsigned char DAT_007172e0;
extern unsigned char DAT_007172e4;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern char s_compicon_edy_007172d0[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00407550(void);
int FUN_0040d760(void);
int FUN_004462c0(void);
int FUN_004463c0(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_0046f600(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);

void FUN_00446130(void)
{
    int iVar1;
    int iVar2;

    DAT_006dc7e0 = 0;
    FUN_00403340(s_compicon_edy_007172d0, DAT_006f7344, 0xa000);
    FUN_0040d760();
    DAT_006dc704 = DAT_006be738;
    FUN_0044e0e0(FUN_004462c0, FUN_004463c0, FUN_00407550);
    FUN_0044e240(3, &DAT_007172e0, 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
    FUN_0044e240(3, &DAT_007172e4, 500, 0x199, 2, 0x401b, 1, 9, 0);
    FUN_0046f600(0x1c, 0x68, 0x9c, 0x7b, 0, 9, &DAT_0069e0f0 + (unsigned int)DAT_0069eb30 * 0x14, 8);
    FUN_0046f600(0xa6, 0x68, 299, 0x7b, 0, 0x11, (&PTR_s_Flavio_Briatore_0071d168)[DAT_0069eb31], 8);
    LoadStringA(DAT_006f7348, 0x125f, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_0044e240(3, iVar1, 0xa6, 0x8c, 3, 0x6c, 8, 0, 0);
    LoadStringA(DAT_006f7348, 0x1260, &DAT_006dace0, 0xff);
    iVar2 = (int)&DAT_006dace0;
    FUN_0044e240(3, iVar2, 0x1c, 0x8c, 4, 0x73, 1, 0, 0);
    FUN_0044ead0(0);
}
