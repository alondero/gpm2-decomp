// MATCH: exact
// Oracle function at virtual address 0x00477b50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern char DAT_00680396;
extern unsigned char unsaved_changes;
extern int common_button_pictures;
extern char text_buffer;
extern int control_pictures;
extern short player_team;
extern int app_instance;
extern char DAT_00717e6c;
int no_key_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int draw_research_menu_page(void);
int research_menu_page_action(void);

void show_research_menu_page(void)
{
    int pp;
    int mm;
    int jj;
    int ww;

    unsaved_changes = 1;
    teams[player_team].field_0e0++;
    DAT_00680396 = 0;
    control_pictures = common_button_pictures;
    open_page(draw_research_menu_page, research_menu_page_action, no_key_action);
    LoadStringA(app_instance, 0x19d2, &text_buffer, 0xff);
    pp = (int)&text_buffer;
    add_control(0, pp, 0x1e, 0x50, 5, 0x69, 5, 0, 0);
    LoadStringA(app_instance, 0x19d3, &text_buffer, 0xff);
    mm = (int)&text_buffer;
    add_control(1, mm, 0x1e, 0x78, 5, 0x65, 5, 0, 0);
    LoadStringA(app_instance, 0x19d7, &text_buffer, 0xff);
    jj = (int)&text_buffer;
    add_control(2, jj, 0x1e, 0xa0, 5, 0x61, 8, 0, 0);
    LoadStringA(app_instance, 0x26bc, &text_buffer, 0xff);
    ww = (int)&text_buffer;
    add_control(2, ww, 0x1e, 200, 5, 0x61, 1, 0, 0);
    add_control(0, &DAT_00717e6c, 0x23a, 0x199, 5, 0x400d, 1, 5, 0);
    show_page(0);
}
