// MATCH: exact
// Oracle function at virtual address 0x004a41b0.

#include "driver.h"
#include "track.h"

extern int page_choice_2;
extern short season_tracks;
extern short race_index;
extern int pressed_key;
int ignore_key(void);
int show_page(unsigned int flags);

void race_announcement_page_key(void)
{
    if (pressed_key == 0x61) {
        ++(&season_tracks)[(int)(short)race_index];
        if ((int)(short)(&season_tracks)[(int)(short)race_index] == 0x14) {
            (&season_tracks)[(int)(short)race_index] = 0;
        }
        current_track = tracks[(&season_tracks)[page_choice_2]];
        show_page(0);
    }
    else if (pressed_key == 0x6a) {
        drivers[0].absence_races = 3;
        drivers[0].absence_cause = 3;
    }
    else {
        ignore_key();
    }
}
