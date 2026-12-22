// MATCH: exact
// Oracle function at virtual address 0x004afd40.

extern char DAT_0054ccb0[];
extern int network_players;
extern int network_mode;
extern char DAT_0069d240[];
extern char mechanic_names[];
extern char DAT_0069def0[];
extern char team_names[];
extern char engine_names[];
extern char DAT_0069eb30[];
extern char DAT_006ac4e0[];
extern char engineer_names[];
extern char DAT_006ad150[];
extern char DAT_006adb20[];
extern char designer_names[];
extern char driver_names[];
extern char commercial_manager_names[];
extern char points_for_place[];
extern char DAT_006b3d30[];
extern char manufacturer_names[];
extern char DAT_00716250[];
extern char DAT_007191d8[];
extern char manager_names[];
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
    if (network_mode != 0) {
        _f.local_4 = network_mode;
    }
    else {
        _f.local_4 = 0;
    }
    _lwrite(param_1, (int)&_f.local_4, 2);
    _f.local_4 = network_players;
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
    if (_lwrite(param_1, (int)points_for_place, 0x2c) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)team_names, 0x118) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)driver_names, 0x67b) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)designer_names, 0x294) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)engineer_names, 0x294) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)mechanic_names, 0x294) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)commercial_manager_names, 0x294) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)engine_names, 0x140) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)manufacturer_names, 0x140) == -1) {
        return 0;
    }
    FUN_004adac0(param_1, (int)manager_names, 0x10);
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
