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
    unsigned int local_8;
    struct {
        unsigned short local_18;
        unsigned char _pad1[14];
    } the_record;
    unsigned int local_2[2];
    struct {
        short local_1c;
        short local_1a;
    } record_2;

    local_8 = (unsigned int)((int)qualifying_times[0].fraction + (qualifying_times[0].minutes * 0x3c + (int)qualifying_times[0].seconds) * 1000);
    local_8 = local_8 * 0x6b;
    local_8 = local_8 / 100;
    record_2.local_1c = (short)((unsigned int)local_8 / 60000);
    record_2.local_1a = (short)((unsigned int)local_8 / 1000 - record_2.local_1c * 0x3c);
    the_record.local_18 = (short)((unsigned int)local_8 % 1000);
    *(_copy_26 *)(result) = *(_copy_26 *)(local_2);
    return result;
}
