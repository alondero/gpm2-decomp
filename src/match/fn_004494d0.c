// MATCH: exact
// Oracle function at virtual address 0x004494d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char team_names;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int DAT_006e5764;
extern unsigned int DAT_006e576c;
extern unsigned int DAT_006e57a4;
extern unsigned int DAT_006e57ac;
extern unsigned int DAT_006e57e4;
extern unsigned int DAT_006e57ec;
extern unsigned int panel_x;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_line(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00411340(int param_1);
int FUN_004497d0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned char param_5, int param_6);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);

void FUN_004494d0(void)
{
    struct {
        int ccccc;
        int cccc;
        int cc;
        int ss;
        int ff;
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
    FUN_00411340(0);
    FUN_0044ad40(1, 1, 1);
    FUN_0044ad40(2, 2, 1);
    FUN_0044ad40(3, 3, 1);
    LoadStringA(app_instance, 0x2689, &text_buffer, 0xff);
    frame.ff = (int)&text_buffer;
    draw_panel_text(frame.ff, 0x14, 0x14, 0, 0xdc);
    LoadStringA(app_instance, 0x124c, &text_buffer, 0xff);
    frame.ss = (int)&text_buffer;
    draw_panel_text(frame.ss, 0x14, 0x28, 0, 0xdc);
    LoadStringA(app_instance, 0x124d, &text_buffer, 0xff);
    frame.cc = (int)&text_buffer;
    draw_panel_text(frame.cc, 0xb4, 0x28, 0, 0xdc);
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
        draw_line(DAT_006e5764 - 1, frame.position + 0x10, DAT_006e576c - 1, frame.position + 0x10, 0xe);
        draw_line(DAT_006e57a4 - 1, frame.position + 0x10, DAT_006e57ac - 1, frame.position + 0x10, 0xe);
        draw_line(DAT_006e57e4 - 1, frame.position + 0x10, DAT_006e57ec - 1, frame.position + 0x10, 0xe);
    }
}
