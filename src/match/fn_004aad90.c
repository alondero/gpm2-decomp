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
    unsigned int time_9;
    struct {
        unsigned short unread;
        unsigned char _pad1[14];
    } the_record;
    unsigned int allowed_time[2];
    struct {
        short minutes;
        short unread;
    } record_7;

    time_9 = (unsigned int)((int)qualifying_times.rows[0].fraction + (qualifying_times.rows[0].minutes * 0x3c + (int)qualifying_times.rows[0].seconds) * 1000);
    time_9 = time_9 * 0x6b;
    time_9 = time_9 / 100;
    record_7.minutes = (short)((unsigned int)time_9 / 60000);
    record_7.unread = (short)((unsigned int)time_9 / 1000 - record_7.minutes * 0x3c);
    the_record.unread = (short)((unsigned int)time_9 % 1000);
    *(_copy_26 *)(result) = *(_copy_26 *)(allowed_time);
    return result;
}
