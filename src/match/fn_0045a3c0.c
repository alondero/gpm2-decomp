// MATCH: exact
// Oracle function at virtual address 0x0045a3c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"
#include "part.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern unsigned int kept_choice;
extern unsigned int marked_part;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern int part_shelf_y[];
extern unsigned char *component_names;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
int add_panel_drag_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);
int draw_part_shelf_panel(void);
int part_shelf_panel_action(void);

void show_part_shelf_panel(void)
{
    int this_scan;
    int this_second;
    int this_label;
    int label_3;
    int the_label;

    this_second = 0;
    open_panel((&component_names)[page_choice_3], 0x140, 0x180, 0, draw_part_shelf_panel,
        part_shelf_panel_action);
    panel_y = panel_y - 8;
    LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
    label_3 = (int)&text_buffer;
    add_panel_control(0, label_3, 0, 0x156, 2, 0x6f, 1, 0, 0x100);
    LoadStringA(app_instance, 0x12f1, &text_buffer, 0xff);
    the_label = (int)&text_buffer;
    add_panel_control(0, the_label, 0, 0x156, 2, 99, 1, 0, 0x1000);
    LoadStringA(app_instance, 0x1ef3, &text_buffer, 0xff);
    this_label = (int)&text_buffer;
    add_panel_control(0, this_label, 0, 0x156, 2, 0x6c, 1, 0, 0x2000);
    marked_part = fitted_part(page_choice_1, page_choice_2, page_choice_3, 0, 2);
    for (this_scan = 0; this_scan < 0x10; this_scan++) {
        if (teams[page_choice_1].part_owned[page_choice_3][this_scan] == marked_part) {
            break;
        }
    }
    marked_part = this_scan;
    for (; this_second < 0x10; this_second = this_second + 1) {
        if ((parts[page_choice_3 * 0x10 + this_second].cost >= 0) &&
            (teams[player_team].part_owned[page_choice_3][this_second] != 16)) {
            add_panel_drag_hotspot(teams[player_team].part_owned[page_choice_3][this_second],
                ((this_second & 3) * 0x45 + 0xb6) - panel_x,
                part_shelf_y[this_second >> 2] - panel_y, 0x42, 0x44);
        }
        else {
        }
    }
    kept_choice = fitted_part(page_choice_1, page_choice_2, page_choice_3, 0, 2);
    show_panel(0);
}
