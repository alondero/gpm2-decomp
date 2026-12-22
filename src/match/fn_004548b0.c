// MATCH: exact
// Oracle function at virtual address 0x004548b0.

#include "control.h"

extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern short player_team;
extern short page_context;
int draw_team_bar(int param_1);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_control(int param_1, unsigned int param_2);
int FUN_00454a30(int param_1, int param_2, int param_3);
int FUN_00454e70(unsigned int param_1);
int FUN_00454f30(int param_1);
int FUN_004555a0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0045a1d0(int param_1, int param_2, int param_3, int param_4, int param_5);
int restore_area(int param_1, int param_2, int param_3, int param_4);

void FUN_004548b0(int param_1, int param_2)
{
    struct {
        int selected;
        int y;
        int x;
        int height;
        int width;
    } f;

    f.selected = FUN_00454e70((int)player_team);
    f.x = page_controls[param_1 + 5].left;
    f.y = page_controls[param_1 + 5].top;
    f.width = page_controls[param_1 + 5].right -
        page_controls[param_1 + 5].left;
    f.height = page_controls[param_1 + 5].bottom -
        page_controls[param_1 + 5].top;
    if (param_1 >= 0) {
        restore_area(f.x - 0xb, f.y, f.width + 0x12, f.height + 0x1a);
        draw_control(param_1 + 5, 4);
        FUN_00454f30(param_1 + 0xb);
        show_area(f.x - 0xb, f.y, f.width + 0x12, f.height + 0x1a);
        FUN_00454a30(param_1, param_1, param_2);
    }
    if ((int)page_context != 6) {
    }
    FUN_0045a1d0(page_choice_1, page_choice_2, 0x191, 0x19b, param_2);
    draw_team_bar(param_2);
    FUN_004555a0(0x56, 0x3a, param_2);
    if (param_2 != 0) {
        show_area(0xd2, 0x1ae, 0xdc, 0x20);
    }
}
