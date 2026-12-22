// MATCH: exact
// Oracle function at virtual address 0x004650b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "team.h"

extern int DAT_00680408;
extern int panel_y;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char s__d____00717af0[];
extern char s__d____00717af8[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int shade_area(int x, int y, int width, int height, int shade);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);
int sprintf();

void draw_staff_time_panel(void)
{
    struct {
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        unsigned int x;
        char text_7[12];
    } s;

    shade_area(0xad, 0x52, 0x126, 0x23, 0x600);
    if (DAT_00680408 == 0) {
        LoadStringA(app_instance, 0x26cb, &text_buffer, 0xff);
        s.text_6 = (int)&text_buffer;
        s.x = draw_panel_text(s.text_6, 0x14, 0x1e, 0, 0xdc);
    }
    else if (DAT_00680408 == 1) {
        LoadStringA(app_instance, 0x2776, &text_buffer, 0xff);
        s.text_5 = (int)&text_buffer;
        s.x = draw_panel_text(s.text_5, 0x14, 0x1e, 0, 0xdc);
    }
    else {
        LoadStringA(app_instance, 0x2230, &text_buffer, 0xff);
        s.text_4 = (int)&text_buffer;
        s.x = draw_panel_text(s.text_4, 0x14, 0x1e, 0, 0xdc);
    }
    text_colour = 0xb;
    sprintf(s.text_7, s__d____00717af0,
        100 - teams[player_team].line_share[DAT_00680408].overall);
    s.x = draw_text(s.text_7, s.x, panel_y + 0x1e, 0);
    text_colour = -0x24;
    LoadStringA(app_instance, 0x2231, &text_buffer, 0xff);
    s.text_3 = (int)&text_buffer;
    s.x = draw_text(s.text_3, s.x, panel_y + 0x1e, 0);
    LoadStringA(app_instance, 0x2232, &text_buffer, 0xff);
    s.text_2 = (int)&text_buffer;
    s.x = draw_panel_text(s.text_2, 0x14, 0x2e, 0, (int)text_colour);
    text_colour = 0xb;
    sprintf(s.text_7, s__d____00717af8,
        (int)teams[player_team].line_share[DAT_00680408].overall);
    s.x = draw_text(s.text_7, s.x, panel_y + 0x2e, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2233, &text_buffer, 0xff);
    s.text = (int)&text_buffer;
    s.x = draw_text(s.text, s.x, panel_y + 0x2e, 0);
    draw_bar(panel_controls[1].left, panel_controls[1].top, 0x66, 0x14,
        100 - teams[player_team].line_share[DAT_00680408].overall, 100, 4);
}
