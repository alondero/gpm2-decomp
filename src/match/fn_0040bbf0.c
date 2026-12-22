// MATCH: exact
// Oracle function at virtual address 0x0040bbf0.

#include "team.h"

extern short DAT_006dc7e0;
int FUN_0040d760(void);

void FUN_0040bbf0(void)
{
    int found;

    found = 0;
    do {
        ++DAT_006dc7e0;
        if ((int)(short)DAT_006dc7e0 == 0xd) {
            DAT_006dc7e0 = 0;
        }
        if ((unsigned int)teams[(int)(short)DAT_006dc7e0].control == 1) {
            found = 1;
        }
    } while (found == 0);
    FUN_0040d760();
}
