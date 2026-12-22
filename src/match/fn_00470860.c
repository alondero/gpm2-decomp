// MATCH: exact
// Oracle function at virtual address 0x00470860.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern int page_choice_1;
extern int control_pictures;
extern int page_button_pictures;
extern char DAT_00717ce0;
extern char DAT_00717ce4;
extern char s_profit_edy_00717cd4[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int add_icon_bar(void);
int draw_finance_page(void);
int finance_page_action(void);

void show_finance_page(void)
{
    page_choice_1 = 1;
    control_pictures = page_button_pictures;
    load_file(s_profit_edy_00717cd4, page_button_pictures, 0x3de0);
    open_page(draw_finance_page, finance_page_action, ignore_key);
    add_control(0, &DAT_00717ce0, 0x23a, 0x199, 2, 0x400d, 0, 1, 0);
    add_control(0, &DAT_00717ce4, 500, 0x199, 2, 0x401b, 0, 3, 0);
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
}
