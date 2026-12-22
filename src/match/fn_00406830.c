// MATCH: exact
// Oracle function at virtual address 0x00406830.

#include "control.h"

extern char DAT_006db300;
extern char text_colour;
extern char panel_text;
extern char DAT_006dfb10;
extern char DAT_006e575c[];
extern int icon_bar_pictures;
extern int DAT_006f7374;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_line(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int draw_shadowed_picture(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
int refresh_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0046f310(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void draw_panel_control(int param_1, int param_2)
{
    struct frame {
        int local_24;
        int iVar1;
        int iVar2;
        int local_10;
        int local_14;
        int local_18;
        unsigned int local_c;
        unsigned int local_8;
    } f;

    f.local_10 = panel_controls[param_1].left;
    f.iVar1 = panel_controls[param_1].top;
    f.iVar2 = panel_controls[param_1].tiles;
    f.local_18 = f.local_10;
    f.local_8 = 0;
    f.local_c = 0;
    if ((param_1 == -1) || ((DAT_006e575c[param_1 * 0x40] & 1) == 1)) return;
    if (((panel_controls[param_1].type != 4) &&
        (panel_controls[param_1].type != 9)) &&
        (panel_controls[param_1].type != 10)) {
        if ((param_2 & 0x40) != 0) {
            f.local_14 = panel_controls[param_1].pressed_picture;
            f.local_8 = 1;
            f.local_c = 1;
        }
        else {
            f.local_14 = panel_controls[param_1].picture;
        }
        if (((panel_controls[param_1].type == 8) ||
            (panel_controls[param_1].type == 0x10)) ||
            (panel_controls[param_1].type == 0x20)) {
            draw_shadowed_picture(f.local_14, f.local_10, f.iVar1, 0x14, 0x14, &DAT_006db300);
            if ((param_2 & 4) != 0) goto function_end;
            refresh_area(panel_controls[param_1].left, panel_controls[param_1].top,
                panel_controls[param_1].field_38,
                panel_controls[param_1].bottom + 1);
            return;
        }
        else if ((panel_controls[param_1].type == 2) &&
            (panel_controls[param_1].tiles == -2)) {
            draw_shadowed_picture(f.local_14, f.local_10, f.iVar1, 0x20, 0x20, &DAT_006dfb10);
            if ((param_2 & 4) != 0) goto function_end;
            refresh_area(panel_controls[param_1].left, panel_controls[param_1].top,
                panel_controls[param_1].field_38,
                panel_controls[param_1].bottom + 1);
            return;
        }
        else if (panel_controls[param_1].type == 3) {
            if ((param_2 & 4) != 0) {
                FUN_0046f310(param_1, panel_controls[param_1].text_x,
                    &panel_text + param_1 * 0x32,
                    panel_controls[param_1].pressed_picture);
            }
            else {
                FUN_0046f310(param_1, panel_controls[param_1].text_x,
                    &panel_text + param_1 * 0x32, panel_controls[param_1].pressed_picture | 2);
            }
            return;
        }
        if (panel_controls[param_1].field_14 == 0) {
            draw_shadowed_picture(f.local_14, f.local_10, f.iVar1, 0x20, 0x20, &DAT_006dfb10);
            f.local_14 = f.local_14 + 1;
            if (0 < f.iVar2) {
                for (f.local_24 = 0; f.local_24 < f.iVar2; f.local_24 = f.local_24 + 1) {
                    f.local_10 = f.local_10 + 0x20;
                    draw_shadowed_picture(f.local_14, f.local_10, f.iVar1, 0x20, 0x20, &DAT_006dfb10);
                }
            }
            f.local_14 = f.local_14 + 1;
            f.local_10 = f.local_10 + 0x20;
            draw_shadowed_picture(f.local_14, f.local_10, f.iVar1, 0x20, 0x20, &DAT_006dfb10);
        }
        else if (panel_controls[param_1].type == -0x8000) {
            draw_shadowed_picture(f.local_14, f.local_10, f.iVar1, 0x14, 0x14, icon_bar_pictures);
        }
        else {
            draw_shadowed_picture(f.local_14, f.local_10, f.iVar1, 0x3c, 0x2c, DAT_006f7374);
        }
        text_colour = 0xb;
        if (panel_controls[param_1].type == 2) {
            f.local_18 = f.local_18 + 0x28;
            draw_text(&panel_text + param_1 * 0x32, f.local_18, f.iVar1 + 8, 0xb);
        }
        else {
            f.local_18 = panel_controls[param_1].text_x + f.local_8;
            draw_text(&panel_text + param_1 * 0x32, f.local_18,
                panel_controls[param_1].top + f.local_c + 8, 0xb);
        }
        if (panel_controls[param_1].field_30 != 0) {
            draw_line(panel_controls[param_1].field_34 + f.local_18 - 1,
                panel_controls[param_1].top + f.local_c + 0x13,
                (panel_controls[param_1].field_30 | 0) +
                panel_controls[param_1].field_34 + f.local_18 - 1,
                panel_controls[param_1].top + f.local_c + 0x13, 10);
            draw_line(panel_controls[param_1].field_34 + f.local_18,
                panel_controls[param_1].top + f.local_c + 0x14,
                (panel_controls[param_1].field_30 | 0) +
                panel_controls[param_1].field_34 + f.local_18,
                panel_controls[param_1].top + f.local_c + 0x14, 0xb);
        }
    }
    if ((param_2 & 4) != 0) goto function_end;
    refresh_area(panel_controls[param_1].left, panel_controls[param_1].top,
        panel_controls[param_1].field_38,
        panel_controls[param_1].bottom + 1);
function_end:
    ;
}
