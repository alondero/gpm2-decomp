// MATCH: exact
// Oracle function at virtual address 0x004cbc60.

#include "event.h"

extern unsigned char event_count;
extern int DAT_005ca098;

void FUN_004cbc60(int param_1)
{
    events[event_count] = *(struct event *)param_1;
    DAT_005ca098++;
    event_count++;
}
