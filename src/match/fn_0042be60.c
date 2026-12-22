// MATCH: exact
// Oracle function at virtual address 0x0042be60.

#include "driver.h"

extern unsigned char DAT_006adb2b;
int rand();

void FUN_0042be60(void)
{
    struct {
        int i;
        int experience;
        int j;
    } s;

    for (s.i = 0; s.i < 0x1e; s.i = s.i + 1) {
        if (drivers[s.i + 48].races == 0) {
            s.experience = (int)(char)drivers[s.i + 48].experience;
            for (s.j = 0; s.j < 0xc; s.j = s.j + 1) {
                (&DAT_006adb2b)[s.j + (s.i + 0x30) * 0xae] = (char)((rand() << 2) / 0x7fff);
            }
            drivers[s.i + 48].experience = s.experience;
        }
    }
}
