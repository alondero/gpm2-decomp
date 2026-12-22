// MATCH: exact
#include <windows.h>

extern HWAVEOUT wave_device;

void FUN_004b3670()
{
    waveOutClose(wave_device);
    return;
}
