// MATCH: exact
#include <windows.h>

extern HWAVEOUT wave_device;

void close_wave_device()
{
    waveOutClose(wave_device);
    return;
}
