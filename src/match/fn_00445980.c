// MATCH: exact
// Oracle function at virtual address 0x00445980.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char team_names;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int DAT_006e57e4;
extern unsigned int DAT_006e57ec;
extern unsigned int DAT_006e5824;
extern unsigned int DAT_006e582c;
extern unsigned int DAT_006e5864;
extern unsigned int DAT_006e586c;
extern unsigned int panel_x;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_line(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00411340(int param_1);
int FUN_00445c10(void);
int FUN_00445cf0(unsigned int param_1, int param_2, int param_3, unsigned char param_4, int param_5, char param_6);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);

void FUN_00445980(void)
{
    struct {
        int cccc;
        int cc;
        int ss;
        int ff;
        int local_c;
        int iVar1;
    } s;

    s.local_c = 0;
    FUN_00411340(0);
    FUN_0044ad40(3, 3, 1);
    FUN_0044ad40(4, 4, 1);
    FUN_0044ad40(5, 5, 1);
    LoadStringA(app_instance, 0x124c, &text_buffer, 0xff);
    s.ff = (int)&text_buffer;
    draw_panel_text(s.ff, 0x14, 0x38, 0, 0xdc);
    LoadStringA(app_instance, 0x124d, &text_buffer, 0xff);
    s.ss = (int)&text_buffer;
    draw_panel_text(s.ss, 0xb4, 0x38, 0, 0xdc);
    LoadStringA(app_instance, 0x124e, &text_buffer, 0xff);
    s.cc = (int)&text_buffer;
    draw_panel_text(s.cc, 0x140, 0x38, 0, 0xdc);
    LoadStringA(app_instance, 0x124f, &text_buffer, 0xff);
    s.cccc = (int)&text_buffer;
    draw_panel_text(s.cccc, 0x1cc, 0x38, 0, 0xdc);
    for (; s.local_c < 0xd; s.local_c = s.local_c + 1) {
        text_colour = 0xdc;
        s.iVar1 = s.local_c * 0x10 + 0x7f;
        draw_text(&team_names + (unsigned int)teams[s.local_c].name * 0x14,
            panel_x + 0x14, s.iVar1, 0);
        FUN_00445cf0(s.local_c, s.local_c, 0, 0xb, 0, 0);
        FUN_00445cf0(s.local_c, s.local_c, 1, 0xb, 0, 0);
        FUN_00445cf0(s.local_c, s.local_c, 2, 0xb, 0, 0);
    }
    for (s.local_c = 0; s.local_c < 0xd; s.local_c = s.local_c + 1) {
        s.iVar1 = s.local_c * 0x10 + 0x7f;
        draw_line(DAT_006e57e4 - 1, s.iVar1 + 0xf, DAT_006e57ec - 1, s.iVar1 + 0xf, 0xe);
        draw_line(DAT_006e5824 - 1, s.iVar1 + 0xf, DAT_006e582c - 1, s.iVar1 + 0xf, 0xe);
        draw_line(DAT_006e5864 - 1, s.iVar1 + 0xf, DAT_006e586c - 1, s.iVar1 + 0xf, 0xe);
    }
    FUN_00445c10(0);
}
