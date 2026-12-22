// MATCH: exact
// Oracle function at virtual address 0x004c3d30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "event.h"

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned int events_to_run;
int start_events(void);
int send_numbered_block(unsigned int target, unsigned int type, unsigned int buffer_2, LPCCH buffer, UINT size);

void send_and_start_events(void)
{
    if ((network_mode != 0) && (network_player == 0)) {
        if (network_mode == 2) {
            send_numbered_block(0xfe, 0x40, events_to_run, &events[0], 0xdc0);
            start_events();
        }
        else {
            send_numbered_block(0xfb, 0x40, events_to_run, &events[0], 0xdc0);
        }
    }
    else {
        start_events();
    }
}
