// MATCH: exact
// Oracle function at virtual address 0x004abcf0.

#include "result.h"
#include "driver.h"

extern int unused_0;
extern int next_commentary_place;
extern int wanted_music;
int play_commentary(int kind, unsigned int flags, int param_3, int param_4, int param_5, int param_6, int param_7);
int rand();

void FUN_004abcf0(int param_1)
{
    if ((next_commentary_place < param_1) && (wanted_music == 0)) {
        if ((rand() * 7) / 0x7fff == 0) {
            if (next_commentary_place == 0) {
                play_commentary(0x48, 0, 2, (int)(char)drivers[qualifying_times[0].driver].id, 0, 0, 0);
            }
            else {
                play_commentary(0x48, 0, 4, next_commentary_place,
                    (int)(char)drivers[qualifying_times[next_commentary_place].driver].id, 0, 0);
            }
            next_commentary_place = next_commentary_place + 1;
        }
    }
}
