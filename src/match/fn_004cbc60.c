// MATCH: exact
// Oracle function at virtual address 0x004cbc60.

#include "event.h"

extern unsigned char event_count;
extern int events_to_run;

void FUN_004cbc60(int buffer)
{
    events[event_count] = *(struct event *)buffer;
    events_to_run++;
    event_count++;
}
