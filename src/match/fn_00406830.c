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
int draw_text(unsigned char *text, int x, int y, int font);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int FUN_0046f310(int control, unsigned int text_x, unsigned int text, unsigned int param_4);

void draw_panel_control(int control, int flags)
{
    struct frame {
        int i;
        int y;
        int tiles;
        int x;
        int picture;
        int x_2;
        unsigned int local_c;
        unsigned int local_8;
    } f;

    f.x = panel_controls[control].left;
    f.y = panel_controls[control].top;
    f.tiles = panel_controls[control].tiles;
    f.x_2 = f.x;
    f.local_8 = 0;
    f.local_c = 0;
    if ((control == -1) || ((DAT_006e575c[control * 0x40] & 1) == 1)) return;
    if (((panel_controls[control].type != 4) &&
        (panel_controls[control].type != 9)) &&
        (panel_controls[control].type != 10)) {
        if ((flags & 0x40) != 0) {
            f.picture = panel_controls[control].pressed_picture;
            f.local_8 = 1;
            f.local_c = 1;
        }
        else {
            f.picture = panel_controls[control].picture;
        }
        if (((panel_controls[control].type == 8) ||
            (panel_controls[control].type == 0x10)) ||
            (panel_controls[control].type == 0x20)) {
            draw_shadowed_picture(f.picture, f.x, f.y, 0x14, 0x14, &DAT_006db300);
            if ((flags & 4) != 0) goto function_end;
            refresh_area(panel_controls[control].left, panel_controls[control].top,
                panel_controls[control].field_38,
                panel_controls[control].bottom + 1);
            return;
        }
        else if ((panel_controls[control].type == 2) &&
            (panel_controls[control].tiles == -2)) {
            draw_shadowed_picture(f.picture, f.x, f.y, 0x20, 0x20, &DAT_006dfb10);
            if ((flags & 4) != 0) goto function_end;
            refresh_area(panel_controls[control].left, panel_controls[control].top,
                panel_controls[control].field_38,
                panel_controls[control].bottom + 1);
            return;
        }
        else if (panel_controls[control].type == 3) {
            if ((flags & 4) != 0) {
                FUN_0046f310(control, panel_controls[control].text_x,
                    &panel_text + control * 0x32,
                    panel_controls[control].pressed_picture);
            }
            else {
                FUN_0046f310(control, panel_controls[control].text_x,
                    &panel_text + control * 0x32, panel_controls[control].pressed_picture | 2);
            }
            return;
        }
        if (panel_controls[control].field_14 == 0) {
            draw_shadowed_picture(f.picture, f.x, f.y, 0x20, 0x20, &DAT_006dfb10);
            f.picture = f.picture + 1;
            if (0 < f.tiles) {
                for (f.i = 0; f.i < f.tiles; f.i = f.i + 1) {
                    f.x = f.x + 0x20;
                    draw_shadowed_picture(f.picture, f.x, f.y, 0x20, 0x20, &DAT_006dfb10);
                }
            }
            f.picture = f.picture + 1;
            f.x = f.x + 0x20;
            draw_shadowed_picture(f.picture, f.x, f.y, 0x20, 0x20, &DAT_006dfb10);
        }
        else if (panel_controls[control].type == -0x8000) {
            draw_shadowed_picture(f.picture, f.x, f.y, 0x14, 0x14, icon_bar_pictures);
        }
        else {
            draw_shadowed_picture(f.picture, f.x, f.y, 0x3c, 0x2c, DAT_006f7374);
        }
        text_colour = 0xb;
        if (panel_controls[control].type == 2) {
            f.x_2 = f.x_2 + 0x28;
            draw_text(&panel_text + control * 0x32, f.x_2, f.y + 8, 0xb);
        }
        else {
            f.x_2 = panel_controls[control].text_x + f.local_8;
            draw_text(&panel_text + control * 0x32, f.x_2,
                panel_controls[control].top + f.local_c + 8, 0xb);
        }
        if (panel_controls[control].field_30 != 0) {
            draw_line(panel_controls[control].field_34 + f.x_2 - 1,
                panel_controls[control].top + f.local_c + 0x13,
                (panel_controls[control].field_30 | 0) +
                panel_controls[control].field_34 + f.x_2 - 1,
                panel_controls[control].top + f.local_c + 0x13, 10);
            draw_line(panel_controls[control].field_34 + f.x_2,
                panel_controls[control].top + f.local_c + 0x14,
                (panel_controls[control].field_30 | 0) +
                panel_controls[control].field_34 + f.x_2,
                panel_controls[control].top + f.local_c + 0x14, 0xb);
        }
    }
    if ((flags & 4) != 0) goto function_end;
    refresh_area(panel_controls[control].left, panel_controls[control].top,
        panel_controls[control].field_38,
        panel_controls[control].bottom + 1);
function_end:
    ;
}
