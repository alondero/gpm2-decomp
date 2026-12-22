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
    struct {
        int height;
        int y;
        unsigned char *text;
        unsigned char *text_2;
    } s;

    s.height = 0x14;
    switch(page_choice_2) {
    case 1:
        s.text_2 = &team_names +
            (unsigned int)teams[(char)designers[param_1].team].name * 0x14;
        s.text = (&PTR_s_Fair_0071cd30)[(char)designers[param_1].ability];
        break;
    case 2:
        s.text_2 = &team_names +
            (unsigned int)teams[(char)engineers[param_1].team].name * 0x14;
        s.text = (&PTR_s_Fair_0071cd30)[(char)engineers[param_1].ability];
        break;
    case 3:
        s.text_2 = &team_names +
            (unsigned int)teams[(char)mechanics[param_1].team].name * 0x14;
        s.text = (&PTR_s_Fair_0071cd30)[(char)mechanics[param_1].ability];
        break;
    case 4:
        s.text_2 = &team_names +
            (unsigned int)teams[(char)commercial_managers[param_1].team].name * 0x14;
        s.text = (&PTR_s_Fair_0071cd30)[(char)commercial_managers[param_1].ability];
        break;
    case 5:
        s.text = (&PTR_s_Fair_0071cd30)[(char)engines[param_1].quality];
        break;
    }
    text_colour = 0xb;
    s.y = s.height * param_1 + 0x4f;
    if (page_choice_2 != 5) {
        draw_text(s.text_2, panel_x + 200, s.y, 0);
        draw_text(s.text, 0x15d, s.y, 0);
    }
    else {
        draw_text(s.text, 0x1c1, s.y, 0);
    }
    draw_line(panel_controls[2].left, s.y + 0x10, panel_controls[2].right, s.y + 0x10, 0xe);
    if (redraw != 0) {
        show_area(0x15d, s.y, 200, s.height);
    }
}
