// MATCH: exact
// Oracle function at virtual address 0x004dc5f0.

extern char DAT_005beb92[];
extern char DAT_005beb96[];
extern char DAT_005beb9a[];
extern char DAT_005beb9e[];
extern char DAT_005beba2[];
extern int DAT_0069c99c;
extern char DAT_0069eb31[];
extern char DAT_0069f4f8[];
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern char DAT_006e8a00[];
extern int DAT_006f7348;
extern char DAT_0071a8a0[];
extern char DAT_0071a8a4[];
extern char DAT_0071a8a8[];
extern char DAT_0071a8ac[];
extern char DAT_0071a8b0[];
extern char DAT_0071a8b4[];
extern char DAT_0071a8b8[];
extern char DAT_0071a8bc[];
extern char DAT_0071d168[];
extern int FUN_004039a0();
extern int FUN_00427c40();
extern int FUN_00477ad0();
extern int FUN_004a63f0();
extern int FUN_004a6420();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004dc5f0(int param_1)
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
        char local_f0[32];
        int local_d0;
        int local_cc;
        char local_c8[200];
    } _f;
#pragma pack(pop)

    _f.local_cc = 0x7c;
    LoadStringA(DAT_006f7348, 0xfe8, (int)DAT_006dace0, 0xff);
    _f.local_f4 = (int)DAT_006dace0;
    sprintf((int)_f.local_c8, _f.local_f4, FUN_00477ad0(*(int *)(DAT_0071d168 + *(unsigned char *)(DAT_0069eb31 + param_1 * 0xe78) * 4), (int)_f.local_f0));
    FUN_004039a0((int)_f.local_c8, 0x78, _f.local_cc, 0);
    _f.local_cc += 0x10;
    switch (((int (*)[735])(DAT_005beb92 + DAT_0069c99c * 0x2a))[param_1][0]) {
    case 0x14:
        LoadStringA(DAT_006f7348, 0x229e, (int)DAT_006dace0, 0xff);
        _f.local_f8 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_f8, 0x78, 0x64, 0);
        if ((unsigned int)*(int *)(DAT_0069f4f8 + param_1 * 0xe78) < 0x20) {
            LoadStringA(DAT_006f7348, 0x229f, (int)DAT_006dace0, 0xff);
            _f.local_fc = (int)DAT_006dace0;
            sprintf((int)_f.local_c8, _f.local_fc, FUN_004a63f0((int)DAT_0071a8a0, ((int (*)[735])(DAT_005beb96 + DAT_0069c99c * 0x2a))[param_1][0]));
            _f.local_cc += 0x10;
            FUN_004039a0((int)_f.local_c8, 0x78, _f.local_cc, 0);
        }
        else {
            LoadStringA(DAT_006f7348, 0x22a0, (int)DAT_006dace0, 0xff);
            _f.local_100 = (int)DAT_006dace0;
            sprintf((int)_f.local_c8, _f.local_100, FUN_004a63f0((int)DAT_0071a8a4, ((int (*)[735])(DAT_005beb96 + DAT_0069c99c * 0x2a))[param_1][0]));
            _f.local_cc += 0x10;
            FUN_004039a0((int)_f.local_c8, 0x78, _f.local_cc, 0);
        }
        LoadStringA(DAT_006f7348, 0x22a1, (int)DAT_006dace0, 0xff);
        _f.local_104 = (int)DAT_006dace0;
        sprintf((int)_f.local_c8, _f.local_104, FUN_004a63f0((int)DAT_0071a8ac, ((int (*)[735])(DAT_005beb9a + DAT_0069c99c * 0x2a))[param_1][0]), ((int (*)[735])(DAT_005beb9e + DAT_0069c99c * 0x2a))[param_1][0], FUN_004a6420((int)DAT_0071a8a8, ((int (*)[735])(DAT_005beba2 + DAT_0069c99c * 0x2a))[param_1][0]));
        _f.local_cc += 0x10;
        FUN_004039a0((int)_f.local_c8, 0x78, _f.local_cc, 0);
        LoadStringA(DAT_006f7348, 0xa18, (int)DAT_006dace0, 0xff);
        _f.local_d0 = (int)DAT_006dace0;
        LoadStringA(DAT_006f7348, 0x22a2, (int)DAT_006e8a00, 0xff);
        _f.local_108 = (int)DAT_006e8a00;
        sprintf((int)_f.local_c8, _f.local_108, _f.local_d0);
        FUN_004039a0((int)_f.local_c8, 0x78, 0x57, 0);
        break;
    case 0x15:
        LoadStringA(DAT_006f7348, 0x22a3, (int)DAT_006dace0, 0xff);
        _f.local_10c = (int)DAT_006dace0;
        FUN_004039a0(_f.local_10c, 0x78, 0x64, 0);
        if ((unsigned int)*(int *)(DAT_0069f4f8 + param_1 * 0xe78) > 0) {
            LoadStringA(DAT_006f7348, 0x22a4, (int)DAT_006dace0, 0xff);
            _f.local_110 = (int)DAT_006dace0;
            sprintf((int)_f.local_c8, _f.local_110, FUN_004a63f0((int)DAT_0071a8b0, ((int (*)[735])(DAT_005beb96 + DAT_0069c99c * 0x2a))[param_1][0]));
            _f.local_cc += 0x10;
            FUN_004039a0((int)_f.local_c8, 0x78, _f.local_cc, 0);
            LoadStringA(DAT_006f7348, 0x22a5, (int)DAT_006dace0, 0xff);
            _f.local_114 = (int)DAT_006dace0;
            sprintf((int)_f.local_c8, _f.local_114, FUN_004a63f0((int)DAT_0071a8b8, ((int (*)[735])(DAT_005beb9a + DAT_0069c99c * 0x2a))[param_1][0]), ((int (*)[735])(DAT_005beba2 + DAT_0069c99c * 0x2a))[param_1][0], FUN_004a6420((int)DAT_0071a8b4, ((int (*)[735])(DAT_005beb9e + DAT_0069c99c * 0x2a))[param_1][0]));
            _f.local_cc += 0x10;
            FUN_004039a0((int)_f.local_c8, 0x78, _f.local_cc, 0);
        }
        else {
            LoadStringA(DAT_006f7348, 0x22a6, (int)DAT_006dace0, 0xff);
            _f.local_118 = (int)DAT_006dace0;
            sprintf((int)_f.local_c8, _f.local_118, FUN_004a63f0((int)DAT_0071a8bc, ((int (*)[735])(DAT_005beb96 + DAT_0069c99c * 0x2a))[param_1][0]));
            _f.local_cc += 0x10;
            FUN_004039a0((int)_f.local_c8, 0x78, _f.local_cc, 0);
            _f.local_cc += 0x10;
            LoadStringA(DAT_006f7348, 0x22a7, (int)DAT_006dace0, 0xff);
            _f.local_11c = (int)DAT_006dace0;
            FUN_004039a0(_f.local_11c, 0x78, _f.local_cc, 0);
        }
        LoadStringA(DAT_006f7348, 0xa18, (int)DAT_006dace0, 0xff);
        _f.local_d0 = (int)DAT_006dace0;
        LoadStringA(DAT_006f7348, 0x22a2, (int)DAT_006e8a00, 0xff);
        _f.local_120 = (int)DAT_006e8a00;
        sprintf((int)_f.local_c8, _f.local_120, _f.local_d0);
        FUN_004039a0((int)_f.local_c8, 0x78, 0x57, 0);
        break;
    }
    FUN_00427c40(_f.local_d0, 0x122, _f.local_cc + 0x20, 0xb);
    DAT_006dd4f8 = 0xb;
    FUN_004039a0(_f.local_d0, 0x122, _f.local_cc + 0x32, 0);
}
