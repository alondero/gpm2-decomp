// MATCH: exact
// Oracle function at virtual address 0x0043ffc0.

#include "driver.h"

extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c9a0;
extern unsigned int panel_control;
extern unsigned int _DAT_0069c9a0;
int FUN_00406e20(unsigned char param_1);
int FUN_0043e580(void);
int FUN_0043fe60(unsigned int param_1, int param_2);

void FUN_0043ffc0(void)
{
    unsigned int old;

    switch (panel_control) {
    case 0:
        drivers[DAT_0069c998].country = DAT_0069c9a0;
    case 1:
        FUN_00406e20(4);
        FUN_0043e580();
        break;
    default:
        old = _DAT_0069c9a0;
        _DAT_0069c9a0 = panel_control - 2;
        FUN_0043fe60(old, 1);
        FUN_0043fe60(_DAT_0069c9a0, 1);
        break;
    }
}
