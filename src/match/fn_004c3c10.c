// MATCH: exact
// Oracle function at virtual address 0x004c3c10.

#include "event.h"

extern char event_count;
extern int DAT_005ca098;

void clear_events()
{
    event_count = 0;
    DAT_005ca098 = 0;
    events[0].next = 1;
}
