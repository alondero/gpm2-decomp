// MATCH: exact
// Oracle function at virtual address 0x004b81e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

void pause_for_sound(void)
{
    unsigned char local_pad[200];

    Sleep(3);
}
