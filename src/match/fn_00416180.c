// MATCH: exact
// Oracle function at virtual address 0x00416180.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern unsigned char team_names;
extern unsigned char marked_hire_seat;
extern unsigned char chosen_seat;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern char text_colour;
extern unsigned int app_instance;
extern unsigned int panel_control_count;
int draw_panel_text();
unsigned char * driver_name(int driver);
unsigned int driver_has_next_contract(unsigned int driver);
int find_driver(unsigned int team, unsigned int seat);
int frame_controls(int first, int last, unsigned int flags);

void draw_pick_driver_to_hire_panel(void)
{
    char *this_string5;
    char *this_string4;
    char *this_string3;
    char *this_string2;
    char *this_string1;
    int inner_3;
    unsigned int team_3;
    int outer_2;
    int the_index;
    int this_coords[3];

    outer_2 = 0;
    team_3 = 0;
    this_coords[0] = 0xb4;
    this_coords[1] = 0x140;
    this_coords[2] = 0x1cc;
    frame_controls(4, panel_control_count - 1, 1);
    LoadStringA(app_instance, 0x2203, &text_buffer, 0xff);
    this_string1 = &text_buffer;
    draw_panel_text(this_string1, 0x14, 0x24, 0, 0xdc);
    LoadStringA(app_instance, 0x134, &text_buffer, 0xff);
    this_string2 = &text_buffer;
    draw_panel_text(this_string2, 0xb4, 0x24, 0, 0xdc);
    LoadStringA(app_instance, 0x135, &text_buffer, 0xff);
    this_string3 = &text_buffer;
    draw_panel_text(this_string3, 0x140, 0x24, 0, 0xdc);
    LoadStringA(app_instance, 0x136, &text_buffer, 0xff);
    this_string4 = &text_buffer;
    draw_panel_text(this_string4, 0x1cc, 0x24, 0, 0xdc);
    goto outer_test;
outer_increment:
    outer_2++;
outer_test:
    if (((int)panel_control_count - 4 + 0) > outer_2) {
        team_3 = panel_controls[outer_2 + 4].value;
        if (chosen_seat == team_3) {
            text_colour = 'd';
        }
        else {
            text_colour = -0x24;
        }
        draw_panel_text(&team_names + (unsigned int)teams[team_3].name * 0x14, 0x14,
            panel_controls[outer_2 + 4].top - panel_y, 0, (int)text_colour);
        for (inner_3 = 0; inner_3 < 3; inner_3++) {
            if ((marked_hire_seat == inner_3) && (chosen_seat == team_3)) {
                text_colour = -0x24;
            }
            else {
                text_colour = 11;
            }
            the_index = find_driver(team_3, inner_3) - 1;
            if (0 <= the_index) {
                if (driver_has_next_contract(the_index) != 0) {
                    text_colour = -0x20;
                }
            }
            if (0 <= the_index) {
                draw_panel_text(driver_name(the_index), this_coords[inner_3],
                    panel_controls[outer_2 + 4].top - panel_y, 0,
                    (int)text_colour);
            }
            else {
                LoadStringA(app_instance, 0x125c, &text_buffer, 0xff);
                this_string5 = &text_buffer;
                draw_panel_text(this_string5, this_coords[inner_3],
                    panel_controls[outer_2 + 4].top - panel_y, 0, (int)text_colour);
            }
        }
        goto outer_increment;
    }
}
