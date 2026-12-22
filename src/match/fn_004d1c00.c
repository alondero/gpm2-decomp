// MATCH: exact
// Oracle function at virtual address 0x004d1c00.

#include "chassis.h"
#include "driver.h"

extern unsigned char DAT_006ac4d3;
extern unsigned char DAT_006b4809;
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
unsigned int FUN_004d1cb0(unsigned int param_1, int param_2, int param_3);

void FUN_004d1c00(int param_1, int param_2)
{
    struct {
        int loop;
        int value;
        int index;
    } s;

    s.index = FUN_004417d0(param_1, param_2);
    if (s.index-- != 0) {
        s.value = (char)drivers[s.index].quickness;
        for (s.loop = 0; s.loop < 4; s.loop = s.loop + 1) {
            (&DAT_006b4809)[(param_2 + 0) * 0x90 + param_1 * 0x1b0 + s.loop] =
                FUN_004d1cb0(DAT_006ac4d3, s.value, s.loop);
        }
    }
}
