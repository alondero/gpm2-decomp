// MATCH: exact
// Oracle function at virtual address 0x00476650.

extern char DAT_00692f74[];
extern int DAT_0069c994;
extern char DAT_0069ee9c[];
extern char DAT_0069eea0[];
extern int DAT_006be730;
extern short DAT_006dc7e0;
extern int DAT_00717610;
extern int FUN_00409dc0();
extern int FUN_0044ead0();
extern int FUN_00450ad0();
extern int FUN_004757b0();
extern int FUN_00476520();
extern int FUN_00476ab0();

void FUN_00476650(void)
{
#pragma pack(push, 1)
    struct {
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (DAT_00717610) {
    case 0:
        FUN_00409dc0(0);
        return;
    case 1:
        if (DAT_0069c994 > 0) {
            DAT_0069c994--;
        }
        else {
            DAT_0069c994 = 2;
        }
        FUN_0044ead0(0);
        return;
    case 2:
        if (DAT_0069c994 >= 2) {
            DAT_0069c994 = 0;
        }
        else {
            DAT_0069c994++;
        }
        FUN_0044ead0(0);
        return;
    case 3:
        FUN_004757b0();
        return;
    case 4:
        if (*(short *)(DAT_0069ee9c + DAT_0069c994 * 0x18 + DAT_006dc7e0 * 0xe78) < 0x64) {
            (*(short *)(DAT_0069ee9c + DAT_0069c994 * 0x18 + DAT_006dc7e0 * 0xe78))++;
        }
        FUN_00476520(1);
        return;
    case 5:
        if (*(short *)(DAT_0069ee9c + DAT_0069c994 * 0x18 + DAT_006dc7e0 * 0xe78) > 0) {
            (*(short *)(DAT_0069ee9c + DAT_0069c994 * 0x18 + DAT_006dc7e0 * 0xe78))--;
        }
        FUN_00476520(1);
        return;
    case 6:
    case 9:
    case 0xc:
    case 0xf:
    case 0x12:
    case 0x15:
    case 0x18:
    case 0x1b:
    case 0x1e:
        if (*(short *)(DAT_0069eea0 + DAT_006dc7e0 * 0xe78 + (DAT_00717610 - 6) / 3 * 2 + DAT_0069c994 * 0x18) < 0x64 && FUN_00476ab0(DAT_006dc7e0, DAT_0069c994) > 0) {
            (*(short *)(DAT_0069eea0 + DAT_006dc7e0 * 0xe78 + (DAT_00717610 - 6) / 3 * 2 + DAT_0069c994 * 0x18))++;
        }
        return;
    case 7:
    case 0xa:
    case 0xd:
    case 0x10:
    case 0x13:
    case 0x16:
    case 0x19:
    case 0x1c:
    case 0x1f:
        if (*(short *)(DAT_0069eea0 + DAT_006dc7e0 * 0xe78 + (DAT_00717610 - 7) / 3 * 2 + DAT_0069c994 * 0x18) > 0) {
            (*(short *)(DAT_0069eea0 + DAT_006dc7e0 * 0xe78 + (DAT_00717610 - 7) / 3 * 2 + DAT_0069c994 * 0x18))--;
        }
        return;
    case 8:
    case 0xb:
    case 0xe:
    case 0x11:
    case 0x14:
    case 0x17:
    case 0x1a:
    case 0x1d:
    case 0x20:
        _f.local_18 = DAT_006be730 - (*(int *)(DAT_00692f74 + (DAT_00717610 << 6)) + 0xa);
        _f.local_10 = FUN_00476ab0(DAT_006dc7e0, DAT_0069c994);
        _f.local_c = *(short *)(DAT_0069eea0 + DAT_006dc7e0 * 0xe78 + (DAT_00717610 - 8) / 3 * 2 + DAT_0069c994 * 0x18);
        _f.local_14 = (DAT_00717610 - 8) / 3;
        _f.local_8 = 0x82;
        _f.local_4 = _f.local_14 * 0x14 + 0x82;
        _f.local_18 = _f.local_18 > 0 ? _f.local_18 : 0;
        if (_f.local_18 - _f.local_c > _f.local_10) {
            _f.local_18 = ((&_f.local_c)[0] + 0) + _f.local_10;
        }
        *(short *)(DAT_0069eea0 + DAT_006dc7e0 * 0xe78 + (DAT_00717610 - 8) / 3 * 2 + DAT_0069c994 * 0x18) = _f.local_18;
        return;
        break;
    default:
        FUN_00450ad0();
        return;
    }
}
