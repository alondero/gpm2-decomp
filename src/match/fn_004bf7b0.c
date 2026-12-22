// MATCH: exact
// Oracle function at virtual address 0x004bf7b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069eb30;
#pragma pack(push, 1)
struct timing_entry_004bf7b0 { int value; char pad[2]; };
#pragma pack(pop)
extern struct timing_entry_004bf7b0 DAT_006b2250[];
extern unsigned char part_count;

unsigned int FUN_004bf7b0(int team, int param_2)
{
    unsigned char *the_part;
    int the_found;
    int this_slot;

    this_slot = 0;
    the_part = (unsigned char *)((int)(&DAT_0069eb30 + team * 0xe78 + param_2 * 0x10) + 0x63c);
    the_found = 0;
    if ((param_2 != 10) && (param_2 != 0x12)) {
        for (; this_slot < 0x10; this_slot = this_slot + 1) {
            if (((DAT_006b2250[param_2 * 0x10 + this_slot].value >= 0) &&
                ((unsigned char)(&part_count)[param_2] - 1 == (unsigned int)*the_part)) &&
                ((unsigned char)(&part_count)[param_2] - 1 != this_slot)) {
                *the_part = (unsigned char)this_slot;
                the_found = 1;
                goto end;
            }
            else {
                the_part = the_part + 1;
            }
        }
    }
end:
    return the_found;
}
