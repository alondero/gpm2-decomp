// MATCH: exact
// Oracle function at virtual address 0x004a8b90.

#include "team.h"

extern unsigned int page_choice_1;
int find_driver(unsigned int team, unsigned int seat);
int stop_time_limit(void);
int FUN_004a3d80(void);
int car_is_legal(int team, int seat, unsigned int *problems);
int clear_events(void);
int add_event(unsigned char kind, unsigned char team, unsigned char next);
int FUN_004c3d30(void);
int FUN_004c9870(int team, int seat);

void FUN_004a8b90(void)
{
    struct {
        int seat;
        unsigned int problems;
        int team;
        unsigned int local_c;
        int local_8;
    } s;

    s.team = 0;
    s.seat = 0;
    s.local_c = 0;
    s.local_8 = 1;
    s.problems = 0;
    clear_events();
    for (; s.team < 0xd; s.team = s.team + 1) {
        if (teams[s.team].absent == 0) {
            for (s.seat = 0; s.seat < 3; s.seat = s.seat + 1) {
                if (car_is_legal(s.team, s.seat, &s.problems) == 0) {
                    if (find_driver(s.team, s.seat) != 0) {
                        add_event(10, s.team, 2, 10, s.seat, s.problems, 0xffffffff);
                        if (teams[s.team].control == 1) {
                            s.local_8 = 0;
                        }
                        else {
                            FUN_004c9870(s.team, s.seat);
                        }
                    }
                }
            }
        }
    }
    if (s.local_8 != 0) {
        stop_time_limit();
        page_choice_1 = 0;
        FUN_004a3d80();
    }
    else {
        FUN_004c3d30();
    }
}
