// MATCH: exact
// Oracle function at virtual address 0x00451710.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern int page_choice_2;
extern int control_pictures;
extern short player_team;
extern int page_button_pictures;
extern char DAT_00717640;
extern char DAT_00717644;
extern char DAT_00717648;
extern char s_engine_edy_00717634[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int no_key_action(void);
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int add_icon_bar(void);
int draw_engine_contract_page(void);
int engine_contract_page_action(void);
int show_advice_panel(int param_1);

void show_engine_contract_page(void)
{
    control_pictures = page_button_pictures;
    load_file(s_engine_edy_00717634, page_button_pictures + 0x14a0, 0x2940);
    page_choice_2 = (int)player_team;
    if (page_context == 10) {
        open_page(draw_engine_contract_page, engine_contract_page_action, no_key_action);
    }
    else {
        open_page(draw_engine_contract_page, engine_contract_page_action, ignore_key);
    }
    add_control(0, &DAT_00717640, 500, 0x199, 0, 0x6c, 0, 3, 0);
    add_control(0, &DAT_00717644, 0x23a, 0x167, 0, 0x6f, 0, 5, 0);
    add_control(0, &DAT_00717648, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
    show_advice_panel(0x1e);
}
