// MATCH: exact
// Oracle function at virtual address 0x00526520.

extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern short DAT_00645fe0;
extern char DAT_0066e4e0[];
extern short DAT_0067d9d6;
extern char DAT_0067db2b;
extern char DAT_00692f90[];
extern char DAT_00692f94[];
extern char DAT_00692f9c[];
extern char DAT_006e574c[];
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_00717610;
extern int FUN_0044eb90();
extern int FUN_0044fe20();
extern int FUN_00473090();
extern int FUN_00480420();
extern int FUN_004875a0();
extern int FUN_00506c40();
extern int FUN_00509e50();
extern int FUN_00526450();
extern int FUN_005268a0();
extern int FUN_0052bcb0();
extern int FUN_00533b50();

void FUN_00526520(void)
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
        return;
    case 1:
        FUN_00533b50();
        if (DAT_0057b2ee != 0) {
            FUN_00506c40(0x3d, 0, 0xfc, 0, (int)DAT_0066e4e0, 0x27);
            FUN_0044fe20(1, 1);
            FUN_00509e50(0x7f02);
        }
        if (DAT_0067d9d6 != 0) {
            FUN_0052bcb0();
        }
        else {
            FUN_00480420();
            if (DAT_0067db2b == 1) {
                FUN_004875a0();
            }
        }
        return;
    default:
        if (DAT_006e8ef0 == 0xa) {
            _f.local_8 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_8 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        switch (_f.local_8) {
        case -2:
            DAT_00645fe0 = 1;
            FUN_00473090(DAT_00717610, DAT_00717610, 1, 1);
            FUN_00473090(DAT_00717610 + 1, DAT_00717610 + 1, 0, 1);
            FUN_0044eb90(DAT_00717610, 0);
            FUN_0044eb90(DAT_00717610 + 1, 0);
            FUN_00526450(1);
            break;
        case -3:
            DAT_00645fe0 = 0;
            FUN_00473090(DAT_00717610 - 1, DAT_00717610 - 1, 0, 1);
            FUN_00473090(DAT_00717610, DAT_00717610, 1, 1);
            FUN_0044eb90(DAT_00717610, 0);
            FUN_0044eb90(DAT_00717610 - 1, 0);
            FUN_00526450(1);
            break;
        case -4:
            FUN_005268a0();
            break;
        default:
            _f.local_18 = _f.local_8 / 0xff;
            _f.local_14 = *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x24);
            _f.local_4 = _f.local_8 & 0xff;
            if (_f.local_4 == 3) {
                if (*(int *)(DAT_00692f94 + (DAT_00717610 << 6)) == 0x63) {
                    _f.local_c = 0xb;
                    *(char *)(DAT_0066e4e0 + _f.local_18) = 0;
                }
                else {
                    _f.local_c = 0xd;
                    *(char *)(DAT_0066e4e0 + _f.local_18) = 0xff;
                }
                for (_f.local_10 = 1; _f.local_10 <= 3; _f.local_10++) {
                    *(int *)(DAT_00692f90 + (DAT_00717610 - _f.local_10 << 6)) = _f.local_c - 1;
                    *(int *)(DAT_00692f94 + (DAT_00717610 - _f.local_10 << 6)) = _f.local_c;
                    FUN_0044eb90(DAT_00717610 - _f.local_10, 0);
                }
            }
            else {
                *(char *)(DAT_0066e4e0 + _f.local_18) = *(unsigned char *)(DAT_0066e4e0 + _f.local_18) ^ 1 << (char)_f.local_4;
            }
            if ((_f.local_8 & 0xff) == 3) {
                _f.local_c += 0x56;
            }
            else {
                _f.local_c = *(int *)(DAT_00692f94 + (DAT_00717610 << 6));
                if (_f.local_c == 0xb) {
                    _f.local_c = 0xd;
                }
                else {
                    _f.local_c = 0xb;
                }
            }
            *(int *)(DAT_00692f90 + (DAT_00717610 << 6)) = _f.local_c - 1;
            *(int *)(DAT_00692f94 + (DAT_00717610 << 6)) = _f.local_c;
            FUN_0044eb90(DAT_00717610, 0);
            break;
        }
    case 0:
        ;
    }
}
