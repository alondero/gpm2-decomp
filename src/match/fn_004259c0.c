// MATCH: exact
// Oracle function at virtual address 0x004259c0.

extern unsigned char DAT_005ca094;
extern char DAT_005ca188[];
extern char DAT_005ca18c[];
extern int DAT_0069c994;
extern char DAT_0069d240[];
extern char DAT_0069d252[];
extern char DAT_0069dc50[];
extern char DAT_0069e0f0[];
extern char DAT_0069eb30[];
extern char DAT_0069eb31[];
extern char DAT_006ac4e0[];
extern char DAT_006ac4f2[];
extern char DAT_006aceb0[];
extern char DAT_006ad150[];
extern char DAT_006ad162[];
extern char DAT_006adb21[];
extern char DAT_006adb29[];
extern char DAT_006adb36[];
extern char DAT_006b10e0[];
extern char DAT_006b30e0[];
extern char DAT_006b3d30[];
extern char DAT_006b3d42[];
extern int DAT_006b7424;
extern int DAT_006b7578;
extern int DAT_006b7584;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char DAT_006e9328;
extern int DAT_006f7348;
extern char DAT_0071d168[];
extern char DAT_0071d30c[];
extern char DAT_0071e6f8[];
extern int FUN_004039a0();
extern int FUN_004087b0();
extern int FUN_0040bd30();
extern int FUN_00427c40();
extern int FUN_00441650();
extern int FUN_004416b0();
extern int FUN_00441710();
extern int FUN_00441770();
extern int FUN_004417d0();
extern int FUN_00477ad0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strchr();
extern int strcpy();

