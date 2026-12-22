// MATCH: exact
// Oracle function at virtual address 0x00440850.

#include "control.h"
#include "engine.h"
#include "staff.h"
#include "team.h"

extern unsigned int page_choice_2;
extern unsigned char team_names;
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned char *PTR_s_Fair_0071cd30;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void FUN_00440850(int param_1, int redraw)
{
    int this_height;
    int i;
    unsigned char *the_text;
    unsigned char *text_2;

    this_height = 0x14;
    switch(page_choice_2) {
    case 1:
        text_2 = &team_names +
            (unsigned int)teams[(char)designers[param_1].team].name * 0x14;
        the_text = (&PTR_s_Fair_0071cd30)[(char)designers[param_1].ability];
        break;
    case 2:
        text_2 = &team_names +
            (unsigned int)teams[(char)engineers[param_1].team].name * 0x14;
        the_text = (&PTR_s_Fair_0071cd30)[(char)engineers[param_1].ability];
        break;
    case 3:
        text_2 = &team_names +
            (unsigned int)teams[(char)mechanics[param_1].team].name * 0x14;
        the_text = (&PTR_s_Fair_0071cd30)[(char)mechanics[param_1].ability];
        break;
    case 4:
        text_2 = &team_names +
            (unsigned int)teams[(char)commercial_managers[param_1].team].name * 0x14;
        the_text = (&PTR_s_Fair_0071cd30)[(char)commercial_managers[param_1].ability];
        break;
    case 5:
        the_text = (&PTR_s_Fair_0071cd30)[(char)engines[param_1].quality];
        break;
    }
    text_colour = 0xb;
    i = this_height * param_1 + 0x4f;
    if (page_choice_2 != 5) {
        draw_text(text_2, panel_x + 200, i, 0);
        draw_text(the_text, 0x15d, i, 0);
    }
    else {
        draw_text(the_text, 0x1c1, i, 0);
    }
    draw_line(panel_controls[2].left, i + 0x10, panel_controls[2].right, i + 0x10, 0xe);
    if (redraw != 0) {
        show_area(0x15d, i, 200, this_height);
    }
}
