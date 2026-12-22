// MATCH: exact
// Oracle function at virtual address 0x004aa050.

#include "car.h"

extern unsigned short DAT_0061b262;
extern char session_type;
extern int active_control;
int FUN_004aa140(void);

void qualifying_times_page_action(void)
{
    int car;

    car = 0;
    if (active_control != 0) {
        session_type++;

        for (car = 0; car < 0x27; car = car + 1) {
            if ((cars[car].best_minutes == 9999) &&
                (cars[car].status < 8)) {
                cars[car].status =
                    cars[car].status + 20;
            }
        }
        DAT_0061b262 = 6;
        FUN_004aa140();
    }
}
