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
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_shadowed_picture(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);

void FUN_00448940(int param_1, int param_2)
{
    struct frame {
        int mm;
        int local_20;
        int local_1c;
        int local_18;
        int iVar1;
        int local_10;
        int string_id;
        int local_8;
    } f;

    f.local_18 = page_controls[param_1].left;
    f.local_1c = page_controls[param_1].top;
    f.local_10 = ((page_controls[param_1].right - f.local_18) >> 5) - 3;
    f.local_8 = page_controls[param_1].value;
    if (ui_mode == '\n') {
        f.local_18 = panel_controls[param_1].left;
        f.local_1c = panel_controls[param_1].top;
        f.local_10 = ((panel_controls[param_1].right - f.local_18) >> 5) - 3;
        f.local_8 = panel_controls[param_1].value;
    }
    f.iVar1 = f.local_18;
    draw_shadowed_picture(0x16, f.local_18, f.local_1c, 0x20, 0x20, &DAT_006dfb10);
    f.local_18 += 0x20;
    draw_shadowed_picture(0xc, f.local_18, f.local_1c, 0x20, 0x20, &DAT_006dfb10);
    for (f.local_20 = 0; f.local_20 < f.local_10; f.local_20 = f.local_20 + 1) {
        f.local_18 += 0x20;
        draw_shadowed_picture(0xd, f.local_18, f.local_1c, 0x20, 0x20, &DAT_006dfb10);
    }
    f.local_18 += 0x20;
    draw_shadowed_picture(0xe, f.local_18, f.local_1c, 0x20, 0x20, &DAT_006dfb10);
    text_colour = 0xb;
    f.string_id = *(int *)(&DAT_00716880 + f.local_8 * 4) + param_2;
    if (f.local_8 == 0xf) {
        draw_text((&country_names)[param_2], f.iVar1 + 0x2a, f.local_1c + 6, 0);
    }
    else if (*(int *)(&DAT_00716880 + f.local_8 * 4) == 0) {
        draw_text((&PTR_s_xxxxx_00715fc0)[param_2], f.iVar1 + 0x2a, f.local_1c + 6, 0);
    }
    else {
        LoadStringA(app_instance, f.string_id, &text_buffer, 0xff);
        f.mm = (int)&text_buffer;
        draw_text(f.mm, f.iVar1 + 0x2a, f.local_1c + 6, 0);
    }
}
