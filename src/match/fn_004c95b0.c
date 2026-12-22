// MATCH: exact
// Oracle function at virtual address 0x004c95b0.

#include "chassis.h"

extern int unused_0;
extern char newest_legal_part[];
extern char part_count[];
extern int fitted_part();
extern int car_parts_cost();
extern int book_payment();
extern int fit_legal_driver_aids();
extern int newest_part();
extern int order_computer_teams();
extern int set_ideal_suspension();
extern int memcpy();
extern int rand();

void give_teams_parts(void)
{
    int the_part;
    int i;
    int teams_p;
    int the_component;
    int the_team;
    int local_8;
    char local_9[16];

    teams_p = (int)local_9;
    i = 0;
    local_8 = order_computer_teams(teams_p);
    for (i = 0; local_8 >= i; i++) {
        the_team = *(unsigned char *)(teams_p);
        teams_p++;
        for (the_component = 0; the_component < 0x13; the_component++) {
            if (i < 3) {
                the_part = *(unsigned char *)(part_count + the_component);
                if (rand() * 0xa / 0x7fff == 1) {
                    the_part -= rand() * 3 / 0x7fff;
                }
            }
            else {
                if (i < 6) {
                    the_part = *(unsigned char *)(part_count + the_component);
                    if (rand() * 2 / 0x7fff == 1) {
                        the_part -= rand() * 5 / 0x7fff;
                    }
                }
                else {
                    if (i < 0xb) {
                        the_part = *(unsigned char *)(part_count + the_component) - rand() * 7 / 0x7fff;
                    }
                    else {
                        the_part = *(unsigned char *)(part_count + the_component) - rand() * 6 / 0x7fff;
                    }
                }
            }
            if (*(char *)(newest_legal_part + the_component) < the_part) {
                the_part = *(char *)(newest_legal_part + the_component);
            }
            else {
                if (the_part < 0) {
                    the_part = 0;
                }
            }
            if (newest_part(the_team, the_component) < the_part) {
                the_part = newest_part(the_team, the_component);
            }
            fitted_part(the_team, 0, the_component, the_part, 1);
        }
        fit_legal_driver_aids(the_team, 0);
        memcpy((int)(chassis[the_team][1].part), (int)(chassis[the_team]), 0x90);
        memcpy((int)(chassis[the_team][2].part), (int)(chassis[the_team]), 0x90);
        set_ideal_suspension(the_team, 0);
        set_ideal_suspension(the_team, 1);
        set_ideal_suspension(the_team, 2);
        book_payment(the_team, 0xf, car_parts_cost(the_team, 0) * 3);
    }
}
