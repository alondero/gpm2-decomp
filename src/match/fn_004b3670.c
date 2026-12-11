// MATCH: exact
#include <windows.h>

extern HWAVEOUT DAT_0061b238;

void FUN_004b3670()
{
    waveOutClose(DAT_0061b238);
    return;
}
