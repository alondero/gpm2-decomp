// MATCH: exact
// Oracle function at virtual address 0x00475730.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8ed0;
extern unsigned int DAT_006f7344;
extern char s_des_ad_edy_00717dfc[];
extern char s_flasks_edy_00717e08[];
extern char s_general_edy_00717de0[];
extern char s_mecheads_edy_00717dec[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);

void FUN_00475730(void)
{
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_general_edy_00717de0, DAT_006e8ed0, 0x9060);
    FUN_00403340(s_mecheads_edy_00717dec, DAT_006e8ed0 + 0x9060, 0x3de0);
    FUN_00403340(s_des_ad_edy_00717dfc, DAT_006e8ed0 + 0xce40, 0x14a0);
    FUN_00403340(s_flasks_edy_00717e08, DAT_006f7344, 0xa00);
}
