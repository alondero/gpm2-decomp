// MATCH: exact
// Oracle function at virtual address 0x004569e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "part.h"
#include "control.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_0;
extern unsigned int network_player;
extern int network_mode;
extern short page_context;
extern unsigned int DAT_0068040c;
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
int FUN_00453a20(void);
int FUN_00453b20(void);
int FUN_00454760(int component, int redraw);
int FUN_004548b0(int param_1, int redraw);
int FUN_00456520(int part, int redraw);
int fitted_part(int team, int seat, unsigned int component, int part, int mode);
int draw_chassis_weight(unsigned int team, int seat, int x, int y, int redraw);
int show_part_shelf_panel(void);
unsigned char * part_name(int team, int seat, unsigned int component, int param_4, unsigned int *part);
unsigned int FUN_0045bae0(int team, int seat, int component, int param_4, int param_5);
int send_race_action(int param_1, int car, int action, int param_4, int param_5);
int send_car_action(int param_1, int car, int action, unsigned int param_4, unsigned int param_5);

void pick_internal_part_panel_action(void)
{
    struct {
        unsigned int local_18;
        unsigned int control_value;
        int control_value_2;
        int car;
        unsigned int part;
    } s;

    switch (panel_control) {
    case 0:
        part_name(page_choice_1, page_choice_2, page_choice_3, 0, &s.part);
        if (FUN_0045bae0(page_choice_1, page_choice_2, page_choice_3, s.part, 1) == 0) {
            fitted_part(page_choice_1, page_choice_2, page_choice_3, DAT_0068040c, 1);
        }
        else {
            unsaved_changes = 1;
            if ((network_mode != 0) && ((network_player != 0) && (page_context == 5))) {
                s.car = page_choice_1 * 3 + page_choice_2;
                send_race_action(0, s.car, 6, page_choice_3, s.part);
            }
            else {
                if ((network_mode != 0) && (page_context == 0)) {
                    s.car = page_choice_1 * 3 + page_choice_2;
                    send_car_action(0, s.car, 0xc9, page_choice_3, s.part);
                }
            }
        }
        close_panel(0);
        if (0xb <= page_choice_3) {
            FUN_00453a20();
            FUN_004548b0(page_choice_3 - 0xb, 1);
            draw_chassis_weight(page_choice_1, page_choice_2, 0x191, 0x19b, 1);
        }
        else {
            FUN_00453b20();
            FUN_00454760(page_choice_3, 1);
            draw_chassis_weight(page_choice_1, page_choice_2, 0x191, 0x19b, 1);
        }
        draw_team_bar(1);
        break;
    case 1:
        fitted_part(page_choice_1, page_choice_2, page_choice_3, DAT_0068040c, 1);
        close_panel(0);
        break;
    case 2:
        close_panel(4);
        show_part_shelf_panel();
        break;
    default:
        if (ui_mode == '\n') {
            s.control_value_2 = panel_controls[panel_control].value;
        }
        else {
            s.control_value_2 = page_controls[active_control].value;
        }
        if (parts[page_choice_3 * 0x10 + s.control_value_2].cost >= 0) {
            s.part = fitted_part(page_choice_1, page_choice_2, page_choice_3, 0xffffffff, 2);
            if (ui_mode == '\n') {
                s.control_value = panel_controls[panel_control].value;
            }
            else {
                s.control_value = page_controls[active_control].value;
            }
            if (s.control_value != (s.part + 0)) {
                fitted_part(page_choice_1, page_choice_2, page_choice_3, 0xffffffff, 1);
                s.car = 0;
                while ((s.car < 0x10 &&
                    ((unsigned char)(&DAT_0069f16c)[(page_choice_1 * 0xe78 + s.car + 0x40000000 - 0x40000000) + page_choice_3 * 0x10] !=
                    s.part))) {
                    s.car = s.car + 1;
                }
                FUN_00456520(s.car, 1);
                if (ui_mode == '\n') {
                    s.local_18 = panel_controls[panel_control].value;
                }
                else {
                    s.local_18 = page_controls[active_control].value;
                }
                fitted_part(page_choice_1, page_choice_2, page_choice_3, s.local_18, 1);
                FUN_00456520(panel_control - 3, 1);
            }
        }
        break;
    }
}
