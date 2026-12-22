// MATCH: exact
// Oracle function at virtual address 0x004a1d00.

#include "car.h"

extern int unused_0;
extern short race_team;
extern short focus_car;
extern unsigned short race_flags;
extern short race_seat;
int team_car(int param_1, int param_2);
int next_running_seat(unsigned int param_1, int param_2);

void show_next_car(void)
{
    struct {
        int original;
        int first;
        int second;
        int next;
        int third;
        int current;
    } frame;

    frame.next = (int)race_seat;
    frame.current = (int)focus_car;
    frame.original = (int)focus_car;
    focus_car = -1;
    frame.next = frame.next + 1;
    if (frame.next == 3) {
        frame.next = 0;
    }
    else if ((frame.next == 2) && ((race_flags & 8) == 0)) {
        frame.first = team_car(2, (int)race_team);
        frame.second = team_car(0, (int)race_team);
        frame.third = team_car(1, (int)race_team);
        if ((int)(&focus_car)[0] != frame.second) {
            if (((int)focus_car != frame.third) &&
                (((cars[frame.second].status < 8) &&
                (cars[frame.third].status < 8)) ||
                (8 <= cars[frame.first].status))) {
                frame.next = 0;
            }
        }
    network_candidate_done:
        ;
    }
    frame.next = next_running_seat((int)race_team, frame.next);
    frame.current = team_car(frame.next, (int)race_team);
    if (frame.current == -1) {
        focus_car = (short)frame.original;
    }
    else {
        focus_car = (short)frame.current;
        race_seat = (short)frame.next;
    }
}
