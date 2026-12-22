// MATCH: exact
// Oracle function at virtual address 0x0044d030.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int network_player;
extern unsigned char DAT_00589f21;
extern char DAT_0069c930;
extern unsigned char team_names;

void FUN_0044d030(HWND handle)
{
    int local_c;
    WPARAM the_wparam;
    int local_10;

    SendMessageA(handle, 0x14b, 0, 0);
    the_wparam = 0;
    for (local_c = 0; local_c < 0xd; local_c = local_c + 1) {
        if (((unsigned char)(&DAT_0069c930)[0 + local_c] >= 100) || ((unsigned char)(&DAT_0069c930)[0 + local_c] == (&network_player)[0])) {
            local_10 = SendMessageA(handle, 0x143, 0,
                (LPARAM)(&team_names + (unsigned int)teams[local_c].name * 0x14));
            SendMessageA(handle, 0x151, the_wparam, local_c);
            the_wparam = the_wparam + 1;
            if ((unsigned char)(&DAT_0069c930)[local_c] == network_player) {
                (&DAT_00589f21)[network_player * 0x22] = (unsigned char)local_c;
            }
        }
    }
    SendMessageA(handle, 0x14d, 0xffffffff,
        (LPARAM)(&team_names +
        (unsigned int)teams[(unsigned int)(unsigned char)(&DAT_00589f21)[network_player * 0x22]].name * 0x14
        ));
}
