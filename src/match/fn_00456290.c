// MATCH: exact
// Oracle function at virtual address 0x00456290.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern unsigned int DAT_0068040c;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned int app_instance;
extern unsigned int panel_width;
extern unsigned int panel_control_count;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int add_panel_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_panel(unsigned char param_1);
int draw_pick_internal_part_panel(void);
int pick_internal_part_panel_action(void);
unsigned int fitted_part(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);

void show_pick_internal_part_panel(int param_1)
{
    struct {
        int cccc;
        int cc;
        int ss;
        int ff;
        int row;
        int keys[16];
    } frame;

    frame.row = 0;
    frame.keys[0] = 0x31;
    frame.keys[1] = 0x32;
    frame.keys[2] = 0x33;
    frame.keys[3] = 0x34;
    frame.keys[4] = 0x35;
    frame.keys[5] = 0x36;
    frame.keys[6] = 0x37;
    frame.keys[7] = 0x38;
    frame.keys[8] = 0x71;
    frame.keys[9] = 0x77;
    frame.keys[10] = 0x65;
    frame.keys[0xb] = 0x72;
    frame.keys[0xc] = 0x74;
    frame.keys[0xd] = 0x79;
    frame.keys[0xe] = 0x75;
    frame.keys[0xf] = 0x69;
    page_choice_3 = param_1;
    LoadStringA(app_instance, 0x1a0e, &text_buffer, 0xff);
    frame.ff = (int)&text_buffer;
    open_panel(frame.ff, 0x140, 0x180, 0, draw_pick_internal_part_panel, pick_internal_part_panel_action);
    panel_y = panel_y - 8;
    LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
    frame.ss = (int)&text_buffer;
    add_panel_control(0, frame.ss, 0, 0x156, 2, 0x6f, 1, 0, 0x100);
    LoadStringA(app_instance, 0x12f1, &text_buffer, 0xff);
    frame.cc = (int)&text_buffer;
    add_panel_control(0, frame.cc, 0, 0x156, 2, 99, 1, 0, 0x1000);
    LoadStringA(app_instance, 0x1a0f, &text_buffer, 0xff);
    frame.cccc = (int)&text_buffer;
    add_panel_control(0, frame.cccc, 0, 0x156, 2, 0x73, 1, 0, 0x2000);
    for (; frame.row < 0x10; frame.row = frame.row + 1) {
        if (teams[player_team].part_owned[page_choice_3][frame.row] != 16) {
            add_panel_hotspot(teams[player_team].part_owned[page_choice_3][frame.row], 0x12,
                frame.row * 0x12 + 0x32, panel_width - 0x24, 0x12);
            panel_controls[panel_control_count - 1].key = frame.keys[frame.row];
        }
    }
    DAT_0068040c = fitted_part(page_choice_1, page_choice_2, page_choice_3, 0, 2);
    show_panel(0);
}
