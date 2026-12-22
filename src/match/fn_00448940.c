// MATCH: exact
// Oracle function at virtual address 0x00448940.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern char text_buffer;
extern char text_colour;
extern char DAT_006dfb10;
extern char ui_mode;
extern int app_instance;
extern char DAT_00716880;
extern unsigned char *country_names;
extern unsigned char *PTR_s_xxxxx_00715fc0;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);

void FUN_00448940(int control, int param_2)
{
    struct frame {
        int text;
        int i;
        int y;
        int x;
        int x_2;
        int local_10;
        int string_id;
        int control_value;
    } f;

    f.x = page_controls[control].left;
    f.y = page_controls[control].top;
    f.local_10 = ((page_controls[control].right - f.x) >> 5) - 3;
    f.control_value = page_controls[control].value;
    if (ui_mode == '\n') {
        f.x = panel_controls[control].left;
        f.y = panel_controls[control].top;
        f.local_10 = ((panel_controls[control].right - f.x) >> 5) - 3;
        f.control_value = panel_controls[control].value;
    }
    f.x_2 = f.x;
    draw_shadowed_picture(0x16, f.x, f.y, 0x20, 0x20, &DAT_006dfb10);
    f.x += 0x20;
    draw_shadowed_picture(0xc, f.x, f.y, 0x20, 0x20, &DAT_006dfb10);
    for (f.i = 0; f.i < f.local_10; f.i = f.i + 1) {
        f.x += 0x20;
        draw_shadowed_picture(0xd, f.x, f.y, 0x20, 0x20, &DAT_006dfb10);
    }
    f.x += 0x20;
    draw_shadowed_picture(0xe, f.x, f.y, 0x20, 0x20, &DAT_006dfb10);
    text_colour = 0xb;
    f.string_id = *(int *)(&DAT_00716880 + f.control_value * 4) + param_2;
    if (f.control_value == 0xf) {
        draw_text((&country_names)[param_2], f.x_2 + 0x2a, f.y + 6, 0);
    }
    else if (*(int *)(&DAT_00716880 + f.control_value * 4) == 0) {
        draw_text((&PTR_s_xxxxx_00715fc0)[param_2], f.x_2 + 0x2a, f.y + 6, 0);
    }
    else {
        LoadStringA(app_instance, f.string_id, &text_buffer, 0xff);
        f.text = (int)&text_buffer;
        draw_text(f.text, f.x_2 + 0x2a, f.y + 6, 0);
    }
}
