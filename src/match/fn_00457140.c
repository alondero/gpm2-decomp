// MATCH: exact
// Oracle function at virtual address 0x00457140.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern int DAT_006f7378;
extern char s_des_ad_edy_00717828[];
extern char s_engine_edy_00717868[];
extern char s_extext_edy_0071785c[];
extern char s_general_edy_00717874[];
extern char s_newparts_edy_00717880[];
extern char s_plusneg_edy_00717850[];
extern char s_thermom_edy_00717844[];
extern char s_windtunn_edy_00717834[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
unsigned int FUN_00403460(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int FUN_00453a20(void);
int FUN_004572b0(void);
int FUN_0050bbd0(unsigned int param_1, int param_2);

void FUN_00457140(void)
{
    if (DAT_00645d02 == 5) {
        DAT_0069c998 = FUN_0050bbd0(DAT_0069c994, DAT_0069c998);
    }
    else if (DAT_00645d02 == 7) {
    }
    else {
        DAT_0069c998 = 0;
    }
    FUN_00403340(s_des_ad_edy_00717828, DAT_006f7378 + 0x3de0, 0x14a0);
    FUN_00403340(s_windtunn_edy_00717834, DAT_006e8ed0 + 0xce40, 0x14a0);
    FUN_00403340(s_thermom_edy_00717844, DAT_006e8ed0 + 0xe2e0, 0xa00);
    FUN_00403340(s_plusneg_edy_00717850, DAT_006f7378 + 0x9060, 0x300);
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_extext_edy_0071785c, DAT_006f7378 + 0x5280, 0x2940);
    if (DAT_00645d02 == 6) {
        FUN_00403340(s_engine_edy_00717868, DAT_006f7378 + 0x6720, 0x2940);
        FUN_00403460(s_general_edy_00717874, DAT_006f7378 + 0x6720, 0x14a0, 4);
    }
    else {
        FUN_00403340(s_newparts_edy_00717880, DAT_006f7378 + 0x7bc0, 0x14a0);
    }
    FUN_00453a20();
    FUN_004572b0();
}
