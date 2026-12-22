// MATCH: exact
// Oracle function at virtual address 0x004c3c40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "event.h"
#include "team.h"

#include <stdarg.h>

extern unsigned char event_count;
extern unsigned int events_to_run;

void add_event(unsigned char kind, unsigned char team, unsigned char next, ...)
{
    unsigned char count_4;
    va_list local_10;
    unsigned int the_event;
    int iVar1;

    count_4 = 0;
    the_event = (unsigned int)event_count;
    if (teams[(unsigned int)team].control != 1) {
    }
    else {
        events[the_event].kind = kind;
        events[the_event].team = team;
        events[the_event].next = next;
        va_start(local_10, next);
        do {
            iVar1 = va_arg(local_10, int);
            events[the_event].values[(unsigned int)count_4] = iVar1;
            count_4++;
        } while ((iVar1 != -1) && ((unsigned int)count_4 < 10));
        va_end(local_10);
        events_to_run = events_to_run + 1;
        event_count++;
    }
}
