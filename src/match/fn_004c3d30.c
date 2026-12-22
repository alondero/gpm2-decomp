// MATCH: exact
// Oracle function at virtual address 0x004c3d30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "event.h"

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned int _DAT_005ca098;
int start_events(void);
int FUN_00509d50(unsigned int target, unsigned int type, unsigned int buffer_2, LPCCH buffer, UINT size);

void FUN_004c3d30(void)
{
    if ((network_mode != 0) && (network_player == 0)) {
        if (network_mode == 2) {
            FUN_00509d50(0xfe, 0x40, _DAT_005ca098, &events[0], 0xdc0);
            start_events();
        }
        else {
            FUN_00509d50(0xfb, 0x40, _DAT_005ca098, &events[0], 0xdc0);
        }
    }
    else {
        start_events();
    }
}
