// MATCH: exact
// Oracle function at virtual address 0x0046a170.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern unsigned int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_006e8ed0;
extern int DAT_006f7378;
extern char s_arrows_edy_00717bdc[];
extern char s_carset_edy_00717ba8[];
extern char s_intmini_edy_00717bc4[];
extern char s_plusneg_edy_00717bd0[];
extern char s_windtunn_edy_00717bb4[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_0046a260(void);
int FUN_0050bbd0(unsigned int param_1, int param_2);

void FUN_0046a170(void)
{
    if (DAT_00645d02 == 5) {
        DAT_0069c998 = FUN_0050bbd0(DAT_0069c994, DAT_0069c998);
    }
    else if (DAT_00645d02 == 7) {
    }
    else {
        DAT_0069c998 = 0;
    }
    FUN_00403340(s_carset_edy_00717ba8, DAT_006e8ed0, 0x9060);
    FUN_00403340(s_windtunn_edy_00717bb4, DAT_006e8ed0 + 0x7bc0, 0x14a0);
    FUN_00403340(s_intmini_edy_00717bc4, DAT_006f7378 + 0x7bc0, 300);
    FUN_00403340(s_plusneg_edy_00717bd0, DAT_006f7378 + 0x9060, 0x300);
    FUN_00403340(s_arrows_edy_00717bdc, DAT_006e8ed0 + 0x9060, 0x5a0);
    FUN_0046a260();
}
