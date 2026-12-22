// MATCH: exact
// Oracle function at virtual address 0x00448940.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern char text_buffer;
extern char text_colour;
extern char panel_pictures;
extern char ui_mode;
extern int app_instance;
extern char drop_down_menu_strings;
extern unsigned char *country_names;
extern unsigned char *short_rating_bars;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);

void draw_drop_down_button(int control, int param_2)
{
    int i;
    int x_9;
    int text_4;
    int the_control_value;
    int the_string_id;
    int j;
    int k;
    int local_1;

    i = page_controls[control].left;
    j = page_controls[control].top;
    local_1 = ((page_controls[control].right - i) >> 5) - 3;
    the_control_value = page_controls[control].value;
    if (ui_mode == '\n') {
        i = panel_controls[control].left;
        j = panel_controls[control].top;
        local_1 = ((panel_controls[control].right - i) >> 5) - 3;
        the_control_value = panel_controls[control].value;
    }
    x_9 = i;
    draw_shadowed_picture(0x16, i, j, 0x20, 0x20, &panel_pictures);
    i += 0x20;
    draw_shadowed_picture(0xc, i, j, 0x20, 0x20, &panel_pictures);
    for (k = 0; k < local_1; k = k + 1) {
        i += 0x20;
        draw_shadowed_picture(0xd, i, j, 0x20, 0x20, &panel_pictures);
    }
    i += 0x20;
    draw_shadowed_picture(0xe, i, j, 0x20, 0x20, &panel_pictures);
    text_colour = 0xb;
    the_string_id = *(int *)(&drop_down_menu_strings + the_control_value * 4) + param_2;
    if (the_control_value == 0xf) {
        draw_text((&country_names)[param_2], x_9 + 0x2a, j + 6, 0);
    }
    else if (*(int *)(&drop_down_menu_strings + the_control_value * 4) == 0) {
        draw_text((&short_rating_bars)[param_2], x_9 + 0x2a, j + 6, 0);
    }
    else {
        LoadStringA(app_instance, the_string_id, &text_buffer, 0xff);
        text_4 = (int)&text_buffer;
        draw_text(text_4, x_9 + 0x2a, j + 6, 0);
    }
}
