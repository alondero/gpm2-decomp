// MATCH: exact
// Oracle function at virtual address 0x004b33f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0061b254;
extern int main_window;
extern int wanted_music;
int play_race_tune(void);

void FUN_004b33f0(void)
{
    DAT_0061b254 = DAT_0061b254 + 1;
    if (wanted_music <= DAT_0061b254) {
        KillTimer(main_window, 0x47);
        play_race_tune();
        wanted_music = 0;
    }
}
