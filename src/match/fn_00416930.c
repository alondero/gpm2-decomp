// MATCH: exact
// Oracle function at virtual address 0x00416930.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char team_names;
extern unsigned char text_buffer;
extern int page_subject;
extern unsigned int app_instance;
extern unsigned int panel_control_count;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int FUN_00445cf0(unsigned int team, int param_2, int seat, unsigned char param_4, int param_5, char redraw);
int frame_controls(int first, int last, unsigned int flags);

void draw_pick_driver_to_view_panel(void)
{
    struct {
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int local_14;
        int count;
        int team;
        int colour;
    } frame;

    frame.team = 0;
    frame.count = 0;
    frame_controls(2, panel_control_count - 1, 1);
    LoadStringA(app_instance, 0x1915, &text_buffer, 0xff);
    frame.text_5 = (int)&text_buffer;
    draw_panel_text(frame.text_5, 0x14, 0x24, 0, 0xdc);
    LoadStringA(app_instance, 0x134, &text_buffer, 0xff);
    frame.text_4 = (int)&text_buffer;
    draw_panel_text(frame.text_4, 0xb4, 0x24, 0, 0xdc);
    LoadStringA(app_instance, 0x135, &text_buffer, 0xff);
    frame.text_3 = (int)&text_buffer;
    draw_panel_text(frame.text_3, 0x140, 0x24, 0, 0xdc);
    LoadStringA(app_instance, 0x136, &text_buffer, 0xff);
    frame.text_2 = (int)&text_buffer;
    draw_panel_text(frame.text_2, 0x1cc, 0x24, 0, 0xdc);
    for (; frame.team < 0xd; frame.team = frame.team + 1) {
        if (teams[frame.team].control != 2) {
            if (frame.team == page_subject + 0 + 0) {
                frame.colour = 0xdc;
                frame.local_14 = 0xdc;
            }
            else {
                frame.colour = 0xdc;
                frame.local_14 = 0xb;
            }
            draw_panel_text(&team_names + (unsigned int)teams[frame.team].name * 0x14, 0x14,
                frame.count * 0x10 + 0x41, 0, frame.colour);
            FUN_00445cf0(frame.team, frame.count, 0, frame.local_14, 0xffffffe2, 0);
            FUN_00445cf0(frame.team, frame.count, 1, frame.local_14, 0xffffffe2, 0);
            FUN_00445cf0(frame.team, frame.count, 2, frame.local_14, 0xffffffe2, 0);
            frame.count = frame.count + 1;
        }
    }
    LoadStringA(app_instance, 0x1916, &text_buffer, 0xff);
    frame.text = (int)&text_buffer;
    draw_panel_text(frame.text, 0x14, 0x154, 0, 0xdc);
}
