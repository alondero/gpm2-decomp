// MATCH: exact
// Oracle function at virtual address 0x004bf7b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069eb30;
#pragma pack(push, 1)
struct timing_entry_004bf7b0 { int value; char pad[2]; };
#pragma pack(pop)
extern struct timing_entry_004bf7b0 DAT_006b2250[];
extern unsigned char DAT_00715f80;

unsigned int FUN_004bf7b0(int param_1, int param_2)
{
    struct {
        int slot;
        int found;
        unsigned char *part;
    } f;

    f.slot = 0;
    f.part = (unsigned char *)((int)(&DAT_0069eb30 + param_1 * 0xe78 + param_2 * 0x10) + 0x63c);
    f.found = 0;
    if ((param_2 != 10) && (param_2 != 0x12)) {
        for (; f.slot < 0x10; f.slot = f.slot + 1) {
            if (((DAT_006b2250[(param_2 + 0) * 0x10 + f.slot].value >= 0) &&
                ((unsigned char)(&DAT_00715f80)[param_2] - 1 == (unsigned int)*f.part)) &&
                ((unsigned char)(&DAT_00715f80)[param_2] - 1 != f.slot)) {
                *f.part = (unsigned char)f.slot;
                f.found = 1;
                goto end;
            }
            else {
                f.part = f.part + 1;
            }
        }
    }
end:
    return f.found;
}
