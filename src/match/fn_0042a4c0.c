// MATCH: exact
// Oracle function at virtual address 0x0042a4c0.

#include "driver.h"

extern char DAT_006adb20[];
extern int DAT_006b7580;
extern char DAT_006dd4f8;
extern char DAT_006e574c[];
extern int FUN_004039a0();
extern int FUN_00408860();
extern int FUN_00409ad0();
extern int FUN_0044d6a0();
extern int memcpy();

void FUN_0042a4c0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if (param_2 != 0) {
        FUN_00409ad0((param_1 - 2) % 4 * 0x96 + 0x2d, (param_1 - 2) / 4 * 0x11 + 0x46, 0x6c, 0x10, 0x700);
    }
    _f.local_c = *(int *)(DAT_006e574c + (param_1 << 6));
    _f.local_4 = (int)(&drivers[_f.local_c]);
    if ((DAT_006b7580 + 0) == param_1) {
        DAT_006dd4f8 = 0xdc;
        memcpy((int)(DAT_006adb20 + 0x3504), _f.local_4, 0xae);
    }
    else {
        DAT_006dd4f8 = 0xb;
    }
    _f.local_8 = FUN_004039a0(FUN_00408860(*(char *)(_f.local_4)), (param_1 - 2) % 4 * 0x96 + 0x2d, (param_1 - 2) / 4 * 0x11 + 0x46, 0);
    if (*(unsigned char *)(_f.local_4 + 0x30) != 0) {
        FUN_004039a0("  *", _f.local_8, (param_1 - 2) / 4 * 0x11 + 0x46, 0);
    }
    if (param_2 != 0) {
        FUN_0044d6a0((param_1 - 2) % 4 * 0x96 + 0x2d, (param_1 - 2) / 4 * 0x11 + 0x46, 0x90, 0x10);
    }
}
