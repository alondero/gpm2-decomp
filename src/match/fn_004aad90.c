// MATCH: exact
// Oracle function at virtual address 0x004aad90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "result.h"

#pragma pack(push, 1)
typedef struct { unsigned char b[26]; } _copy_26;
#pragma pack(pop)

unsigned int * slowest_allowed_time(unsigned int *result)
{
#pragma pack(push, 1)
    struct {
        unsigned int local_24 [2];
        short local_1c;
        short local_1a;
        unsigned short local_18;
        unsigned char _pad1[14];
        unsigned int local_8;
    } _f;
#pragma pack(pop)

    _f.local_8 = (unsigned int)((int)qualifying_times[0].fraction + (qualifying_times[0].minutes * 0x3c + (int)qualifying_times[0].seconds) * 1000);
    _f.local_8 = _f.local_8 * 0x6b;
    _f.local_8 = _f.local_8 / 100;
    _f.local_1c = (short)((unsigned int)_f.local_8 / 60000);
    _f.local_1a = (short)((unsigned int)_f.local_8 / 1000 - _f.local_1c * 0x3c);
    _f.local_18 = (short)((unsigned int)_f.local_8 % 1000);
    *(_copy_26 *)(result) = *(_copy_26 *)(_f.local_24);
    return result;
}
