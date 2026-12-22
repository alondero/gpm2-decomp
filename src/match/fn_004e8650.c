// MATCH: exact
// Oracle function at virtual address 0x004e8650.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern int page_choice_3;
extern int control_pictures;
extern char DAT_0071b004;
extern char DAT_0071b014;
extern char s_retire_edy_0071b008[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int no_key_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int add_icon_bar(void);
int draw_race_results_page(void);
int race_results_page_action(void);

void show_race_results_page(void)
{
    page_choice_3 = 0;
    open_page(draw_race_results_page, race_results_page_action, no_key_action);
    add_control(2, &DAT_0071b004, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    if (page_context == 10) {
        load_file(s_retire_edy_0071b008, control_pictures + 0x14a0, 0x14a0);
        add_control(2, &DAT_0071b014, 500, 0x199, 2, 0x72, 1, 3, 0);
    }
    else {
        add_icon_bar();
    }
    show_page(0);
}
