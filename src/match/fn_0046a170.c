// MATCH: exact
// Oracle function at virtual address 0x0046a170.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern unsigned int page_choice_1;
extern int page_choice_2;
extern int page_button_pictures;
extern int DAT_006f7378;
extern char s_arrows_edy_00717bdc[];
extern char s_carset_edy_00717ba8[];
extern char s_intmini_edy_00717bc4[];
extern char s_plusneg_edy_00717bd0[];
extern char s_windtunn_edy_00717bb4[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_0046a260(void);
int FUN_0050bbd0(unsigned int param_1, int param_2);

void FUN_0046a170(void)
{
    if (DAT_00645d02 == 5) {
        page_choice_2 = FUN_0050bbd0(page_choice_1, page_choice_2);
    }
    else if (DAT_00645d02 == 7) {
    }
    else {
        page_choice_2 = 0;
    }
    load_file(s_carset_edy_00717ba8, page_button_pictures, 0x9060);
    load_file(s_windtunn_edy_00717bb4, page_button_pictures + 0x7bc0, 0x14a0);
    load_file(s_intmini_edy_00717bc4, DAT_006f7378 + 0x7bc0, 300);
    load_file(s_plusneg_edy_00717bd0, DAT_006f7378 + 0x9060, 0x300);
    load_file(s_arrows_edy_00717bdc, page_button_pictures + 0x9060, 0x5a0);
    FUN_0046a260();
}
