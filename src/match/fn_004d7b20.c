// MATCH: exact
// Oracle function at virtual address 0x004d7b20.

extern char DAT_005beb90[];
extern char DAT_005beb96[];
extern char DAT_005beb9a[];
extern char DAT_005beb9e[];
extern char DAT_005beba2[];
extern short DAT_00645d02;
extern char DAT_00692f9c[];
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_006b3d28;
extern short DAT_006dc7e0;
extern char DAT_006e574c[];
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_00717610;
extern int FUN_00409dc0();
extern int FUN_0044d6a0();
extern int FUN_0044fe20();
extern int FUN_0044fe90();
extern int FUN_00450ad0();
extern int FUN_0047a3e0();
extern int FUN_004d7290();
extern int FUN_004d8530();
extern int FUN_004d85a0();
extern int FUN_004de580();
extern int FUN_004de6b0();
extern int abs();

void FUN_004d7b20(void)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = DAT_006dc7e0;
    if (DAT_00717610 == 0 && DAT_00645d02 != 0xa) {
        FUN_00409dc0(0);
    }
    else {
        if (DAT_006e8ef0 == 0xa) {
            _f.local_c = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_c = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        switch (_f.local_c) {
        case 2:
            if (abs(*(short *)(DAT_005beb90 + DAT_006dc7e0 * 0xb7c + DAT_0069c99c * 0x2a)) == 0) {
                FUN_004d8530(DAT_006dc7e0, DAT_0069c99c);
            }
            FUN_004de6b0(DAT_006dc7e0);
            FUN_004d7290();
            return;
        case 1:
            *(short *)(DAT_005beb90 + DAT_006dc7e0 * 0xb7c + DAT_0069c99c * 0x2a) = -(*(short *)(DAT_005beb90 + DAT_006dc7e0 * 0xb7c + DAT_0069c99c * 0x2a));
            DAT_006b3d28 = 1;
        case 3:
            _f.local_8 = FUN_004de580(DAT_006dc7e0, DAT_0069c994, DAT_0069c99c, 1);
            if (_f.local_8 == -1) {
                if (DAT_00717610 == 1) {
                    FUN_004de6b0(DAT_006dc7e0);
                    FUN_004d7290();
                }
            }
            else {
                DAT_0069c998 += 0x100;
                DAT_0069c99c = _f.local_8;
                FUN_004d85a0(DAT_006dc7e0, DAT_0069c99c);
                FUN_0044d6a0(0x64, 0x32, 0x1c2, 0x12c);
                _f.local_8 = FUN_004de580(DAT_006dc7e0, DAT_0069c994, DAT_0069c99c, 1);
                if (_f.local_8 == -1) {
                    FUN_0044fe20(3, 1);
                }
                FUN_0044fe90(4, 1);
            }
            return;
        case 4:
            _f.local_8 = FUN_004de580(DAT_006dc7e0, DAT_0069c994, DAT_0069c99c, -1);
            if (_f.local_8 == -1) {
            }
            else {
                DAT_0069c998 -= 0x100;
                DAT_0069c99c = _f.local_8;
                FUN_004d85a0(DAT_006dc7e0, DAT_0069c99c);
                FUN_0044d6a0(0x64, 0x32, 0x1c2, 0x12c);
                _f.local_8 = FUN_004de580(DAT_006dc7e0, DAT_0069c994, DAT_0069c99c, -1);
                if (_f.local_8 == -1) {
                    FUN_0044fe20(4, 1);
                }
                FUN_0044fe90(3, 1);
            }
            return;
        case 5:
            FUN_0047a3e0(*(int *)(DAT_005beb96 + _f.local_4 * 0xb7c + (DAT_0069c99c + 0) * 0x2a), *(int *)(DAT_005beb9a + _f.local_4 * 0xb7c + (DAT_0069c99c + 0) * 0x2a), *(int *)(DAT_005beb9e + _f.local_4 * 0xb7c + (DAT_0069c99c + 0) * 0x2a), *(int *)(DAT_005beba2 + _f.local_4 * 0xb7c + (DAT_0069c99c + 0) * 0x2a));
            return;
        default:
            FUN_00450ad0();
            return;
        }
    }
}
