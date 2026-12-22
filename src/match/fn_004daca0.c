// MATCH: exact
// Oracle function at virtual address 0x004daca0.

extern char DAT_005beb92[];
extern char DAT_005beb96[];
extern int DAT_0069c99c;
extern char DAT_006adb8b[];
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int FUN_004039a0();
extern int FUN_004087b0();
extern int FUN_00427c40();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void FUN_004daca0(int param_1)
{
#pragma pack(push, 1)
    struct {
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

    _f.local_d4 = 0x68;
    LoadStringA(DAT_006f7348, 0xfaa, (int)DAT_006dace0, 0xff);
    _f.local_d8 = (int)DAT_006dace0;
    sprintf((int)_f.local_c8, _f.local_d8);
    FUN_004039a0((int)_f.local_c8, 0x78, 0x57, 0);
    _f.local_d4 += 0x10;
    LoadStringA(DAT_006f7348, 0xfab, (int)DAT_006dace0, 0xff);
    _f.local_dc = (int)DAT_006dace0;
    _f.local_d0 = FUN_004039a0(_f.local_dc, 0x78, _f.local_d4, 0);
    _f.local_d4 += 0x10;
    switch (*(int *)(DAT_005beb96 + param_1 * 0xb7c + DAT_0069c99c * 0x2a)) {
    case 0:
        LoadStringA(DAT_006f7348, 0xfc1, (int)DAT_006dace0, 0xff);
        _f.local_e0 = (int)DAT_006dace0;
        sprintf((int)_f.local_c8, _f.local_e0, FUN_004087b0(*(int *)(DAT_005beb92 + param_1 * 0xb7c + DAT_0069c99c * 0x2a)));
        _f.local_d4 += 0x10;
        _f.local_d0 = FUN_004039a0((int)_f.local_c8, 0x78, _f.local_d4, 0);
        _f.local_cc = *(char *)(DAT_006adb8b + *(int *)(DAT_005beb92 + param_1 * 0xb7c + DAT_0069c99c * 0x2a) * 0xae);
        LoadStringA(DAT_006f7348, 0xfc2, (int)DAT_006dace0, 0xff);
        _f.local_e4 = (int)DAT_006dace0;
        sprintf((int)_f.local_c8, _f.local_e4, _f.local_cc);
        _f.local_d4 += 0x10;
        _f.local_d0 = FUN_004039a0((int)_f.local_c8, 0x78, _f.local_d4, 0);
        break;
    default:
        if ((unsigned int)*(int *)(DAT_005beb96 + param_1 * 0xb7c + DAT_0069c99c * 0x2a) >= 0x64) {
            _f.local_d4 += 0x10;
            LoadStringA(DAT_006f7348, 0xc80, (int)DAT_006dace0, 0xff);
            _f.local_e8 = (int)DAT_006dace0;
            _f.local_d0 = FUN_004039a0(_f.local_e8, 0x78, _f.local_d4, 0);
            LoadStringA(DAT_006f7348, 0xc81, (int)DAT_006dace0, 0xff);
            _f.local_ec = (int)DAT_006dace0;
            sprintf((int)_f.local_c8, _f.local_ec, FUN_004087b0(*(int *)(DAT_005beb92 + param_1 * 0xb7c + DAT_0069c99c * 0x2a)));
            _f.local_d4 += 0x10;
            _f.local_d0 = FUN_004039a0((int)_f.local_c8, 0x78, _f.local_d4, 0);
            _f.local_d4 += 0x10;
            LoadStringA(DAT_006f7348, 0xc82, (int)DAT_006dace0, 0xff);
            _f.local_f0 = (int)DAT_006dace0;
            _f.local_d0 = FUN_004039a0(_f.local_f0, 0x78, _f.local_d4, 0);
        }
        else {
            _f.local_d4 += 0x10;
            LoadStringA(DAT_006f7348, 0xfac, (int)DAT_006dace0, 0xff);
            _f.local_f4 = (int)DAT_006dace0;
            _f.local_d0 = FUN_004039a0(_f.local_f4, 0x78, _f.local_d4, 0);
            LoadStringA(DAT_006f7348, 0xfad, (int)DAT_006dace0, 0xff);
            _f.local_f8 = (int)DAT_006dace0;
            sprintf((int)_f.local_c8, _f.local_f8, FUN_004087b0(*(int *)(DAT_005beb92 + param_1 * 0xb7c + DAT_0069c99c * 0x2a)));
            _f.local_d4 += 0x10;
            _f.local_d0 = FUN_004039a0((int)_f.local_c8, 0x78, _f.local_d4, 0);
            switch (*(int *)(DAT_005beb96 + param_1 * 0xb7c + DAT_0069c99c * 0x2a)) {
            case 1:
                LoadStringA(DAT_006f7348, 0xfae, (int)DAT_006dace0, 0xff);
                _f.local_fc = (int)DAT_006dace0;
                sprintf((int)_f.local_c8, _f.local_fc);
                break;
            case 2:
                LoadStringA(DAT_006f7348, 0xfaf, (int)DAT_006dace0, 0xff);
                _f.local_100 = (int)DAT_006dace0;
                sprintf((int)_f.local_c8, _f.local_100);
                break;
            case 3:
                LoadStringA(DAT_006f7348, 0xfb0, (int)DAT_006dace0, 0xff);
                _f.local_104 = (int)DAT_006dace0;
                sprintf((int)_f.local_c8, _f.local_104);
                break;
            case 4:
                LoadStringA(DAT_006f7348, 0xfb1, (int)DAT_006dace0, 0xff);
                _f.local_108 = (int)DAT_006dace0;
                sprintf((int)_f.local_c8, _f.local_108);
                break;
            case 5:
                LoadStringA(DAT_006f7348, 0xfbe, (int)DAT_006dace0, 0xff);
                _f.local_10c = (int)DAT_006dace0;
                sprintf((int)_f.local_c8, _f.local_10c);
                break;
            default:
                LoadStringA(DAT_006f7348, 0xfbf, (int)DAT_006dace0, 0xff);
                _f.local_110 = (int)DAT_006dace0;
                sprintf((int)_f.local_c8, _f.local_110);
                break;
            }
            _f.local_d0 = FUN_004039a0((int)_f.local_c8, _f.local_d0, _f.local_d4, 0);
        }
        break;
    }
    if (*(int *)(DAT_005beb96 + param_1 * 0xb7c + DAT_0069c99c * 0x2a) == 0x64) {
        LoadStringA(DAT_006f7348, 0xc83, (int)DAT_006dace0, 0xff);
        _f.local_114 = (int)DAT_006dace0;
        strcpy((int)_f.local_c8, _f.local_114);
    }
    else {
        LoadStringA(DAT_006f7348, 0xfc0, (int)DAT_006dace0, 0xff);
        _f.local_118 = (int)DAT_006dace0;
        strcpy((int)_f.local_c8, _f.local_118);
    }
    _f.local_d4 += 0x20;
    _f.local_d0 = FUN_004039a0((int)_f.local_c8, 0x78, _f.local_d4, 0);
    LoadStringA(DAT_006f7348, 0xfca, (int)DAT_006dace0, 0xff);
    _f.local_11c = (int)DAT_006dace0;
    FUN_00427c40(_f.local_11c, 0x122, _f.local_d4 + 0x20, 0xb);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0xfca, (int)DAT_006dace0, 0xff);
    _f.local_120 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_120, 0x122, _f.local_d4 + 0x32, 0);
}
