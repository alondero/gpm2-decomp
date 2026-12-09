// MATCH: exact
// Oracle function at virtual address 0x004b2dc0. Workflow: docs/MATCHING.md

#include <windows.h>

void FUN_004b2dc0(char *sound)
{
    sndPlaySoundA(sound, 3);
}
