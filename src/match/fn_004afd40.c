// MATCH: exact
// Oracle function at virtual address 0x004afd40.

extern char DAT_0054ccb0[];
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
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
extern char DAT_007191d8[];
extern char DAT_0071d168[];
extern int FUN_004adac0();
__declspec(dllimport) int __stdcall _lwrite(int, int, int);

int FUN_004afd40(int param_1)
{
#pragma pack(push, 1)
    struct {
        short local_4;
        char pad_1[2];
    } _f;
#pragma pack(pop)

    if (_lwrite(param_1, (int)DAT_007191d8, 0xe) == -1) {
        return 0;
    }
    _f.local_4 = 1;
    _lwrite(param_1, (int)&_f.local_4, 2);
    _f.local_4 = 3;
    _lwrite(param_1, (int)&_f.local_4, 2);
    if (DAT_0057b2ee != 0) {
        _f.local_4 = DAT_0057b2ee;
    }
    else {
        _f.local_4 = 0;
    }
    _lwrite(param_1, (int)&_f.local_4, 2);
    _f.local_4 = DAT_0057b2ea;
    _lwrite(param_1, (int)&_f.local_4, 2);
    for (_f.local_4 = 0; _f.local_4 < 4; _f.local_4++) {
        _lwrite(param_1, (int)(DAT_0054ccb0 + _f.local_4 * 0x46), 0x14);
    }
    if (_lwrite(param_1, (int)DAT_0069eb30, 0xca90) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006adb20, 0x3504) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00716250, 0xc) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006b37d0, 0x2c) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0069e0f0, 0x118) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006b1620, 0x67b) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006b10e0, 0x294) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006aceb0, 0x294) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0069dc50, 0x294) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006b30e0, 0x294) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0069e890, 0x140) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006b60d0, 0x140) == -1) {
        return 0;
    }
    FUN_004adac0(param_1, (int)DAT_0071d168, 0x10);
    if (_lwrite(param_1, (int)DAT_006b3d30, 0x980) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006ac4e0, 0x980) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006ad150, 0x980) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0069d240, 0x9c0) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006adb20, 0x3504) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0069def0, 0x200) == -1) {
        return 0;
    }
    return 1;
}
