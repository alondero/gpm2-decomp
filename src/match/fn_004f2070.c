// MATCH: exact
// Oracle function at virtual address 0x004f2070.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort
#include "team.h"

extern short page_context;
extern int page_choice_1;
extern int control_pictures;
extern short player_team;
extern char DAT_006dfa30;
extern char DAT_006dfa4e;
extern int page_button_pictures;
extern char DAT_0071b2d4;
extern char s_okadvice_edy_0071b2c4[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int add_icon_bar(void);
int show_advice_panel(int advice);
int draw_security_contract_page(void);
int security_contract_page_action(void);
unsigned int compare_unsigned(unsigned int *param_1, unsigned int *param_2);
int qsort();

void show_security_contract_page(void)
{
    int i;
    int local_2c;
    unsigned char abStack_24 [28];
    int this_y;

    i = 0;
    this_y = 0x2f;
    for (i = 0; i < 5; i = i + 1) {
        abStack_24[i * 6] = (unsigned char)i;
        *(int *)((int)&local_2c + i * 6) = 10 - *(short *)(&DAT_006dfa4e + i * 0x24);
    }
    qsort(&local_2c, 5, 6, compare_unsigned);
    page_choice_1 = (int)player_team;
    if (5 < teams[page_choice_1].security_adviser) {
        teams[page_choice_1].security_adviser = 5;
    }
    control_pictures = page_button_pictures;
    load_file(s_okadvice_edy_0071b2c4, control_pictures, 0x2940);
    if (page_context == 10) {
        open_page(draw_security_contract_page, security_contract_page_action, no_key_action);
    }
    else {
        open_page(draw_security_contract_page, security_contract_page_action, ignore_key);
    }
    add_control(0, &DAT_0071b2d4, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (i = 0; i < 5; i = i + 1) {
        this_y = this_y + 0x26;
        add_control(abStack_24[i * 6], &DAT_006dfa30 + (unsigned int)abStack_24[i * 6] * 0x24, 0x1b
            , this_y, 5, 0, 0, 0, 0);
    }
    this_y = this_y + 0x28;
    add_control(5, &DAT_006dfa30 + 0xb4, 0x1b, this_y, 5, 0, 0, 0, 0);
    if (page_context == 10) {
        disable_control(0);
    }
    else {
        add_icon_bar();
    }
    show_page(0);
    show_advice_panel(0x1b);
}
