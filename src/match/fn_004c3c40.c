// MATCH: exact
// Oracle function at virtual address 0x004c3c40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "event.h"
#include "team.h"

#include <stdarg.h>

extern unsigned char event_count;
extern unsigned int _DAT_005ca098;

void add_event(unsigned char param_1, unsigned char param_2, unsigned char param_3, ...)
{
    struct {
        unsigned char local_14;
        va_list local_10;
        unsigned int uVar2;
        int iVar1;
    } s;

    s.local_14 = 0;
    s.uVar2 = (unsigned int)event_count;
    if (teams[(unsigned int)param_2].control != 1) {
    }
    else {
        events[s.uVar2].kind = param_1;
        events[s.uVar2].team = param_2;
        events[s.uVar2].next = param_3;
        va_start(s.local_10, param_3);
        do {
            s.iVar1 = va_arg(s.local_10, int);
            events[s.uVar2].values[(unsigned int)s.local_14] = s.iVar1;
            s.local_14++;
        } while ((s.iVar1 != -1) && ((unsigned int)s.local_14 < 10));
        va_end(s.local_10);
        _DAT_005ca098 = _DAT_005ca098 + 1;
        event_count++;
    }
}
