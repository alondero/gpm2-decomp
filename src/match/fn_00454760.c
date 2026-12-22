// MATCH: exact
// Oracle function at virtual address 0x00454760.

#include "control.h"

extern int page_choice_1;
extern int page_choice_2;
extern short player_team;
int draw_team_bar(int redraw);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_control(int control, unsigned int flags);
int FUN_00454da0(unsigned int team);
int FUN_00454f30(int component);
int FUN_004555a0(unsigned int x, unsigned int y, unsigned int redraw);
int draw_chassis_weight(int team, int seat, int x, int y, int redraw);
int restore_area(int x, int y, int width, int height);

void FUN_00454760(int component, int redraw)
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
    f.local8 = component + 5;
    if (component == 10) {
        f.local8 = f.local8 - 2;
    }
    f.x1 = page_controls[f.local8].left;
    f.y1 = page_controls[f.local8].top;
    f.width = page_controls[f.local8].right - f.x1;
    f.height = page_controls[f.local8].bottom - f.y1;
    if (component >= 0) {
        restore_area(f.x1 - 0xb, f.y1, f.width + 0x12, f.height + 0x1a);
        draw_control(f.local8, 4);
        FUN_00454f30(component);
        show_area(f.x1 - 0xb, f.y1, f.width + 0x12, f.height + 0x1a);
    }
    draw_chassis_weight(page_choice_1, page_choice_2, 0x191, 0x19b, redraw);
    draw_team_bar(redraw);
    FUN_004555a0(0x56, 0x3a, redraw);
    if (redraw != 0) {
        show_area(0xd2, 0x1ae, 0xdc, 0x20);
    }
}
