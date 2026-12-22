// MATCH: exact
// Oracle function at virtual address 0x0046a170.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern unsigned int page_choice_1;
extern int page_choice_2;
extern int page_button_pictures;
extern int large_buttons;
extern char s_arrows_edy_00717bdc[];
extern char s_carset_edy_00717ba8[];
extern char s_intmini_edy_00717bc4[];
extern char s_plusneg_edy_00717bd0[];
extern char s_windtunn_edy_00717bb4[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int show_car_setup_page(void);
int next_running_seat(unsigned int team, int seat);

void load_car_setup_page(void)
{
    if (page_context == 5) {
        page_choice_2 = next_running_seat(page_choice_1, page_choice_2);
    }
    else if (page_context == 7) {
    }
    else {
        page_choice_2 = 0;
    }
    load_file(s_carset_edy_00717ba8, page_button_pictures, 0x9060);
    load_file(s_windtunn_edy_00717bb4, page_button_pictures + 0x7bc0, 0x14a0);
    load_file(s_intmini_edy_00717bc4, large_buttons + 0x7bc0, 300);
    load_file(s_plusneg_edy_00717bd0, large_buttons + 0x9060, 0x300);
    load_file(s_arrows_edy_00717bdc, page_button_pictures + 0x9060, 0x5a0);
    show_car_setup_page();
}
