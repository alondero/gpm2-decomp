// MATCH: exact
// Oracle function at virtual address 0x004ae600.

extern char DAT_0069ced0[];
extern char DAT_0069d240[];
extern char DAT_0069dc50[];
extern char DAT_0069def0[];
extern char DAT_0069e0f0[];
extern char DAT_0069e890[];
extern char DAT_0069eb30[];
extern char DAT_006ac4e0[];
extern char DAT_006aceb0[];
extern char DAT_006ad150[];
extern char DAT_006adb20[];
extern char DAT_006b10e0[];
extern char DAT_006b1620[];
extern char DAT_006b30e0[];
extern char DAT_006b37d0[];
extern char DAT_006b3d30[];
extern char DAT_006b60d0[];
extern char DAT_00716250[];
extern char DAT_007191a8[];
extern char DAT_0071d168[];
extern int FUN_004adac0();
__declspec(dllimport) int __stdcall _lwrite(int, int, int);

int FUN_004ae600(int param_1)
{
#pragma pack(push, 1)
    struct {
        short local_c;
        char pad_1[2];
        int local_8;
        short local_4;
        char pad_2[2];
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    if (_lwrite(param_1, (int)DAT_007191a8, 0xe) == -1) {
        return 0;
    }
    _f.local_c = 1;
    _lwrite(param_1, (int)&_f.local_c, 2);
    _f.local_4 = 3;
    _lwrite(param_1, (int)&_f.local_4, 2);
    _f.local_8 = 0x12;
    if (_lwrite(param_1, (int)DAT_0069ced0, 0x60) == -1) {
        return 0;
    }
    _f.local_8 += 0x60;
    if (_lwrite(param_1, (int)DAT_00716250, 0xc) == -1) {
        return 0;
    }
    _f.local_8 += 0xc;
    if (_lwrite(param_1, (int)DAT_006b37d0, 0x2c) == -1) {
        return 0;
    }
    _f.local_8 += 0x2c;
    if (_lwrite(param_1, (int)DAT_0069e0f0, 0x118) == -1) {
        return 0;
    }
    _f.local_8 += 0x118;
    if (_lwrite(param_1, (int)DAT_006b1620, 0x67b) == -1) {
        return 0;
    }
    _f.local_8 += 0x67b;
    if (_lwrite(param_1, (int)DAT_006b10e0, 0x294) == -1) {
        return 0;
    }
    _f.local_8 += 0x294;
    if (_lwrite(param_1, (int)DAT_006aceb0, 0x294) == -1) {
        return 0;
    }
    _f.local_8 += 0x294;
    if (_lwrite(param_1, (int)DAT_0069dc50, 0x294) == -1) {
        return 0;
    }
    _f.local_8 += 0x294;
    if (_lwrite(param_1, (int)DAT_006b30e0, 0x294) == -1) {
        return 0;
    }
    _f.local_8 += 0x294;
    if (_lwrite(param_1, (int)DAT_0069e890, 0x140) == -1) {
        return 0;
    }
    _f.local_8 += 0x140;
    if (_lwrite(param_1, (int)DAT_006b60d0, 0x140) == -1) {
        return 0;
    }
    _f.local_8 += 0x140;
    FUN_004adac0(param_1, (int)DAT_0071d168, 0x10);
    for (_f.local_c = 0; _f.local_c < 0xe; _f.local_c++) {
        if (_lwrite(param_1, (int)(DAT_0069eb30 + _f.local_c * 0xe78), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_0069eb30 + _f.local_c * 0xe78 + 1), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_0069eb30 + _f.local_c * 0xe78 + 5), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_0069eb30 + _f.local_c * 0xe78 + 2), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_0069eb30 + _f.local_c * 0xe78 + 3), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_0069eb30 + _f.local_c * 0xe78 + 4), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_0069eb30 + _f.local_c * 0xe78 + 0x28), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_0069eb30 + _f.local_c * 0xe78 + 0x29), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_0069eb30 + _f.local_c * 0xe78 + 0xb), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_0069eb30 + _f.local_c * 0xe78 + 0xaee), 3) == -1) {
            return 0;
        }
        _f.local_8 += 3;
    }
    for (_f.local_c = 0; _f.local_c < 0x4e; _f.local_c++) {
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae + 0xb), 0xc) == -1) {
            return 0;
        }
        _f.local_8 += 0xc;
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae + 1), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae + 2), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae + 0xa), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae + 0x30), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae + 0x2c), 4) == -1) {
            return 0;
        }
        _f.local_8 += 4;
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae + 4), 4) == -1) {
            return 0;
        }
        _f.local_8 += 4;
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae + 0x18), 4) == -1) {
            return 0;
        }
        _f.local_8 += 4;
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae + 0x1c), 4) == -1) {
            return 0;
        }
        _f.local_8 += 4;
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae + 0x20), 2) == -1) {
            return 0;
        }
        _f.local_8 += 2;
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae + 0x22), 2) == -1) {
            return 0;
        }
        _f.local_8 += 2;
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae + 0x24), 2) == -1) {
            return 0;
        }
        _f.local_8 += 2;
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae + 0x26), 2) == -1) {
            return 0;
        }
        _f.local_8 += 2;
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae + 0x28), 2) == -1) {
            return 0;
        }
        _f.local_8 += 2;
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae + 0x2a), 2) == -1) {
            return 0;
        }
        _f.local_8 += 2;
        if (_lwrite(param_1, (int)(DAT_006adb20 + _f.local_c * 0xae + 0x64), 1) == -1) {
            return 0;
        }
        _f.local_8++;
    }
    for (_f.local_c = 0; _f.local_c < 0x10; _f.local_c++) {
        if (_lwrite(param_1, (int)(DAT_0069def0 + (_f.local_c << 5) + 0x11), 1) == -1) {
            return 0;
        }
        _f.local_8++;
    }
    for (_f.local_c = 0; _f.local_c < 0x20; _f.local_c++) {
        if (_lwrite(param_1, (int)(DAT_006b3d30 + _f.local_c * 0x4c + 0x10), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_006b3d30 + _f.local_c * 0x4c + 1), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_006b3d30 + _f.local_c * 0x4c), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_006ac4e0 + _f.local_c * 0x4c + 0x10), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_006ac4e0 + _f.local_c * 0x4c + 1), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_006ac4e0 + _f.local_c * 0x4c), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_006ad150 + _f.local_c * 0x4c + 0x10), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_006ad150 + _f.local_c * 0x4c + 1), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_006ad150 + _f.local_c * 0x4c), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_0069d240 + _f.local_c * 0x4e + 0x10), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_0069d240 + _f.local_c * 0x4e + 1), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(DAT_0069d240 + _f.local_c * 0x4e), 1) == -1) {
            return 0;
        }
        _f.local_8++;
    }
}
