// MATCH: exact
// Oracle function at virtual address 0x005134f0.

#include "car.h"

extern unsigned char DAT_0054e124[];
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern unsigned char DAT_0066dc37;
extern char DAT_0067db2b;
int FUN_0050bb50();

int FUN_005134f0(int player, int slot)
{
    int pp;
    int mm;

    mm = player * 3 + slot;
    pp = FUN_0050bb50(player, slot);
    if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
        return DAT_0054e124[slot];
        goto ret1;
    }
    if (DAT_0067db2b != 0 || DAT_0066dc37 != 5) {
        if (DAT_0066dc37 < 5) {
            if (pp + 0 != slot) {
                if (cars[player * 3 + pp].state == 0x8d) {
                    goto ret1;
                }
            }
        }
        return 0;
    }
ret1:
    return 1;
}
