// MATCH: exact
// Oracle function at virtual address 0x00457140.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern int control_pictures;
extern int page_button_pictures;
extern int DAT_006f7378;
extern char s_des_ad_edy_00717828[];
extern char s_engine_edy_00717868[];
extern char s_extext_edy_0071785c[];
extern char s_general_edy_00717874[];
extern char s_newparts_edy_00717880[];
extern char s_plusneg_edy_00717850[];
extern char s_thermom_edy_00717844[];
extern char s_windtunn_edy_00717834[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
unsigned int load_file_block(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int FUN_00453a20(void);
int show_externals_page(void);
int next_running_seat(unsigned int param_1, int param_2);

void load_externals_page(void)
{
    if (page_context == 5) {
        page_choice_2 = next_running_seat(page_choice_1, page_choice_2);
    }
    else if (page_context == 7) {
    }
    else {
        page_choice_2 = 0;
    }
    load_file(s_des_ad_edy_00717828, DAT_006f7378 + 0x3de0, 0x14a0);
    load_file(s_windtunn_edy_00717834, page_button_pictures + 0xce40, 0x14a0);
    load_file(s_thermom_edy_00717844, page_button_pictures + 0xe2e0, 0xa00);
    load_file(s_plusneg_edy_00717850, DAT_006f7378 + 0x9060, 0x300);
    control_pictures = page_button_pictures;
    load_file(s_extext_edy_0071785c, DAT_006f7378 + 0x5280, 0x2940);
    if (page_context == 6) {
        load_file(s_engine_edy_00717868, DAT_006f7378 + 0x6720, 0x2940);
        load_file_block(s_general_edy_00717874, DAT_006f7378 + 0x6720, 0x14a0, 4);
    }
    else {
        load_file(s_newparts_edy_00717880, DAT_006f7378 + 0x7bc0, 0x14a0);
    }
    FUN_00453a20();
    show_externals_page();
}
