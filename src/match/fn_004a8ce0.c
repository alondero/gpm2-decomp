// MATCH: exact
// Oracle function at virtual address 0x004a8ce0.

#include "team.h"

extern unsigned int page_choice_1;
int find_driver(unsigned int team, unsigned int seat);
int stop_time_limit(void);
int FUN_004a3d80(void);
int car_is_legal(int team, int seat, unsigned int *problems);
int clear_events(void);
int add_event(unsigned char kind, unsigned char team, unsigned char next);
int start_events(void);

void FUN_004a8ce0(int team)
{
    int result_2;
    int this_offer;
    int this_part;

    result_2 = 1;
    this_offer = 0;
    clear_events();
    if ((unsigned int)teams[team].absent == 0) {
        for (this_part = 0; this_part < 3; this_part = this_part + 1) {
            if (car_is_legal(team, this_part, (unsigned int *)&this_offer) == 0) {
                if (find_driver(team, this_part) != 0) {
                    add_event(10, team, 2, 10, this_part, this_offer, 0xffffffff);
                    result_2 = 0;
                }
            }
        }
    }
    if (result_2 != 0) {
        stop_time_limit();
        page_choice_1 = 0;
        FUN_004a3d80();
    }
    else {
        start_events();
    }
}
