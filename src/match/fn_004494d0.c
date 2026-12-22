// MATCH: exact
// Oracle function at virtual address 0x004494d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern unsigned char team_names;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_panel_title(int param_1);
int FUN_004497d0(unsigned int team, unsigned int seat, unsigned int x, unsigned int y, unsigned char param_5, int redraw);
int frame_controls(int first, int last, unsigned int flags);

void draw_customise_drivers_panel(void)
{
    struct {
        int ccccc;
        int cccc;
        int text;
        int text_2;
        int text_3;
        int row;
        int position;
        int x1;
        int x2;
        int x3;
    } frame;

    frame.row = 0;
    frame.x1 = 0xb4;
    frame.x2 = 0x140;
    frame.x3 = 0x1cc;
    draw_panel_title(0);
    frame_controls(1, 1, 1);
    frame_controls(2, 2, 1);
    frame_controls(3, 3, 1);
    LoadStringA(app_instance, 0x2689, &text_buffer, 0xff);
    frame.text_3 = (int)&text_buffer;
    draw_panel_text(frame.text_3, 0x14, 0x14, 0, 0xdc);
    LoadStringA(app_instance, 0x124c, &text_buffer, 0xff);
    frame.text_2 = (int)&text_buffer;
    draw_panel_text(frame.text_2, 0x14, 0x28, 0, 0xdc);
    LoadStringA(app_instance, 0x124d, &text_buffer, 0xff);
    frame.text = (int)&text_buffer;
    draw_panel_text(frame.text, 0xb4, 0x28, 0, 0xdc);
    LoadStringA(app_instance, 0x124e, &text_buffer, 0xff);
    frame.cccc = (int)&text_buffer;
    draw_panel_text(frame.cccc, 0x140, 0x28, 0, 0xdc);
    LoadStringA(app_instance, 0x124f, &text_buffer, 0xff);
    frame.ccccc = (int)&text_buffer;
    draw_panel_text(frame.ccccc, 0x1cc, 0x28, 0, 0xdc);
    for (; frame.row < 0xd; frame.row = frame.row + 1) {
        frame.position = frame.row * 0x10 + 0x40 + panel_y;
        text_colour = 0xdc;
        draw_text(&team_names + (unsigned int)teams[frame.row].name * 0x14,
            panel_x + 0x14, frame.position, 0);
        FUN_004497d0(frame.row, 0, frame.x1 + panel_x, frame.position, 0xb, 0);
        FUN_004497d0(frame.row, 1, frame.x2 + panel_x, frame.position, 0xb, 0);
        FUN_004497d0(frame.row, 2, frame.x3 + panel_x, frame.position, 0xb, 0);
    }
    for (frame.row = 0; frame.row < 0xd; frame.row = frame.row + 1) {
        frame.position = frame.row * 0x10 + 0x40 + panel_y;
        draw_line(panel_controls[1].left - 1, frame.position + 0x10, panel_controls[1].right - 1, frame.position + 0x10, 0xe);
        draw_line(panel_controls[2].left - 1, frame.position + 0x10, panel_controls[2].right - 1, frame.position + 0x10, 0xe);
        draw_line(panel_controls[3].left - 1, frame.position + 0x10, panel_controls[3].right - 1, frame.position + 0x10, 0xe);
    }
}
