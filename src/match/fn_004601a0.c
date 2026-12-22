// MATCH: exact
// Oracle function at virtual address 0x004601a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int control_pictures;
extern short player_team;
extern int page_button_pictures;
extern int graphics_buffer;
extern int control_count;
extern char DAT_00717a30;
extern char DAT_00717a34;
extern char DAT_00717a38;
extern char DAT_00717a3c;
extern char s_beingblt_edy_00717a20[];
extern char s_facility_edy_00717a00[];
extern char s_siteover_edy_00717a10[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int disable_control(int param_1);
int add_icon_bar(void);
int draw_facilities_page(void);
int facilities_page_action(void);
int show_advice_panel(int param_1);

void show_facilities_page(void)
{
    int cVar1;
    int local_c;

    local_c = 0;
    control_pictures = page_button_pictures;
    load_file(s_facility_edy_00717a00, control_pictures, 0x5280);
    load_file(s_siteover_edy_00717a10, graphics_buffer, 0xc60c);
    load_file(s_beingblt_edy_00717a20, graphics_buffer + 0xc60c, 400);
    open_page(draw_facilities_page, facilities_page_action, ignore_key);
    add_control(0, &DAT_00717a30, 0x23a, 0x199, 5, 0x400d, 0, 1, 0);
    add_control(0, &DAT_00717a34, 0x168, 0x199, 5, 99, 0, 5, 0);
    add_control(0, &DAT_00717a38, 0x122, 0x199, 5, 0x73, 0, 7, 0);
    for (local_c = 0; local_c < 6; local_c = local_c + 1) {
        cVar1 = teams[player_team].facility_state[local_c];
        add_control(local_c, &DAT_00717a3c, 0xd2, local_c * 0x14 + 0x5c, 1, 0, 0,
            (cVar1 == 2 ? 2 : 0) + 0x59, 0x8000);
        if (cVar1 == 1) {
            disable_control(control_count - 1);
        }
    }
    add_icon_bar();
    show_page(0);
    show_advice_panel(0x1d);
}
