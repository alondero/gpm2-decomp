// MATCH: exact
// Oracle function at virtual address 0x004a1d00.

#include "car.h"

extern int unused_0;
extern short race_team;
extern short focus_car;
extern unsigned short race_flags;
extern short race_seat;
int team_car(int seat, int team);
int next_running_seat(unsigned int team, int seat);

void show_next_car(void)
{
    int third_9;
    int current_6;
    int the_first;
    int the_original;
    int this_second;
    int next_2;

    next_2 = (int)race_seat;
    current_6 = (int)focus_car;
    the_original = (int)focus_car;
    focus_car = -1;
    next_2 = next_2 + 1;
    if (next_2 == 3) {
        next_2 = 0;
    }
    else if ((next_2 == 2) && ((race_flags & 8) == 0)) {
        the_first = team_car(2, (int)race_team);
        this_second = team_car(0, (int)race_team);
        third_9 = team_car(1, (int)race_team);
        if ((int)focus_car != this_second) {
            if (((int)focus_car != third_9) &&
                (((cars[this_second].status < 8) &&
                (cars[third_9].status < 8)) ||
                (8 <= cars[the_first].status))) {
                next_2 = 0;
            }
        }
    network_candidate_done:
        ;
    }
    next_2 = next_running_seat((int)race_team, next_2);
    current_6 = team_car(next_2, (int)race_team);
    if (current_6 == -1) {
        focus_car = (short)the_original;
    }
    else {
        focus_car = (short)current_6;
        race_seat = (short)next_2;
    }
}
