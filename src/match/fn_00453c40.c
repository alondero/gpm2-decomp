// MATCH: exact
// Oracle function at virtual address 0x00453c40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern unsigned int page_choice_1;
extern int page_choice_2;
extern int control_pictures;
extern int page_button_pictures;
extern int large_buttons;
extern char s_eng_ad_edy_00717740[];
extern char s_engine_edy_00717758[];
extern char s_extext_edy_0071774c[];
extern char s_general_edy_00717764[];
extern char s_newparts_edy_00717770[];
extern char s_plusneg_edy_00717734[];
extern char s_thermom_edy_00717728[];
extern char s_windtunn_edy_00717718[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int load_internal_part_pictures(void);
int show_internals_page(void);
int next_running_seat(unsigned int team, int seat);

void load_internals_page(void)
{
    load_file(s_windtunn_edy_00717718, page_button_pictures + 0xce40, 0x14a0);
    load_file(s_thermom_edy_00717728, page_button_pictures + 0xe2e0, 0xa00);
    load_file(s_plusneg_edy_00717734, large_buttons + 0x9060, 0x300);
    control_pictures = page_button_pictures;
    if (page_context == 5) {
        page_choice_2 = next_running_seat(page_choice_1, page_choice_2);
    }
    else if (page_context == 7) {
    }
    else {
        page_choice_2 = 0;
    }
    load_file(s_eng_ad_edy_00717740, control_pictures + 0xb9a0, 0x14a0);
    load_file(s_extext_edy_0071774c, large_buttons + 0x3de0, 0x2940);
    if (page_context == 6) {
        load_file(s_engine_edy_00717758, large_buttons + 0x5280, 0x2940);
        load_file_block(s_general_edy_00717764, large_buttons + 0x5280, 0x14a0, 4);
    }
    else {
        load_file(s_newparts_edy_00717770, large_buttons + 0x6720, 0x14a0);
    }
    load_internal_part_pictures();
    show_internals_page();
}
