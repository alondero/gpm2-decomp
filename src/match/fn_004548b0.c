// MATCH: exact
// Oracle function at virtual address 0x004548b0.

#include "control.h"

extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern short player_team;
extern short page_context;
int draw_team_bar(int redraw);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_control(int control, unsigned int flags);
int FUN_00454a30(int param_1, int param_2, int redraw);
int external_parts_cost(unsigned int team);
int draw_component(int component);
int draw_mechanics_bar(unsigned int x, unsigned int y, unsigned int redraw);
int draw_chassis_weight(int team, int seat, int x, int y, int redraw);
int restore_area(int x, int y, int width, int height);

void redraw_external_part(int param_1, int redraw)
{
    int the_width;
    int k;
    int this_height;
    int n;
    int selected_2;

    selected_2 = external_parts_cost((int)player_team);
    k = page_controls[param_1 + 5].left;
    n = page_controls[param_1 + 5].top;
    the_width = page_controls[param_1 + 5].right -
        page_controls[param_1 + 5].left;
    this_height = page_controls[param_1 + 5].bottom -
        page_controls[param_1 + 5].top;
    if (param_1 >= 0) {
        restore_area(k - 0xb, n, the_width + 0x12, this_height + 0x1a);
        draw_control(param_1 + 5, 4);
        draw_component(param_1 + 0xb);
        show_area(k - 0xb, n, the_width + 0x12, this_height + 0x1a);
        FUN_00454a30(param_1, param_1, redraw);
    }
    if ((int)page_context != 6) {
    }
    draw_chassis_weight(page_choice_1, page_choice_2, 0x191, 0x19b, redraw);
    draw_team_bar(redraw);
    draw_mechanics_bar(0x56, 0x3a, redraw);
    if (redraw != 0) {
        show_area(0xd2, 0x1ae, 0xdc, 0x20);
    }
}
