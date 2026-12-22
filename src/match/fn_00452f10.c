// MATCH: exact
// Oracle function at virtual address 0x00452f10.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern unsigned char team_names;
extern unsigned char engine_names;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern short player_team;
extern char text_colour;
extern unsigned int DAT_006e8b04;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern char s________0071766c[];
extern char s_________00717664[];
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int sprintf();
int strcpy();

void FUN_00452f10(unsigned int param_1, int param_2)
{
    struct {
        int vv;
        int ff;
        int selected;
        int row_y;
        char text[200];
        int row;
    } frame;

    frame.row_y = param_1 * 0x12 + 0x32;
    if (param_2 != 0) {
        FUN_00409ad0(panel_x + 0x14, frame.row_y * 1 + panel_y, 100, 0x10, 0x700);
    }
    if (param_1 == DAT_006e8b04) {
        text_colour = -0x24;
    }
    else {
        text_colour = 11;
    }
    frame.selected = -1;
    draw_panel_text(&engine_names + param_1 * 0x14, 0x14, param_1 * 0x12 + 0x32, 0, text_colour);
    if (teams[player_team].engine == param_1) {
        frame.selected = (int)player_team;
    }
    else {
        for (frame.row = 0; frame.row < 0xd; frame.row = frame.row + 1) {
            if ((teams[frame.row].engine == param_1) &&
                (teams[frame.row].control != 2)) {
                frame.selected = frame.row;
                break;
            }
        }
    }
    if (frame.selected == -1) {
        draw_panel_text(s_________00717664, 0x87, param_1 * 0x12 + 0x32, 0, text_colour);
    }
    else {
        draw_panel_text(&team_names + (unsigned int)teams[frame.selected].name * 0x14, 0x87,
            param_1 * 0x12 + 0x32, 0, text_colour);
    }
    if (frame.selected == -1) {
        strcpy(frame.text, s________0071766c);
    }
    else {
        if (teams[frame.selected].control != 2) {
            LoadStringA(app_instance, 0x17a4, &text_buffer, 0xff);
            frame.ff = (int)&text_buffer;
            sprintf(frame.text, frame.ff, teams[frame.selected].position + 1);
        }
        else {
            LoadStringA(app_instance, 0x17a5, &text_buffer, 0xff);
            frame.vv = (int)&text_buffer;
            strcpy(frame.text, frame.vv);
        }
    }
    draw_panel_text(frame.text, 0xf5, param_1 * 0x12 + 0x32, 0, text_colour);
    if (param_2 != 0) {
        show_area(panel_x + 0x14, frame.row_y * 1 + panel_y, 0x11d, 0x10);
    }
}
