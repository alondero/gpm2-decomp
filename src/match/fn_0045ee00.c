// MATCH: exact
// Oracle function at virtual address 0x0045ee00.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "team.h"

extern int page_choice_1;
extern unsigned char team_names;
extern int panel_y;
extern unsigned char text_buffer;
extern char text_colour;
extern int panel_x;
extern int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int sprintf();

void FUN_0045ee00(unsigned int param_1, int redraw)
{
    int team;
    int this_format;
    int format_2;
    char this_text [40];

    if (redraw != 0) {
        shade_area(panel_x + 0x14, param_1 * 0x12 - -0x32 + panel_y, 0x118, 0x12, 0x700);
    }
    team = panel_controls[param_1 + 2].value;
    if (param_1 + 0 == page_choice_1) {
        text_colour = -0x24;
    }
    else {
        text_colour = 11;
    }
    draw_panel_text(&team_names + (unsigned int)teams[team].name * 0x14, 0x14,
        param_1 * 0x12 + 0x32, 0, (int)text_colour);
    if (teams[team].control == 2) {
        LoadStringA(app_instance, 0x17a5, &text_buffer, 0xff);
        this_format = (int)&text_buffer;
        sprintf(this_text, this_format);
    }
    else {
        LoadStringA(app_instance, 0x1ac4, &text_buffer, 0xff);
        format_2 = (int)&text_buffer;
        sprintf(this_text, format_2, teams[team].position + 1);
    }
    draw_panel_text(this_text, 0xeb, param_1 * 0x12 + 0x32, 0, (int)text_colour);
    if (redraw != 0) {
        show_area(panel_x + 0x14, param_1 * 0x12 - -0x32 + panel_y, 0x118, 0x12);
    }
}