void FUN_004259c0(void)
{
#pragma pack(push, 1)
    struct {
        int local_2b4;
        int local_2b0;
        int local_2ac;
        int local_2a8;
        int local_2a4;
        int local_2a0;
        int local_29c;
        int local_298;
        int local_294;
        int local_290;
        int local_28c;
        int local_288;
        int local_284;
        int local_280;
        int local_27c;
        int local_278;
        int local_274;
        int local_270;
        int local_26c;
        int local_268;
        int local_264;
        int local_260;
        int local_25c;
        char local_258[132];
        int local_1d4;
        int local_1d0;
        int local_1cc;
        int local_1c8;
        int local_1c4;
        int local_1c0;
        char local_1bc[300];
        int local_90;
        int local_8c;
        int local_88;
        char local_84[132];
    } _f;
#pragma pack(pop)

    _f.local_1c8 = 0x5f;
    _f.local_88 = 0;
    FUN_0040bd30(0x20);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x1996, (int)DAT_006dace0, 0xff);
    _f.local_260 = (int)DAT_006dace0;
    sprintf((int)_f.local_1bc, _f.local_260, *(int *)(DAT_0071d168 + *(unsigned char *)(DAT_0069eb31 + DAT_006dc7e0 * 0xe78) * 4));
    FUN_004039a0((int)_f.local_1bc, 0x91, 0x5e, 0);
    _f.local_1c8 += 0xf;
    switch (DAT_006b7584) {
    case 0xa:
        _f.local_8c = FUN_004417d0(DAT_006dc7e0, *(int *)(DAT_005ca188 + DAT_005ca094 * 0x2c)) - 1;
        FUN_00477ad0(FUN_004087b0(_f.local_8c), (int)_f.local_258);
        LoadStringA(DAT_006f7348, 0x1997, (int)DAT_006dace0, 0xff);
        _f.local_264 = (int)DAT_006dace0;
        sprintf((int)_f.local_1bc, _f.local_264, (int)_f.local_258);
        _f.local_1c8 += 0xf;
        FUN_004039a0((int)_f.local_1bc, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0xf;
        LoadStringA(DAT_006f7348, 0x1998, (int)DAT_006dace0, 0xff);
        _f.local_268 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_268, 0x91, _f.local_1c8, 0);
        _f.local_25c = *(int *)(DAT_005ca18c + DAT_005ca094 * 0x2c);
        for (_f.local_1d0 = 0; _f.local_1d0 < 0x1c && _f.local_1c8 < 0x104 && _f.local_88 < 3; _f.local_1d0++) {
            _f.local_1c0 = 0x91;
            if ((_f.local_25c & 1 << (char)_f.local_1d0) != 0) {
                if (_f.local_1d0 < 9) {
                    _f.local_1c8 += 0xf;
                    FUN_004039a0(*(int *)(DAT_0071e6f8 + _f.local_1d0 * 4), _f.local_1c0, _f.local_1c8, 0);
                }
                else {
                    _f.local_1c8 += 0xf;
                    FUN_004039a0(*(int *)(DAT_0071d30c + _f.local_1d0 * 4), _f.local_1c0, _f.local_1c8, 0);
                }
                _f.local_88++;
            }
        }
        if (_f.local_1d0 != 0x1c) {
            _f.local_1c8 += 0xf;
            LoadStringA(DAT_006f7348, 0x1999, (int)DAT_006dace0, 0xff);
            _f.local_26c = (int)DAT_006dace0;
            FUN_004039a0(_f.local_26c, 0x91, _f.local_1c8, 0);
        }
        else {
            if ((_f.local_25c & 1 << (char)_f.local_1d0) != 0) {
                _f.local_1c8 += 0xf;
                LoadStringA(DAT_006f7348, 0x199a, (int)DAT_006dace0, 0xff);
                _f.local_270 = (int)DAT_006dace0;
                FUN_004039a0(_f.local_270, 0x91, _f.local_1c8, 0);
                _f.local_1c8 += 0xf;
                LoadStringA(DAT_006f7348, 0x199b, (int)DAT_006dace0, 0xff);
                _f.local_274 = (int)DAT_006dace0;
                FUN_004039a0(_f.local_274, 0x91, _f.local_1c8, 0);
            }
        }
        _f.local_1c8 += 0xf;
        LoadStringA(DAT_006f7348, 0x199c, (int)DAT_006dace0, 0xff);
        _f.local_278 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_278, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0xa;
        _f.local_1c8 += 0xf;
        LoadStringA(DAT_006f7348, 0x199d, (int)DAT_006dace0, 0xff);
        _f.local_27c = (int)DAT_006dace0;
        FUN_004039a0(_f.local_27c, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0xf;
        FUN_00427c40((int)(DAT_0069dc50 + *(char *)(DAT_006ad150 + FUN_00441710(DAT_006dc7e0) * 0x4c) * 0x14), 0xb9, _f.local_1c8, 0xb);
        _f.local_1c8 += 0xf;
        FUN_004039a0((int)(DAT_0069dc50 + *(char *)(DAT_006ad150 + FUN_00441710(DAT_006dc7e0) * 0x4c) * 0x14), 0xb9, _f.local_1c8, 0);
        return;
    case 0x48:
    case 0x4c:
        LoadStringA(DAT_006f7348, 0x199e, (int)DAT_006dace0, 0xff);
        _f.local_280 = (int)DAT_006dace0;
        strcpy((int)_f.local_1bc, _f.local_280);
        if (DAT_006e9328 == 8) {
            _f.local_90 = *(int *)(DAT_0071d168 + *(unsigned char *)(DAT_0069eb31 + *(unsigned char *)(DAT_006adb21 + DAT_006b7578 * 0xae) * 0xe78) * 4);
        }
        else {
            _f.local_90 = *(int *)(DAT_0071d168 + *(unsigned char *)(DAT_0069eb31 + DAT_006b7578 * 0xe78) * 4);
        }
        sprintf(strchr((int)_f.local_1bc, 0), " %s", _f.local_90);
        FUN_00477ad0((int)_f.local_1bc, (int)_f.local_1bc);
        if (DAT_006e9328 == 8) {
            LoadStringA(DAT_006f7348, 0x199f, (int)DAT_006dace0, 0xff);
            _f.local_284 = (int)DAT_006dace0;
            sprintf(strchr((int)_f.local_1bc, 0), _f.local_284, (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + *(unsigned char *)(DAT_006adb21 + DAT_006b7578 * 0xae) * 0xe78) * 0x14));
        }
        else {
            LoadStringA(DAT_006f7348, 0x199f, (int)DAT_006dace0, 0xff);
            _f.local_288 = (int)DAT_006dace0;
            sprintf(strchr((int)_f.local_1bc, 0), _f.local_288, (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + DAT_006b7578 * 0xe78) * 0x14));
        }
        FUN_00477ad0((int)_f.local_1bc, (int)_f.local_1bc);
        _f.local_1c8 += 0xf;
        FUN_004039a0((int)_f.local_1bc, 0x91, _f.local_1c8, 0);
        switch (DAT_006e9328) {
        case 4:
            _f.local_1cc = (int)(DAT_006b10e0 + *(char *)(DAT_006b3d30 + DAT_006b7578 * 0x4c) * 0x14);
            break;
        case 5:
            _f.local_1cc = (int)(DAT_006aceb0 + *(char *)(DAT_006ac4e0 + DAT_006b7578 * 0x4c) * 0x14);
            break;
        case 6:
            _f.local_1cc = (int)(DAT_0069dc50 + *(char *)(DAT_006ad150 + DAT_006b7578 * 0x4c) * 0x14);
            break;
        case 7:
            _f.local_1cc = (int)(DAT_006b30e0 + *(char *)(DAT_0069d240 + DAT_006b7578 * 0x4e) * 0x14);
            break;
        case 8:
            _f.local_1cc = FUN_004087b0(DAT_006b7578);
            break;
        }
        FUN_00477ad0(_f.local_1cc, (int)_f.local_84);
        LoadStringA(DAT_006f7348, 0x19a0, (int)DAT_006dace0, 0xff);
        _f.local_28c = (int)DAT_006dace0;
        sprintf((int)_f.local_1bc, _f.local_28c, (int)_f.local_84);
        _f.local_1c8 += 0xf;
        FUN_004039a0((int)_f.local_1bc, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0xf;
        LoadStringA(DAT_006f7348, 0x19a1, (int)DAT_006dace0, 0xff);
        _f.local_290 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_290, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0x1e;
        LoadStringA(DAT_006f7348, 0x19a2, (int)DAT_006dace0, 0xff);
        _f.local_294 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_294, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0xf;
        FUN_00427c40(_f.local_90, 0x91, _f.local_1c8, 0xb);
        _f.local_1c8 += 0xf;
        FUN_004039a0(_f.local_90, 0x91, _f.local_1c8, 0);
        return;
    case 0x4a:
        LoadStringA(DAT_006f7348, 0x2437, (int)DAT_006dace0, 0xff);
        _f.local_298 = (int)DAT_006dace0;
        sprintf((int)_f.local_1bc, _f.local_298, *(unsigned char *)(DAT_006adb29 + DAT_006b7424 * 0xae));
        _f.local_1c8 += 0x1e;
        FUN_004039a0((int)_f.local_1bc, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0x37;
        FUN_00427c40(FUN_004087b0(DAT_006b7424), 0x91, _f.local_1c8, 0xb);
        _f.local_1c8 += 0xf;
        FUN_004039a0(FUN_004087b0(DAT_006b7424), 0x91, _f.local_1c8, 0);
        return;
    case 0x49:
        LoadStringA(DAT_006f7348, 0x2436, (int)DAT_006dace0, 0xff);
        _f.local_29c = (int)DAT_006dace0;
        sprintf((int)_f.local_1bc, _f.local_29c, *(unsigned char *)(DAT_006adb29 + DAT_006b7424 * 0xae), FUN_004087b0(DAT_006b7424));
        _f.local_1c8 += 0x1e;
        FUN_004039a0((int)_f.local_1bc, 0x91, _f.local_1c8, 0);
        _f.local_90 = *(int *)(DAT_0071d168 + *(unsigned char *)(DAT_0069eb31 + *(unsigned char *)(DAT_006adb21 + DAT_006b7424 * 0xae) * 0xe78) * 4);
        _f.local_1c8 += 0x2d;
        FUN_00427c40(_f.local_90, 0x91, _f.local_1c8, 0xb);
        _f.local_1c8 += 0xf;
        FUN_004039a0(_f.local_90, 0x91, _f.local_1c8, 0);
        return;
    case 0x47:
        _f.local_1c8 += 0xf;
        LoadStringA(DAT_006f7348, 0x19a3, (int)DAT_006dace0, 0xff);
        _f.local_2a0 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_2a0, 0x91, _f.local_1c8, 0);
        switch (DAT_006e9328) {
        case 4:
            _f.local_1d4 = FUN_00441650(DAT_006dc7e0);
            _f.local_1cc = (int)(DAT_006b10e0 + *(char *)(DAT_006b3d30 + _f.local_1d4 * 0x4c) * 0x14);
            _f.local_1c4 = *(short *)(DAT_006b3d42 + _f.local_1d4 * 0x4c);
            break;
        case 5:
            _f.local_1d4 = FUN_004416b0(DAT_006dc7e0);
            _f.local_1cc = (int)(DAT_006aceb0 + *(char *)(DAT_006ac4e0 + _f.local_1d4 * 0x4c) * 0x14);
            _f.local_1c4 = *(short *)(DAT_006ac4f2 + _f.local_1d4 * 0x4c);
            break;
        case 6:
            _f.local_1d4 = FUN_00441710(DAT_006dc7e0);
            _f.local_1cc = (int)(DAT_0069dc50 + *(char *)(DAT_006ad150 + _f.local_1d4 * 0x4c) * 0x14);
            _f.local_1c4 = *(short *)(DAT_006ad162 + _f.local_1d4 * 0x4c);
            break;
        case 7:
            _f.local_1d4 = FUN_00441770(DAT_006dc7e0);
            _f.local_1cc = (int)(DAT_006b30e0 + *(char *)(DAT_0069d240 + _f.local_1d4 * 0x4e) * 0x14);
            _f.local_1c4 = *(short *)(DAT_0069d252 + _f.local_1d4 * 0x4e);
            break;
        case 8:
            _f.local_1cc = FUN_004087b0(DAT_0069c994);
            _f.local_1c4 = *(char *)(DAT_006adb36 + DAT_0069c994 * 0xae);
            break;
        }
        _f.local_1c8 += 0xf;
        LoadStringA(DAT_006f7348, _f.local_1c4 * 2 + 0x226, (int)DAT_006dace0, 0xff);
        _f.local_2a4 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_2a4, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0xf;
        LoadStringA(DAT_006f7348, _f.local_1c4 * 2 + 0x227, (int)DAT_006dace0, 0xff);
        _f.local_2a8 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_2a8, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0x2d;
        LoadStringA(DAT_006f7348, 0x19a2, (int)DAT_006dace0, 0xff);
        _f.local_2ac = (int)DAT_006dace0;
        FUN_004039a0(_f.local_2ac, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0xf;
        FUN_00427c40(_f.local_1cc, 0xb9, _f.local_1c8, 0xb);
        _f.local_1c8 += 0xf;
        FUN_004039a0(_f.local_1cc, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0xf;
        switch (DAT_006e9328) {
        case 8:
            LoadStringA(DAT_006f7348, 0x19a4, (int)DAT_006dace0, 0xff);
            _f.local_2b0 = (int)DAT_006dace0;
            FUN_004039a0(_f.local_2b0, 0x91, _f.local_1c8, 0);
            break;
        default:
            LoadStringA(DAT_006f7348, 4 - DAT_006e9328 + 0x12c, (int)DAT_006dace0, 0xff);
            _f.local_2b4 = (int)DAT_006dace0;
            FUN_004039a0(_f.local_2b4, FUN_004039a0("ex-", 0x91, _f.local_1c8, 0), _f.local_1c8, 0);
            break;
        }
        return;
    }
}
