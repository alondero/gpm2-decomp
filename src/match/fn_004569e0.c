// MATCH: exact
// Oracle function at virtual address 0x004569e0.

#include "part.h"
#include "control.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern unsigned int network_player;
extern int network_mode;
extern short page_context;
extern unsigned int kept_choice;
extern int page_choice_1;
extern unsigned int page_choice_2;
extern int page_choice_3;
extern unsigned char DAT_0069f16c;
extern unsigned char unsaved_changes;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int close_panel(int flags);
int draw_team_bar(unsigned int redraw);
int load_external_part_pictures(void);
int load_internal_part_pictures(void);
int redraw_internal_part(int component, int redraw);
int redraw_external_part(int part_place, int redraw);
int draw_internal_part_row(int part, int redraw);
int fitted_part(int team, int seat, unsigned int component, int part, int mode);
int draw_chassis_weight(unsigned int team, int seat, int x, int y, int redraw);
int show_part_shelf_panel(void);
unsigned char * part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part);
unsigned int fit_part(int team, int seat, int component, int part, int show_picture);
int send_race_action(int must_be_kept, int car, int action, int param_4, int param_5);
int send_car_action(int must_be_kept, int car, int action, unsigned int param_4, unsigned int param_5);

void pick_internal_part_panel_action(void)
{
    int car_2;
    unsigned int the_part;
    unsigned int local_18;
    int control_value_2;
    unsigned int the_control_value;

    switch (panel_control) {
    case 0:
        part_name(page_choice_1, page_choice_2, page_choice_3, 0, &the_part);
        if (fit_part(page_choice_1, page_choice_2, page_choice_3, the_part, 1) == 0) {
            fitted_part(page_choice_1, page_choice_2, page_choice_3, kept_choice, 1);
        }
        else {
            unsaved_changes = 1;
            if ((network_mode != 0) && ((network_player != 0) && (page_context == 5))) {
                car_2 = page_choice_1 * 3 + page_choice_2;
                send_race_action(0, car_2, 6, page_choice_3, the_part);
            }
            else {
                if ((network_mode != 0) && (page_context == 0)) {
                    car_2 = page_choice_1 * 3 + page_choice_2;
                    send_car_action(0, car_2, 0xc9, page_choice_3, the_part);
                }
            }
        }
        close_panel(0);
        if (0xb <= page_choice_3) {
            load_external_part_pictures();
            redraw_external_part(page_choice_3 - 0xb, 1);
            draw_chassis_weight(page_choice_1, page_choice_2, 0x191, 0x19b, 1);
        }
        else {
            load_internal_part_pictures();
            redraw_internal_part(page_choice_3, 1);
            draw_chassis_weight(page_choice_1, page_choice_2, 0x191, 0x19b, 1);
        }
        draw_team_bar(1);
        break;
    case 1:
        fitted_part(page_choice_1, page_choice_2, page_choice_3, kept_choice, 1);
        close_panel(0);
        break;
    case 2:
        close_panel(4);
        show_part_shelf_panel();
        break;
    default:
        if (ui_mode == '\n') {
            control_value_2 = panel_controls[panel_control].value;
        }
        else {
            control_value_2 = page_controls[active_control].value;
        }
        if (parts[page_choice_3 * 0x10 + control_value_2].cost >= 0) {
            the_part = fitted_part(page_choice_1, page_choice_2, page_choice_3, 0xffffffff, 2);
            if (ui_mode == '\n') {
                the_control_value = panel_controls[panel_control].value;
            }
            else {
                the_control_value = page_controls[active_control].value;
            }
            if (the_control_value != the_part) {
                fitted_part(page_choice_1, page_choice_2, page_choice_3, 0xffffffff, 1);
                car_2 = 0;
                while ((car_2 < 0x10 &&
                    ((unsigned char)(&DAT_0069f16c)[(page_choice_1 * 0xe78 + car_2 + 0x40000000 - 0x40000000) + page_choice_3 * 0x10] !=
                    the_part))) {
                    car_2 = car_2 + 1;
                }
                draw_internal_part_row(car_2, 1);
                if (ui_mode == '\n') {
                    local_18 = panel_controls[panel_control].value;
                }
                else {
                    local_18 = page_controls[active_control].value;
                }
                fitted_part(page_choice_1, page_choice_2, page_choice_3, local_18, 1);
                draw_internal_part_row(panel_control - 3, 1);
            }
        }
        break;
    }
}
