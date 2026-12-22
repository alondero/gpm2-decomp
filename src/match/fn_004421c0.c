// MATCH: exact
// Oracle function at virtual address 0x004421c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char DAT_006973d8;
extern unsigned char DAT_006973d9;
extern unsigned int page_choice_1;
extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned char DAT_00717180;
extern unsigned char DAT_00717184;
extern char s_contcanc_edy_00717170[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int no_key_action(void);
int draw_choose_circuit_page(void);
int choose_circuit_page_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int add_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_page(unsigned int param_1);

void show_choose_circuit_page(void)
{
    int local_8;

    local_8 = 0;
    control_pictures = page_button_pictures + 0x400;
    load_file(s_contcanc_edy_00717170, control_pictures, 0x2940);
    DAT_006973d8 = teams[page_choice_1].home_circuit;
    DAT_006973d9 = teams[page_choice_1].home_country;
    open_page(draw_choose_circuit_page, choose_circuit_page_action, no_key_action);
    add_control(0, &DAT_00717180, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, &DAT_00717184, 500, 0x199, 0, 0x401b, 0, 3, 0);
    for (; local_8 < 0x14; local_8 = local_8 + 1) {
        add_hotspot(0, (local_8 % 5) * 0x51 + 0x19, (local_8 / 5 & 3U) * 100 + 0x2a, 0x4e, 0x69);
    }
    show_page(0);
}
