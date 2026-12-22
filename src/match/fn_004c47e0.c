// MATCH: exact
// Oracle function at virtual address 0x004c47e0.

extern unsigned char DAT_005ca094;
extern char DAT_005ca184[];
extern char DAT_005ca188[];
extern char DAT_005ca18c[];
extern char DAT_005ca190[];
extern char DAT_005ca194[];
extern char DAT_005ca198[];
extern short DAT_0069ced0;
extern short DAT_0069ced2;
extern char DAT_0069cede[];
extern short DAT_0069cefa;
extern unsigned short DAT_0069cefc;
extern char DAT_006b65f0[];
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_00719900[];
extern char DAT_00719904[];
extern char DAT_0071d30c[];
extern char DAT_0071e6f8[];
extern int FUN_004039a0();
extern int FUN_0040bd30();
extern int FUN_0045b630();
extern int FUN_00477ad0();
extern int FUN_004a63f0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void FUN_004c47e0(void)
{
#pragma pack(push, 1)
    struct {
        int local_154;
        int local_150;
        int local_14c;
        int local_148;
        int local_144;
        int local_140;
        int local_13c;
        int local_138;
        int local_134;
        int local_130;
        int local_12c;
        int local_128;
        int local_124;
        int local_120;
        int local_11c;
        int local_118;
        int local_114;
        int local_110;
        int local_10c;
        int local_108;
        int local_104;
        int local_100;
        int local_fc;
        int local_f8;
        int local_f4;
        char local_f0[3];
        char local_ed[1];
        int local_ec;
        int local_e8;
        unsigned char local_e4;
        char pad_1[3];
        char local_e0[4];
        int local_dc;
        int local_d8;
        int local_d4;
        unsigned char local_d0;
        char pad_2[3];
        int local_cc;
        char local_c8[192];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_d8 = 0x4b;
    _f.local_4 = 0x3c;
    _f.local_8 = 0x55;
    _f.local_d0 = *(char *)(DAT_005ca184 + DAT_005ca094 * 0x2c);
    *(int *)_f.local_f0 = *(int *)(DAT_005ca188 + DAT_005ca094 * 0x2c);
    _f.local_dc = *(int *)(DAT_005ca18c + DAT_005ca094 * 0x2c);
    _f.local_e8 = *(int *)(DAT_005ca190 + DAT_005ca094 * 0x2c);
    _f.local_cc = *(int *)(DAT_005ca194 + DAT_005ca094 * 0x2c);
    _f.local_ec = *(int *)(DAT_005ca198 + DAT_005ca094 * 0x2c);
    switch (_f.local_d0) {
    case 4:
        FUN_0040bd30(0x2f);
        DAT_006dd4f8 = 0xb;
        LoadStringA(DAT_006f7348, 0x3b2f, (int)DAT_006dace0, 0xff);
        _f.local_f4 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_f4, _f.local_4, 0x28, 4);
        DAT_006dd4f8 = 0xdc;
        _f.local_d8 += 0x10;
        LoadStringA(DAT_006f7348, 0x1b26, (int)DAT_006dace0, 0xff);
        _f.local_f8 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_f8, _f.local_4, _f.local_d8, 0);
        *(int *)_f.local_f0 = *(int *)(DAT_005ca188 + DAT_005ca094 * 0x2c);
        *(int *)_f.local_f0 = *(int *)(DAT_005ca18c + DAT_005ca094 * 0x2c);
        *(int *)_f.local_f0 = *(int *)(DAT_005ca190 + DAT_005ca094 * 0x2c);
        *(int *)_f.local_f0 = *(int *)(DAT_005ca194 + DAT_005ca094 * 0x2c);
        FUN_00477ad0((int)(DAT_006b65f0 + *(int *)(DAT_005ca18c + DAT_005ca094 * 0x2c) * 0x94), (int)_f.local_c8);
        DAT_006dd4f8 = 0xb;
        _f.local_d8 += 6;
        _f.local_d8 += 0x10;
        _f.local_d4 = FUN_004039a0((int)_f.local_c8, _f.local_8, _f.local_d8, 0);
        if (*(int *)(DAT_005ca194 + DAT_005ca094 * 0x2c) != -2) {
            DAT_006dd4f8 = 0xdc;
            LoadStringA(DAT_006f7348, 0x22e0, (int)DAT_006dace0, 0xff);
            _f.local_fc = (int)DAT_006dace0;
            _f.local_d4 = FUN_004039a0(_f.local_fc, _f.local_d4, _f.local_d8, 0);
            DAT_006dd4f8 = 0xb;
            FUN_004039a0((int)(DAT_006b65f0 + *(int *)(DAT_005ca194 + DAT_005ca094 * 0x2c) * 0x94), _f.local_d4, _f.local_d8, 0);
        }
        _f.local_d8 += 0x10;
        DAT_006dd4f8 = 0xdc;
        _f.local_d8 += 0x10;
        LoadStringA(DAT_006f7348, 0x1b27, (int)DAT_006dace0, 0xff);
        _f.local_100 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_100, _f.local_4, _f.local_d8, 0);
        FUN_00477ad0((int)(DAT_006b65f0 + *(int *)(DAT_005ca188 + DAT_005ca094 * 0x2c) * 0x94), (int)_f.local_c8);
        DAT_006dd4f8 = 0xb;
        _f.local_d8 += 0x10;
        _f.local_d4 = FUN_004039a0((int)_f.local_c8, _f.local_8, _f.local_d8, 0);
        if (*(int *)(DAT_005ca190 + DAT_005ca094 * 0x2c) != -2) {
            DAT_006dd4f8 = 0xdc;
            LoadStringA(DAT_006f7348, 0x22e0, (int)DAT_006dace0, 0xff);
            _f.local_104 = (int)DAT_006dace0;
            _f.local_d4 = FUN_004039a0(_f.local_104, _f.local_d4, _f.local_d8, 0);
            DAT_006dd4f8 = 0xb;
            FUN_004039a0((int)(DAT_006b65f0 + *(int *)(DAT_005ca190 + DAT_005ca094 * 0x2c) * 0x94), _f.local_d4, _f.local_d8, 0);
        }
        return;
    case 2:
        FUN_0040bd30(0x2e);
        DAT_006dd4f8 = 0xb;
        LoadStringA(DAT_006f7348, 0x3b30, (int)DAT_006dace0, 0xff);
        _f.local_108 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_108, _f.local_4, 0x28, 4);
        DAT_006dd4f8 = 0xdc;
        _f.local_d8 += 0x10;
        LoadStringA(DAT_006f7348, 0x1b28, (int)DAT_006dace0, 0xff);
        _f.local_10c = (int)DAT_006dace0;
        FUN_004039a0(_f.local_10c, _f.local_4, _f.local_d8, 0);
        _f.local_d8 += 0x10;
        LoadStringA(DAT_006f7348, 0x1b2a, (int)DAT_006dace0, 0xff);
        _f.local_110 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_110, _f.local_4, _f.local_d8, 0);
        if (_f.local_cc != 0 && _f.local_ec != 0 && _f.local_e8 != 0) {
            LoadStringA(DAT_006f7348, 0x1b2e, (int)DAT_006dace0, 0xff);
            _f.local_114 = (int)DAT_006dace0;
            sprintf((int)_f.local_c8, _f.local_114, FUN_004a63f0((int)DAT_00719900, _f.local_e8));
        }
        else {
            if (_f.local_ec != 0 && _f.local_e8 != 0) {
                LoadStringA(DAT_006f7348, 0x1b2d, (int)DAT_006dace0, 0xff);
                _f.local_118 = (int)DAT_006dace0;
                sprintf((int)_f.local_c8, _f.local_118, FUN_004a63f0((int)DAT_00719904, _f.local_e8));
            }
            else {
                if (_f.local_cc != 0) {
                    LoadStringA(DAT_006f7348, 0x1b2c, (int)DAT_006dace0, 0xff);
                    _f.local_11c = (int)DAT_006dace0;
                    strcpy((int)_f.local_c8, _f.local_11c);
                }
                else {
                    LoadStringA(DAT_006f7348, 0x1b2b, (int)DAT_006dace0, 0xff);
                    _f.local_120 = (int)DAT_006dace0;
                    strcpy((int)_f.local_c8, _f.local_120);
                }
            }
        }
        _f.local_d8 += 0x10;
        FUN_004039a0((int)_f.local_c8, _f.local_4, _f.local_d8, 0);
        return;
    case 1:
    case 3:
        FUN_0040bd30(0x2f);
        DAT_006dd4f8 = 0xb;
        LoadStringA(DAT_006f7348, 0x3b2f, (int)DAT_006dace0, 0xff);
        _f.local_124 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_124, _f.local_4, 0x28, 4);
        DAT_006dd4f8 = 0xdc;
        if (_f.local_d0 == 3) {
            _f.local_d8 += 0x10;
            LoadStringA(DAT_006f7348, 0x1b2f, (int)DAT_006dace0, 0xff);
            _f.local_128 = (int)DAT_006dace0;
            FUN_004039a0(_f.local_128, _f.local_4, _f.local_d8, 0);
            _f.local_d8 += 0x10;
            LoadStringA(DAT_006f7348, 0x1b30, (int)DAT_006dace0, 0xff);
            _f.local_12c = (int)DAT_006dace0;
            FUN_004039a0(_f.local_12c, _f.local_4, _f.local_d8, 0);
        }
        else {
            if (_f.local_d0 == 1) {
                _f.local_d8 += 0x10;
                LoadStringA(DAT_006f7348, 0x1b2f, (int)DAT_006dace0, 0xff);
                _f.local_130 = (int)DAT_006dace0;
                FUN_004039a0(_f.local_130, _f.local_4, _f.local_d8, 0);
                _f.local_d8 += 0x10;
                LoadStringA(DAT_006f7348, 0x1b31, (int)DAT_006dace0, 0xff);
                _f.local_134 = (int)DAT_006dace0;
                FUN_004039a0(_f.local_134, _f.local_4, _f.local_d8, 0);
            }
        }
        _f.local_d8 += 6;
        DAT_006dd4f8 = 0xb;
        if ((*(int *)_f.local_ed & 0x20) != 0) {
            if (DAT_0069ced2 > DAT_0069ced0) {
                _f.local_d8 += 0x10;
                LoadStringA(DAT_006f7348, 0x1b32, (int)DAT_006dace0, 0xff);
                _f.local_138 = (int)DAT_006dace0;
                FUN_004039a0(_f.local_138, _f.local_8, _f.local_d8, 0);
            }
            else {
                _f.local_d8 += 0x10;
                LoadStringA(DAT_006f7348, 0x1b33, (int)DAT_006dace0, 0xff);
                _f.local_13c = (int)DAT_006dace0;
                FUN_004039a0(_f.local_13c, _f.local_8, _f.local_d8, 0);
            }
        }
        if ((*(int *)_f.local_ed & 0x10) != 0) {
            LoadStringA(DAT_006f7348, 0x1b34, (int)DAT_006dace0, 0xff);
            _f.local_140 = (int)DAT_006dace0;
            sprintf((int)_f.local_c8, _f.local_140, DAT_0069cefa);
            _f.local_d8 += 0x10;
            FUN_004039a0((int)_f.local_c8, _f.local_8, _f.local_d8, 0);
        }
        for (_f.local_e4 = 0; _f.local_e4 < 0x1c; _f.local_e4++) {
            if ((*(int *)_f.local_f0 & 1 << (char)_f.local_e4) != 0) {
                if (_f.local_e4 < 9) {
                    if ((DAT_0069cefc & 1 << (char)_f.local_e4) != 0) {
                        LoadStringA(DAT_006f7348, 0x1b35, (int)DAT_006dace0, 0xff);
                        _f.local_144 = (int)DAT_006dace0;
                        sprintf((int)_f.local_c8, _f.local_144, *(int *)(DAT_0071e6f8 + _f.local_e4 * 4));
                    }
                    else {
                        LoadStringA(DAT_006f7348, 0x1b36, (int)DAT_006dace0, 0xff);
                        _f.local_148 = (int)DAT_006dace0;
                        sprintf((int)_f.local_c8, _f.local_148, *(int *)(DAT_0071e6f8 + _f.local_e4 * 4));
                    }
                    _f.local_d8 += 0x10;
                    FUN_004039a0((int)_f.local_c8, _f.local_8, _f.local_d8, 0);
                }
                else {
                    if (_f.local_e4 != 0x14 && _f.local_e4 != 0x19) {
                        if (*(char *)(DAT_0069cede + _f.local_e4) == 0) {
                            LoadStringA(DAT_006f7348, 0x1b37, (int)DAT_006dace0, 0xff);
                            _f.local_14c = (int)DAT_006dace0;
                            sprintf((int)_f.local_c8, _f.local_14c, *(int *)(DAT_0071d30c + _f.local_e4 * 4));
                        }
                        else {
                            if (*(char *)(DAT_0069cede + _f.local_e4) == 0xf) {
                                LoadStringA(DAT_006f7348, 0x1b38, (int)DAT_006dace0, 0xff);
                                _f.local_150 = (int)DAT_006dace0;
                                sprintf((int)_f.local_c8, _f.local_150, *(int *)(DAT_0071d30c + _f.local_e4 * 4));
                            }
                            else {
                                LoadStringA(DAT_006f7348, 0x1b39, (int)DAT_006dace0, 0xff);
                                _f.local_154 = (int)DAT_006dace0;
                                sprintf((int)_f.local_c8, _f.local_154, *(int *)(DAT_0071d30c + _f.local_e4 * 4), FUN_0045b630(0, 0, _f.local_e4 - 9, *(char *)(DAT_0069cede + _f.local_e4), (int)_f.local_e0));
                            }
                        }
                        _f.local_d8 += 0x10;
                        FUN_004039a0((int)_f.local_c8, _f.local_8, _f.local_d8, 0);
                    }
                }
            }
        }
        return;
    }
}
