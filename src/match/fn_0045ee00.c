// MATCH: exact
// Oracle function at virtual address 0x0045ee00.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "team.h"

extern int DAT_0069c994;
extern unsigned char team_names;
extern int panel_y;
extern unsigned char text_buffer;
extern char text_colour;
extern int panel_x;
extern int app_instance;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int sprintf();

void FUN_0045ee00(unsigned int param_1, int param_2)
{
    int iVar1;
    int ff;
    int ss;
    char local_2c [40];

    if (param_2 != 0) {
        FUN_00409ad0(panel_x + 0x14, param_1 * 0x12 - -0x32 + panel_y, 0x118, 0x12, 0x700);
    }
    iVar1 = panel_controls[param_1 + 2].value;
    if (param_1 + 0 == DAT_0069c994) {
        text_colour = -0x24;
    }
    else {
        text_colour = 11;
    }
    draw_panel_text(&team_names + (unsigned int)teams[iVar1].name * 0x14, 0x14,
        param_1 * 0x12 + 0x32, 0, (int)text_colour);
    if (teams[iVar1].control == 2) {
        LoadStringA(app_instance, 0x17a5, &text_buffer, 0xff);
        ff = (int)&text_buffer;
        sprintf(local_2c, ff);
    }
    else {
        LoadStringA(app_instance, 0x1ac4, &text_buffer, 0xff);
        ss = (int)&text_buffer;
        sprintf(local_2c, ss, teams[iVar1].position + 1);
    }
    draw_panel_text(local_2c, 0xeb, param_1 * 0x12 + 0x32, 0, (int)text_colour);
    if (param_2 != 0) {
        show_area(panel_x + 0x14, param_1 * 0x12 - -0x32 + panel_y, 0x118, 0x12);
    }
}
