// MATCH: exact
// Oracle function at virtual address 0x00415b20.

#include "driver.h"
#include "team.h"

extern int network_player;
extern int network_mode;
extern int page_choice_2;
extern char DAT_0069ec20;
extern char unsaved_changes;
extern unsigned char DAT_006b7588;
extern short player_team;
extern int panel_control;
int close_panel(int param_1);
int refresh_panel();
int draw_driver_new_role_panel(void);
int FUN_0042b430(void);
int find_driver(unsigned int param_1, unsigned int param_2);
int show_page_busy(int a1);
int show_page(int a1);
int FUN_005022a0(int param_1, int param_2, int param_3);

void driver_new_role_panel_action(void)
{
    struct {
        int first;
        int second;
    } f;
#define first f.first
#define second f.second

    switch(panel_control) {
    case 0:
        if (DAT_006b7588 == page_choice_2) {
            close_panel(0);
            if (network_mode != 0) {
                show_page(0);
            }
        }
        else {
            unsaved_changes = 1;
            close_panel(4);
            first = *(unsigned int *)(&DAT_0069ec20 + (int)player_team * 0xe78 + (page_choice_2 + 0x40000000 - 0x40000000) * 4);
            *(unsigned int *)(&DAT_0069ec20 + (int)player_team * 0xe78 + (page_choice_2 + 0x40000000 - 0x40000000) * 4) =
                teams[(int)player_team].insurance_policy[(unsigned int)DAT_006b7588];
            teams[(int)player_team].insurance_policy[(unsigned int)DAT_006b7588] = first;
            first = find_driver((int)player_team, DAT_006b7588) - 1;
            second = find_driver((int)player_team, page_choice_2) - 1;
            drivers[second].seat = DAT_006b7588;
            drivers[first].seat = (unsigned char)page_choice_2;
            if ((int)(unsigned int)DAT_006b7588 < (int)page_choice_2) {
                if ((char)drivers[second].morale < 4) {
                    drivers[second].morale++;
                }
                if (0 < (char)drivers[first].morale) {
                    (drivers[first].morale)--;
                }
            }
            else {
                if ((char)drivers[first].morale < 4) {
                    drivers[first].morale++;
                }
                if (0 < (char)drivers[second].morale) {
                    (drivers[second].morale)--;
                }
            }
            if (((char)drivers[first].morale < 0) ||
                ('\n' < (char)drivers[first].morale)) {
                drivers[first].morale = 0;
            }
            else if (4 < (char)drivers[first].morale) {
                drivers[first].morale = 4;
            }
            if (network_mode != 0) {
                if (network_player != 0) {
                }
            }
            FUN_005022a0(first, 0xb, 1);
            FUN_005022a0(second, 0xb, 0xffffffff);
            FUN_0042b430();
            show_page_busy(0);
        }
        break;
    default:
        if ((panel_control != 3) || (find_driver((int)player_team, 2) != 0)) {
            DAT_006b7588 = panel_control - 1;
            draw_driver_new_role_panel();
            refresh_panel();
        }
        break;
    }
}
