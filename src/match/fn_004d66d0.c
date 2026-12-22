// MATCH: exact
// Oracle function at virtual address 0x004d66d0.

extern int DAT_005c9490;
extern char DAT_005c94a0[];
extern char DAT_005c94a4[];
extern int FUN_004d6b20();
extern int FUN_004d6d80();
extern int FUN_00506c40();

void FUN_004d66d0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        char pad_1[4];
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_28 = 8;
    _f.local_8 = *(int *)(DAT_005c94a0 + param_1 * 0xc);
    _f.local_4 = _f.local_8;
    _f.local_10 = *(int *)(DAT_005c94a4 + param_1 * 0xc);
    _f.local_c = _f.local_10;
    _f.local_24 = 0;
    _f.local_20 = param_1;
    switch (param_2) {
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x61:
    case 0x64:
    case 0x67:
        if ((_f.local_8 + 0) > _f.local_28) {
            _f.local_8 -= _f.local_28;
            _f.local_24 = 1;
        }
        break;
    case 0x21:
    case 0x22:
    case 0x27:
    case 0x63:
    case 0x66:
    case 0x69:
        if (_f.local_8 * 1 + _f.local_28 < 0x26c) {
            _f.local_8 += _f.local_28;
            _f.local_24 = 1;
        }
        break;
    }
    switch (param_2) {
    case 0x21:
    case 0x24:
    case 0x26:
    case 0x67:
    case 0x68:
    case 0x69:
        if (_f.local_10 > _f.local_28) {
            _f.local_10 -= _f.local_28;
            _f.local_24 = 1;
        }
        else {
            _f.local_24 = 0;
        }
        break;
    case 0x22:
    case 0x23:
    case 0x28:
    case 0x61:
    case 0x62:
    case 0x63:
        if (_f.local_10 + _f.local_28 < 0x17c) {
            _f.local_10 += _f.local_28;
            _f.local_24 = 1;
        }
        else {
            _f.local_24 = 0;
        }
        break;
    }
    *(int *)(DAT_005c94a0 + param_1 * 0xc) = _f.local_8;
    *(int *)(DAT_005c94a4 + param_1 * 0xc) = _f.local_10;
    if (_f.local_24 == 1 && FUN_004d6b20(param_1) != 6) {
        *(int *)(DAT_005c94a0 + param_1 * 0xc) = _f.local_4;
        *(int *)(DAT_005c94a4 + param_1 * 0xc) = _f.local_c;
        _f.local_1c = _f.local_8;
        _f.local_18 = _f.local_10;
        param_1 = DAT_005c9490;
        FUN_004d6d80();
        if (param_1 == DAT_005c9490 && _f.local_24 == 1) {
            FUN_00506c40(0xfe, 0, 0xfb, 0, (int)&_f.local_24, 0x14);
        }
    }
    else {
        *(int *)(DAT_005c94a0 + param_1 * 0xc) = _f.local_4;
        *(int *)(DAT_005c94a4 + param_1 * 0xc) = _f.local_c;
    }
}
