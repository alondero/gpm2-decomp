// MATCH: exact
// Oracle function at virtual address 0x00454760.

#include "control.h"

extern int page_choice_1;
extern int page_choice_2;
extern short player_team;
int draw_team_bar(int param_1);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_control(int param_1, unsigned int param_2);
int FUN_00454da0(unsigned int param_1);
int FUN_00454f30(int param_1);
int FUN_004555a0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0045a1d0(int param_1, int param_2, int param_3, int param_4, int param_5);
int restore_area(int param_1, int param_2, int param_3, int param_4);

void FUN_00454760(int param_1, int param_2)
{
    struct {
        int dead;
        int y1;
        int x1;
        int height;
        int width;
        int local8;
    } f;

    f.dead = FUN_00454da0((int)player_team);
    f.local8 = param_1 + 5;
    if (param_1 == 10) {
        f.local8 = f.local8 - 2;
    }
    f.x1 = page_controls[f.local8].left;
    f.y1 = page_controls[f.local8].top;
    f.width = page_controls[f.local8].right - f.x1;
    f.height = page_controls[f.local8].bottom - f.y1;
    if (param_1 >= 0) {
        restore_area(f.x1 - 0xb, f.y1, f.width + 0x12, f.height + 0x1a);
        draw_control(f.local8, 4);
        FUN_00454f30(param_1);
        show_area(f.x1 - 0xb, f.y1, f.width + 0x12, f.height + 0x1a);
    }
    FUN_0045a1d0(page_choice_1, page_choice_2, 0x191, 0x19b, param_2);
    draw_team_bar(param_2);
    FUN_004555a0(0x56, 0x3a, param_2);
    if (param_2 != 0) {
        show_area(0xd2, 0x1ae, 0xdc, 0x20);
    }
}
