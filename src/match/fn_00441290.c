// MATCH: exact
// Oracle function at virtual address 0x00441290.

#include "control.h"
#include "team.h"

extern int unused_0;
extern unsigned char team_names;
extern unsigned char text_colour;
extern unsigned int DAT_006e57a4;
extern unsigned int DAT_006e57ac;
extern unsigned int panel_x;
extern unsigned int _DAT_00697430;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_line(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int shade_area(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00441290(int param_1, int param_2)
{
    int iVar3;
    int iVar4;

    iVar3 = panel_x + 0x14;
    iVar4 = param_1 * 0x12 + 100;
    if (param_2 != 0) {
        shade_area(iVar3, iVar4, 100, 0x10, 0x700);
    }
    if (_DAT_00697430 == param_1) {
        text_colour = 0xdc;
    }
    else {
        text_colour = 0xb;
    }
    draw_text(&team_names + (unsigned int)teams[param_1].name * 0x14, iVar3 + 3,
        iVar4, 0);
    draw_line(panel_controls[2].left, iVar4 + 0x10, panel_controls[2].right, iVar4 + 0x10, 0xe);
    if (param_2 != 0) {
        show_area(iVar3, iVar4, 100, 0x10);
    }
}
