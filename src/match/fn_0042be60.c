// MATCH: exact
// Oracle function at virtual address 0x0042be60.

#include "driver.h"

extern unsigned char DAT_006adb2b;
int rand();

void roll_new_driver_ratings(void)
{
    int j;
    int the_experience;
    int n;

    for (n = 0; n < 0x1e; n = n + 1) {
        if (drivers[n + 48].races == 0) {
            the_experience = (int)(char)drivers[n + 48].experience;
            for (j = 0; j < 0xc; j = j + 1) {
                (&DAT_006adb2b)[j + (n + 0x30) * 0xae] = (char)((rand() << 2) / 0x7fff);
            }
            drivers[n + 48].experience = the_experience;
        }
    }
}
