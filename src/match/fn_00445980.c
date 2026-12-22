// MATCH: exact
// Oracle function at virtual address 0x00445980.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern unsigned char team_names;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_panel_title(int param_1);
int FUN_00445c10(void);
int FUN_00445cf0(unsigned int team, int param_2, int seat, unsigned char param_4, int param_5, char redraw);
int frame_controls(int first, int last, unsigned int flags);

void draw_swap_drivers_panel(void)
{
    struct {
        int cccc;
        int text;
        int text_2;
        int text_3;
        int team;
        int y;
    } s;

    s.team = 0;
    draw_panel_title(0);
    frame_controls(3, 3, 1);
    frame_controls(4, 4, 1);
    frame_controls(5, 5, 1);
    LoadStringA(app_instance, 0x124c, &text_buffer, 0xff);
    s.text_3 = (int)&text_buffer;
    draw_panel_text(s.text_3, 0x14, 0x38, 0, 0xdc);
    LoadStringA(app_instance, 0x124d, &text_buffer, 0xff);
    s.text_2 = (int)&text_buffer;
    draw_panel_text(s.text_2, 0xb4, 0x38, 0, 0xdc);
    LoadStringA(app_instance, 0x124e, &text_buffer, 0xff);
    s.text = (int)&text_buffer;
    draw_panel_text(s.text, 0x140, 0x38, 0, 0xdc);
    LoadStringA(app_instance, 0x124f, &text_buffer, 0xff);
    s.cccc = (int)&text_buffer;
    draw_panel_text(s.cccc, 0x1cc, 0x38, 0, 0xdc);
    for (; s.team < 0xd; s.team = s.team + 1) {
        text_colour = 0xdc;
        s.y = s.team * 0x10 + 0x7f;
        draw_text(&team_names + (unsigned int)teams[s.team].name * 0x14,
            panel_x + 0x14, s.y, 0);
        FUN_00445cf0(s.team, s.team, 0, 0xb, 0, 0);
        FUN_00445cf0(s.team, s.team, 1, 0xb, 0, 0);
        FUN_00445cf0(s.team, s.team, 2, 0xb, 0, 0);
    }
    for (s.team = 0; s.team < 0xd; s.team = s.team + 1) {
        s.y = s.team * 0x10 + 0x7f;
        draw_line(panel_controls[3].left - 1, s.y + 0xf, panel_controls[3].right - 1, s.y + 0xf, 0xe);
        draw_line(panel_controls[4].left - 1, s.y + 0xf, panel_controls[4].right - 1, s.y + 0xf, 0xe);
        draw_line(panel_controls[5].left - 1, s.y + 0xf, panel_controls[5].right - 1, s.y + 0xf, 0xe);
    }
    FUN_00445c10(0);
}
