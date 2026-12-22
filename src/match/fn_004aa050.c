// MATCH: exact
// Oracle function at virtual address 0x004aa050.

#include "car.h"

extern unsigned short DAT_0061b262;
extern char session_type;
extern int active_control;
int FUN_004aa140(void);

void qualifying_times_page_action(void)
{
    int local_8;

    local_8 = 0;
    if (active_control != 0) {
        session_type++;

        for (local_8 = 0; local_8 < 0x27; local_8 = local_8 + 1) {
            if ((cars[local_8].best_minutes == 9999) &&
                (cars[local_8].status < 8)) {
                cars[local_8].status =
                    cars[local_8].status + 20;
            }
        }
        DAT_0061b262 = 6;
        FUN_004aa140();
    }
}
