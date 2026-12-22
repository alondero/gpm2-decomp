// MATCH: exact
// Oracle function at virtual address 0x004279b0.

#include "driver.h"
#include "team.h"

int FUN_004417d0(unsigned int param_1, unsigned int param_2);

int FUN_004279b0(void)
{
    struct {
        int index;
        int best_index;
        int result;
        int best_value;
    } f;

    f.best_value = 0x7fff;
    for (f.index = 0; f.index < 0xd; f.index = f.index + 1) {
        if (teams[f.index].control == 0) {
            if ((int)(unsigned int)drivers[FUN_004417d0(f.index, 0) - 1].season_points <
                (int)(unsigned int)(unsigned short)f.best_value) {
                if (FUN_004417d0(f.index, 2) != 0) {
                    f.best_value = (unsigned int)drivers[FUN_004417d0(f.index, 0) - 1].season_points;
                    f.best_index = f.index;
                }
            }
        }
    }
    f.result = FUN_004417d0(f.best_index, 2) - 1;
    return f.result;
}
