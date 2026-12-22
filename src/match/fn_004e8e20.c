// MATCH: exact
// Oracle function at virtual address 0x004e8e20.

extern short DAT_00645d02;
extern char DAT_00692f9c[];
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_006e574c[];
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_007153fc;
extern int DAT_00717610;
extern int FUN_00409dc0();
extern int FUN_0044ead0();
extern int FUN_0044fe20();
extern int FUN_0044fe90();
extern int FUN_00450ad0();
extern int FUN_00480000();
extern int FUN_004c3df0();
extern int FUN_004e8400();

void FUN_004e8e20(void)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (DAT_00717610) {
    case 0:
        if (DAT_007153fc != 0) {
            FUN_00409dc0(0);
        }
        return;
    case 1:
        switch (DAT_00645d02) {
        case 0:
            FUN_004e8400();
            break;
        case 0xa:
            FUN_004c3df0();
            break;
        default:
            FUN_00480000(1);
            break;
        }
        return;
    case 2:
        if (DAT_006e8ef0 == 0xa) {
            _f.local_4 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_4 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        if (_f.local_4 > 0x64) {
            FUN_00450ad0();
            return;
        }
        if (DAT_0069c99c != 0) {
            DAT_0069c998 += 0x10;
            if (DAT_0069c998 + 0x10 >= DAT_0069c99c) {
                FUN_0044fe20(2, 0);
            }
        }
        else {
            DAT_0069c998 = 0x10;
            FUN_0044fe20(2, 0);
        }
        FUN_0044fe90(3, 0);
        FUN_0044ead0(0);
        return;
    case 3:
        if (DAT_006e8ef0 == 0xa) {
            _f.local_8 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_8 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        if (_f.local_8 > 0x64) {
            FUN_00450ad0();
            return;
        }
        if ((DAT_0069c998 -= 0x10) == 0 || (DAT_0069c99c != 0 && DAT_0069c998 - 0x10 == 0)) {
            FUN_0044fe90(2, 0);
            if (DAT_0069c998 == 0) {
                FUN_0044fe20(3, 0);
            }
        }
        FUN_0044ead0(0);
        return;
    default:
        FUN_00450ad0();
        return;
    }
}
