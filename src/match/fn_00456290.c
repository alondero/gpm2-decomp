// MATCH: exact
// Oracle function at virtual address 0x00456290.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern unsigned int kept_choice;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned int app_instance;
extern unsigned int panel_width;
extern unsigned int panel_control_count;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int draw_pick_internal_part_panel(void);
int pick_internal_part_panel_action(void);
unsigned int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);

void show_pick_internal_part_panel(int component)
{
    int row_2;
    int this_keys[16];
    int this_label;
    int cccc_2;
    int the_label;
    int the_title;

    row_2 = 0;
    this_keys[0] = 0x31;
    this_keys[1] = 0x32;
    this_keys[2] = 0x33;
    this_keys[3] = 0x34;
    this_keys[4] = 0x35;
    this_keys[5] = 0x36;
    this_keys[6] = 0x37;
    this_keys[7] = 0x38;
    this_keys[8] = 0x71;
    this_keys[9] = 0x77;
    this_keys[10] = 0x65;
    this_keys[0xb] = 0x72;
    this_keys[0xc] = 0x74;
    this_keys[0xd] = 0x79;
    this_keys[0xe] = 0x75;
    this_keys[0xf] = 0x69;
    page_choice_3 = component;
    LoadStringA(app_instance, 0x1a0e, &text_buffer, 0xff);
    the_title = (int)&text_buffer;
    open_panel(the_title, 0x140, 0x180, 0, draw_pick_internal_part_panel, pick_internal_part_panel_action);
    panel_y = panel_y - 8;
    LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
    the_label = (int)&text_buffer;
    add_panel_control(0, the_label, 0, 0x156, 2, 0x6f, 1, 0, 0x100);
    LoadStringA(app_instance, 0x12f1, &text_buffer, 0xff);
    this_label = (int)&text_buffer;
    add_panel_control(0, this_label, 0, 0x156, 2, 99, 1, 0, 0x1000);
    LoadStringA(app_instance, 0x1a0f, &text_buffer, 0xff);
    cccc_2 = (int)&text_buffer;
    add_panel_control(0, cccc_2, 0, 0x156, 2, 0x73, 1, 0, 0x2000);
    for (; row_2 < 0x10; row_2 = row_2 + 1) {
        if (teams[player_team].part_owned[page_choice_3][row_2] != 16) {
            add_panel_hotspot(teams[player_team].part_owned[page_choice_3][row_2], 0x12,
                row_2 * 0x12 + 0x32, panel_width - 0x24, 0x12);
            panel_controls[panel_control_count - 1].key = this_keys[row_2];
        }
    }
    kept_choice = fitted_part(page_choice_1, page_choice_2, page_choice_3, 0, 2);
    show_panel(0);
}
