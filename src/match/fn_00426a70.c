// MATCH: exact
// Oracle function at virtual address 0x00426a70.

#include "event.h"
#include "chassis.h"
#include "team.h"

extern unsigned char event_index;
extern short page_context;
extern char newest_legal_part;
extern short minimum_weight;
extern unsigned short banned_driver_aids;
extern int DAT_006b7420;
extern int DAT_006b7584;
extern short player_team;
extern char part_count;
extern int active_control;
int load_team_drivers_page(void);
int show_pick_driver_to_hire_panel(void);
int show_staff_page(void);
unsigned char * part_name(int param_1, int param_2, unsigned int param_3, int param_4, unsigned int *param_5);
unsigned int FUN_0045bae0(int param_1, int param_2, int param_3, int param_4, int param_5);
int next_event(void);
unsigned char * newest_part(int param_1, int param_2);
int show_vacancy_panel(void);

void illegal_car_letter_page_action(void)
{
    int local_10;
    int local_c;
    int local_8;

    if (active_control == 0) {
        return;
    }
    switch(DAT_006b7584) {
    case 10:
        if (active_control == 2) {
            chassis[player_team][events[(unsigned int)event_index].values[1]].driver_aids =
                chassis[player_team][events[(unsigned int)event_index].values[1]].driver_aids &
                ~banned_driver_aids;
            for (local_10 = 0; local_10 < 0x13; local_10 = local_10 + 1) {
                part_name((int)player_team, events[(unsigned int)event_index].values[1],
                    local_10, 0, &local_8);
                if ((unsigned char)(&part_count)[local_10] - 1 == local_8) {
                    local_8 = newest_part((int)player_team, local_10);
                }
                if (*(char *)((int)&newest_legal_part + local_10) < local_8) {
                    local_c = newest_part((int)player_team, local_10);
                    if (*(char *)((int)&newest_legal_part + local_10) < local_c) {
                        local_c = (int)*(char *)((int)&newest_legal_part + local_10);
                    }
                    teams[player_team].mechanics.available =
                        teams[player_team].mechanics.available + 10;
                    FUN_0045bae0((int)player_team,
                        events[(unsigned int)event_index].values[1], local_10, local_c
                        , 0);
                }
            }
            if (chassis[player_team][events[(unsigned int)event_index].values[1]].weight < minimum_weight) {
                chassis[player_team][events[(unsigned int)event_index].values[1]].ballast =
                    (minimum_weight -
                    chassis[player_team][events[(unsigned int)event_index].values[1]].weight) +
                    chassis[player_team][events[(unsigned int)event_index].values[1]].ballast;
            }
        }
        next_event();
        return;
    case 0x49:
    case 0x4a:
        load_team_drivers_page();
        return;
    case 0x4c:
        load_team_drivers_page();
        show_pick_driver_to_hire_panel();
        return;
    }

    if (page_context == 10) {
        show_vacancy_panel();
    }
    else {
        switch(DAT_006b7420) {
        case 8:
            load_team_drivers_page();
            break;
        case 10:
            next_event();
            break;
        default:
            show_staff_page();
            break;
        }
    }
}
