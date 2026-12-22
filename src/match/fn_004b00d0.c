// MATCH: exact
// Oracle function at virtual address 0x004b00d0.

extern char DAT_005b0af0[];
extern char DAT_005b4300[];
extern char DAT_005b7980[];
extern char DAT_005b7ae0[];
extern char DAT_005bb150[];
extern char DAT_005beb90[];
extern char DAT_005c80e0[];
extern char DAT_00647460[];
extern char DAT_006514e0[];
extern char DAT_00661110[];
extern char DAT_00662c80[];
extern char DAT_0066d110[];
extern char DAT_0066d3c0[];
extern char DAT_0066dc37[];
extern char DAT_0066dc40[];
extern char DAT_0066e540[];
extern char DAT_0067d9d0[];
extern char DAT_0069cbb0[];
extern char DAT_0069ced0[];
extern char DAT_0069eb24[];
extern char DAT_006ac440[];
extern char DAT_006adb1e[];
extern char DAT_006b2cd0[];
extern char DAT_006b2e30[];
extern char DAT_006b4780[];
extern char DAT_006b65f0[];
extern char DAT_006be750[];
extern char DAT_006bec10[];
extern char DAT_006dc7e0[];
extern char DAT_006dfa30[];
extern char DAT_006e8b10[];
extern char DAT_00716118[];
extern char DAT_0071ac6c[];
__declspec(dllimport) int __stdcall _lwrite(int, int, int);

int FUN_004b00d0(int param_1)
{
#pragma pack(push, 1)
    struct {
        short local_4;
        char pad_1[2];
    } _f;
#pragma pack(pop)

    _f.local_4 = 1;
    if (_lwrite(param_1, (int)&_f.local_4, 2) == -1) {
        return 0;
    }
    _f.local_4 = 3;
    if (_lwrite(param_1, (int)&_f.local_4, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00716118, 0x132) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0069ced0, 0x60) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006dc7e0, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_005b0af0, 0x14) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006b2e30, 0x2a4) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006b4780, 0x17a0) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006bec10, 0xb4) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006be750, 0xb4) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006dfa30, 0xd8) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006b2cd0, 0x154) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006ac440, 0x94) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006b65f0, 0xb90) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d110, 0x94) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0069eb24, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006adb1e, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_005c80e0, 0x1a) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_005beb90, 0x954c) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0071ac6c, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_005b7980, 0x69) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006e8b10, 0xb4) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066dc40, 0x222) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d3c0, 6) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006514e0, 0xb6) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_005b4300, 0x3662) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_005b7ae0, 0x3662) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_005bb150, 0x3662) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066e540, 0xa488) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00662c80, 0xa488) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0067d9d0, 0x126) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00647460, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0069cbb0, 0x30e) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00661110, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066dc37, 1) == -1) {
        return 0;
    }
}
