// MATCH: exact
// Oracle function at virtual address 0x004abcf0.

#include "result.h"
#include "driver.h"

extern int unused_0;
extern int DAT_0065123c;
extern int DAT_007191ec;
int play_commentary(int param_1, unsigned int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int rand();

void FUN_004abcf0(int param_1)
{
    if ((DAT_0065123c < param_1) && (DAT_007191ec == 0)) {
        if ((rand() * 7) / 0x7fff == 0) {
            if (DAT_0065123c == 0) {
                play_commentary(0x48, 0, 2, (int)(char)drivers[qualifying_times[0].driver].id, 0, 0, 0);
            }
            else {
                play_commentary(0x48, 0, 4, DAT_0065123c,
                    (int)(char)drivers[qualifying_times[DAT_0065123c].driver].id, 0, 0);
            }
            DAT_0065123c = DAT_0065123c + 1;
        }
    }
}
