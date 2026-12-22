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
    struct {
        int part;
        int offer;
        int result;
    } f;

    f.result = 1;
    f.offer = 0;
    clear_events();
    if ((unsigned int)teams[team].absent == 0) {
        for (f.part = 0; f.part < 3; f.part = f.part + 1) {
            if (car_is_legal(team, f.part, (unsigned int *)&f.offer) == 0) {
                if (find_driver(team, f.part) != 0) {
                    add_event(10, team, 2, 10, f.part, f.offer, 0xffffffff);
                    f.result = 0;
                }
            }
        }
    }
    if (f.result != 0) {
        stop_time_limit();
        page_choice_1 = 0;
        FUN_004a3d80();
    }
    else {
        start_events();
    }
}
