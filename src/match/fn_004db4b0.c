// MATCH: exact
// Oracle function at virtual address 0x004db4b0.

extern char DAT_005beb92[];
extern int DAT_0069c99c;
extern char DAT_006b10e0[];
extern char DAT_006b3d30[];
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071a890[];
extern char DAT_0071d330[];
extern int FUN_004039a0();
extern int FUN_004087b0();
extern int FUN_00427c40();
extern int FUN_00441650();
extern int FUN_004417d0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004db4b0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_108;
        int local_104;
        int local_100;
        int local_fc;
        int local_f8;
        int local_f4;
        int local_f0;
        int local_ec;
        int local_e8;
        int local_e4;
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        int local_cc;
        char local_c8[200];
    } _f;
#pragma pack(pop)

    _f.local_dc = 0x69;
    _f.local_e8 = 0;
    _f.local_e4 = 0;
    LoadStringA(DAT_006f7348, 0xfd2, (int)DAT_006dace0, 0xff);
    _f.local_ec = (int)DAT_006dace0;
    FUN_004039a0(_f.local_ec, 0x78, 0x64, 0);
    LoadStringA(DAT_006f7348, 0xfd3, (int)DAT_006dace0, 0xff);
    _f.local_f0 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_f0, 0x78, 0x57, 0);
    _f.local_dc += 0x14;
    LoadStringA(DAT_006f7348, 0xfd4, (int)DAT_006dace0, 0xff);
    _f.local_f4 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_f4, 0x78, _f.local_dc, 0);
    LoadStringA(DAT_006f7348, 0xfd5, (int)DAT_006dace0, 0xff);
    _f.local_f8 = (int)DAT_006dace0;
    sprintf((int)_f.local_c8, _f.local_f8);
    _f.local_dc += 0x10;
    FUN_004039a0((int)_f.local_c8, 0x78, _f.local_dc, 0);
    LoadStringA(DAT_006f7348, 0xfd6, (int)DAT_006dace0, 0xff);
    _f.local_fc = (int)DAT_006dace0;
    sprintf((int)_f.local_c8, _f.local_fc);
    _f.local_dc += 0x10;
    FUN_004039a0((int)_f.local_c8, 0x78, _f.local_dc, 0);
    _f.local_cc = _f.local_dc;
    for (_f.local_d8 = 0; _f.local_d8 < 3; _f.local_d8++) {
        _f.local_d0 = _f.local_d8 * 0x82 + 0x78;
        _f.local_dc = _f.local_cc;
        _f.local_e0 = 0;
        if (_f.local_d8 != 2 || FUN_004417d0(param_1, _f.local_d8) != 0) {
            sprintf((int)_f.local_c8, (int)DAT_0071a890, FUN_004087b0(FUN_004417d0(param_1, _f.local_d8) - 1));
            _f.local_dc += 0x10;
            FUN_004039a0((int)_f.local_c8, _f.local_d0, _f.local_dc, 0);
            _f.local_dc += 3;
            for (_f.local_d4 = 0; _f.local_d4 < 0x11 && _f.local_e0 < 3; _f.local_d4++) {
                if ((*(int *)((int)((unsigned int)(int)DAT_005beb92 + ((param_1 + 0) * 0xb7c) + DAT_0069c99c * 0x2a) + _f.local_d8 * 4) & 1 << _f.local_d4) != 0) {
                    _f.local_dc += 0x10;
                    FUN_004039a0(*(int *)(DAT_0071d330 + _f.local_d4 * 4), _f.local_d0, _f.local_dc, 0);
                    _f.local_e0++;
                }
            }
            if (_f.local_e0 >= 3) {
                _f.local_e4 = 1;
            }
            if (*(int *)((int)((unsigned int)(int)DAT_005beb92 + ((param_1 + 0) * 0xb7c) + DAT_0069c99c * 0x2a) + _f.local_d8 * 4) == 0) {
                _f.local_dc += 0x10;
                LoadStringA(DAT_006f7348, 0xfd8, (int)DAT_006dace0, 0xff);
                _f.local_100 = (int)DAT_006dace0;
                FUN_004039a0(_f.local_100, _f.local_d0, _f.local_dc, 0);
            }
        }
        if ((_f.local_e8 + 0) < _f.local_dc) {
            _f.local_e8 = _f.local_dc;
        }
    }
    _f.local_dc = _f.local_e8;
    if (_f.local_e4 != 0) {
        _f.local_dc += 0x10;
        LoadStringA(DAT_006f7348, 0x2295, (int)DAT_006dace0, 0xff);
        _f.local_104 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_104, 0x78, _f.local_dc, 0);
    }
    _f.local_dc += 0x10;
    LoadStringA(DAT_006f7348, 0xfd9, (int)DAT_006dace0, 0xff);
    _f.local_108 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_108, 0x78, _f.local_dc, 0);
    FUN_00427c40((int)(DAT_006b10e0 + *(char *)(DAT_006b3d30 + FUN_00441650(param_1) * 0x4c) * 0x14), 0x122, _f.local_dc + 0x20, 0xb);
    DAT_006dd4f8 = 0xb;
    FUN_004039a0((int)(DAT_006b10e0 + *(char *)(DAT_006b3d30 + FUN_00441650(param_1) * 0x4c) * 0x14), 0x122, _f.local_dc + 0x32, 0);
}
