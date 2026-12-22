// MATCH: exact
// Oracle function at virtual address 0x0045a3c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "part.h"
#include "team.h"

extern unsigned int kept_choice;
extern unsigned int DAT_006909e0;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned char DAT_0069f16c;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern int DAT_007176c8[];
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
    struct {
        int label;
        int label_2;
        int label_3;
        int scan;
        int second;
    } frame;

    frame.second = 0;
    open_panel((&component_names)[page_choice_3], 0x140, 0x180, 0, draw_part_shelf_panel,
        part_shelf_panel_action);
    panel_y = panel_y - 8;
    LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
    frame.label_3 = (int)&text_buffer;
    add_panel_control(0, frame.label_3, 0, 0x156, 2, 0x6f, 1, 0, 0x100);
    LoadStringA(app_instance, 0x12f1, &text_buffer, 0xff);
    frame.label_2 = (int)&text_buffer;
    add_panel_control(0, frame.label_2, 0, 0x156, 2, 99, 1, 0, 0x1000);
    LoadStringA(app_instance, 0x1ef3, &text_buffer, 0xff);
    frame.label = (int)&text_buffer;
    add_panel_control(0, frame.label, 0, 0x156, 2, 0x6c, 1, 0, 0x2000);
    DAT_006909e0 = fitted_part(page_choice_1, page_choice_2, page_choice_3, 0, 2);
    for (frame.scan = 0; frame.scan < 0x10; frame.scan++) {
        if ((unsigned char)(&DAT_0069f16c)[page_choice_3 * 0x10 + page_choice_1 * 0xe78 + frame.scan] == DAT_006909e0) {
            break;
        }
    }
    DAT_006909e0 = frame.scan;
    for (; frame.second < 0x10; frame.second = frame.second + 1) {
        if ((parts[page_choice_3 * 0x10 + frame.second].cost >= 0) &&
            (teams[player_team].part_owned[page_choice_3][frame.second] != 16)) {
            add_panel_drag_hotspot(teams[player_team].part_owned[page_choice_3][frame.second],
                ((frame.second & 3) * 0x45 + 0xb6) - panel_x,
                DAT_007176c8[frame.second >> 2] - panel_y, 0x42, 0x44);
        }
        else {
        }
    }
    kept_choice = fitted_part(page_choice_1, page_choice_2, page_choice_3, 0, 2);
    show_panel(0);
}
