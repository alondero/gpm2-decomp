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
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00445cf0(unsigned int param_1, int param_2, int param_3, unsigned char param_4, int param_5, char param_6);
int frame_controls(int param_1, int param_2, unsigned int param_3);

void draw_pick_driver_to_view_panel(void)
{
    struct {
        int cc;
        int ss;
        int ff;
        int vv;
        int ii;
        int local_14;
        int local_10;
        int local_c;
        int local_4;
    } frame;

    frame.local_c = 0;
    frame.local_10 = 0;
    frame_controls(2, panel_control_count - 1, 1);
    LoadStringA(app_instance, 0x1915, &text_buffer, 0xff);
    frame.ii = (int)&text_buffer;
    draw_panel_text(frame.ii, 0x14, 0x24, 0, 0xdc);
    LoadStringA(app_instance, 0x134, &text_buffer, 0xff);
    frame.vv = (int)&text_buffer;
    draw_panel_text(frame.vv, 0xb4, 0x24, 0, 0xdc);
    LoadStringA(app_instance, 0x135, &text_buffer, 0xff);
    frame.ff = (int)&text_buffer;
    draw_panel_text(frame.ff, 0x140, 0x24, 0, 0xdc);
    LoadStringA(app_instance, 0x136, &text_buffer, 0xff);
    frame.ss = (int)&text_buffer;
    draw_panel_text(frame.ss, 0x1cc, 0x24, 0, 0xdc);
    for (; frame.local_c < 0xd; frame.local_c = frame.local_c + 1) {
        if (teams[frame.local_c].control != 2) {
            if (frame.local_c == page_subject + 0 + 0) {
                frame.local_4 = 0xdc;
                frame.local_14 = 0xdc;
            }
            else {
                frame.local_4 = 0xdc;
                frame.local_14 = 0xb;
            }
            draw_panel_text(&team_names + (unsigned int)teams[frame.local_c].name * 0x14, 0x14,
                frame.local_10 * 0x10 + 0x41, 0, frame.local_4);
            FUN_00445cf0(frame.local_c, frame.local_10, 0, frame.local_14, 0xffffffe2, 0);
            FUN_00445cf0(frame.local_c, frame.local_10, 1, frame.local_14, 0xffffffe2, 0);
            FUN_00445cf0(frame.local_c, frame.local_10, 2, frame.local_14, 0xffffffe2, 0);
            frame.local_10 = frame.local_10 + 1;
        }
    }
    LoadStringA(app_instance, 0x1916, &text_buffer, 0xff);
    frame.cc = (int)&text_buffer;
    draw_panel_text(frame.cc, 0x14, 0x154, 0, 0xdc);
}
