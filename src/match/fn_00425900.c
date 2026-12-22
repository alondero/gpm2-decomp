// MATCH: exact
// Oracle function at virtual address 0x00425900.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_006b7584;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8ed0;
extern unsigned char DAT_00705cf0;
extern unsigned char DAT_00715f24;
extern unsigned char DAT_00715f28;
extern char s_handfont_edy_00715f04[];
extern char s_lettbutt_edy_00715f14[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00407550(void);
int FUN_004259c0(void);
int FUN_00426a70(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);

void FUN_00425900(int param_1)
{
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_handfont_edy_00715f04, &DAT_00705cf0, 0xe000);
    FUN_00403340(s_lettbutt_edy_00715f14, DAT_006dc704, 0x6000);
    DAT_006b7584 = param_1;
    FUN_0044e0e0(FUN_004259c0, FUN_00426a70, FUN_00407550);
    FUN_0044e240(0, &DAT_00715f24, 0x23a, 0x199, 2, 0x400d, 1, 3, 0);
    if (param_1 == 10) {
        FUN_0044e240(0, &DAT_00715f28, 500, 0x199, 2, 0x72, 1, 1, 0);
    }
    FUN_0044ead0(0);
}
