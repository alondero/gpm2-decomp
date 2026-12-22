// MATCH: exact
// Oracle function at virtual address 0x00473290.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned short DAT_006b4754;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006dc704;
extern int DAT_006e8ed0;
extern int DAT_006f7348;
extern unsigned char DAT_00717d9c;
extern char s_okadvice_edy_00717d8c[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_004508b0(void);
int FUN_004733b0(void);
int FUN_00473e40(void);
int FUN_004e06a0(int param_1);

void FUN_00473290(void)
{
    char *pp;
    char *mm;

    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_okadvice_edy_00717d8c, DAT_006dc704, 0x2940);
    FUN_0044e0e0(FUN_004733b0, FUN_00473e40, FUN_0040bd00);
    FUN_0044e240(0, &DAT_00717d9c, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    LoadStringA(DAT_006f7348, 0x17c1, &DAT_006dace0, 0xff);
    pp = &DAT_006dace0;
    FUN_0044e240(0x14, pp, 0x9c, 0xf1, 3, 0x72, 1, 0, 0);
    LoadStringA(DAT_006f7348, 0x17c2, &DAT_006dace0, 0xff);
    mm = &DAT_006dace0;
    FUN_0044e240(0, mm, 0x2b, 0xf1, 3, 0x62, 1, 0, 0);
    FUN_004508b0();
    FUN_0044ead0(0);
    if ((DAT_006b4754 & 8) != 0) {
        FUN_004e06a0(0x15);
    }
}
