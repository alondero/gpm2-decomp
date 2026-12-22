// MATCH: exact
// Oracle function at virtual address 0x00416180.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern unsigned char team_names;
extern unsigned char DAT_006b7575;
extern unsigned char DAT_006b7588;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern char text_colour;
extern unsigned int app_instance;
extern unsigned int panel_control_count;
int draw_panel_text();
unsigned char * driver_name(int param_1);
unsigned int driver_has_next_contract(unsigned int param_1);
int find_driver(unsigned int param_1, unsigned int param_2);
int frame_controls(int param_1, int param_2, unsigned int param_3);

void draw_pick_driver_to_hire_panel(void)
{
    struct frame {
        char *string5;
        char *string4;
        char *string3;
        char *string2;
        char *string1;
        int inner;
        unsigned int team;
        int outer;
        int index;
        int coords [3];
    } f;

    f.outer = 0;
    f.team = 0;
    f.coords[0] = 0xb4;
    f.coords[1] = 0x140;
    f.coords[2] = 0x1cc;
    frame_controls(4, panel_control_count - 1, 1);
    LoadStringA(app_instance, 0x2203, &text_buffer, 0xff);
    f.string1 = &text_buffer;
    draw_panel_text(f.string1, 0x14, 0x24, 0, 0xdc);
    LoadStringA(app_instance, 0x134, &text_buffer, 0xff);
    f.string2 = &text_buffer;
    draw_panel_text(f.string2, 0xb4, 0x24, 0, 0xdc);
    LoadStringA(app_instance, 0x135, &text_buffer, 0xff);
    f.string3 = &text_buffer;
    draw_panel_text(f.string3, 0x140, 0x24, 0, 0xdc);
    LoadStringA(app_instance, 0x136, &text_buffer, 0xff);
    f.string4 = &text_buffer;
    draw_panel_text(f.string4, 0x1cc, 0x24, 0, 0xdc);
    goto outer_test;
outer_increment:
    f.outer++;
outer_test:
    if (((int)panel_control_count - 4 + 0) > f.outer) {
        f.team = panel_controls[f.outer + 4].value;
        if (DAT_006b7588 == f.team) {
            text_colour = 'd';
        }
        else {
            text_colour = -0x24;
        }
        draw_panel_text(&team_names + (unsigned int)teams[f.team].name * 0x14, 0x14,
            panel_controls[f.outer + 4].top - panel_y, 0, (int)text_colour);
        for (f.inner = 0; f.inner < 3; f.inner++) {
            if ((DAT_006b7575 == f.inner) && (DAT_006b7588 == f.team)) {
                text_colour = -0x24;
            }
            else {
                text_colour = 11;
            }
            f.index = find_driver(f.team, f.inner) - 1;
            if (0 <= f.index) {
                if (driver_has_next_contract(f.index) != 0) {
                    text_colour = -0x20;
                }
            }
            if (0 <= f.index) {
                draw_panel_text(driver_name(f.index), f.coords[f.inner],
                    panel_controls[f.outer + 4].top - panel_y, 0,
                    (int)text_colour);
            }
            else {
                LoadStringA(app_instance, 0x125c, &text_buffer, 0xff);
                f.string5 = &text_buffer;
                draw_panel_text(f.string5, f.coords[f.inner],
                    panel_controls[f.outer + 4].top - panel_y, 0, (int)text_colour);
            }
        }
        goto outer_increment;
    }
}
