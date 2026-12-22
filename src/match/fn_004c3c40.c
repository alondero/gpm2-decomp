// MATCH: exact
// Oracle function at virtual address 0x004c3c40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "event.h"
#include "team.h"

#include <stdarg.h>

extern unsigned char event_count;
extern unsigned int _DAT_005ca098;

void add_event(unsigned char kind, unsigned char team, unsigned char next, ...)
{
    struct {
        unsigned char count;
        va_list local_10;
        unsigned int event;
        int iVar1;
    } s;

    s.count = 0;
    s.event = (unsigned int)event_count;
    if (teams[(unsigned int)team].control != 1) {
    }
    else {
        events[s.event].kind = kind;
        events[s.event].team = team;
        events[s.event].next = next;
        va_start(s.local_10, next);
        do {
            s.iVar1 = va_arg(s.local_10, int);
            events[s.event].values[(unsigned int)s.count] = s.iVar1;
            s.count++;
        } while ((s.iVar1 != -1) && ((unsigned int)s.count < 10));
        va_end(s.local_10);
        _DAT_005ca098 = _DAT_005ca098 + 1;
        event_count++;
    }
}
