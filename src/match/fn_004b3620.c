// MATCH: exact
#include <windows.h>

void stop_sound()
{
    sndPlaySoundA(0, 3);
    return;
}
