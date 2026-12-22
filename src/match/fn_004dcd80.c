// MATCH: exact
// Oracle function at virtual address 0x004dcd80.

extern char DAT_005beb92[];
extern char DAT_005beb96[];
extern int DAT_0069c99c;
extern char DAT_0069eb50[];
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern char DAT_006dfa30[];
extern char DAT_006e8a00[];
extern int DAT_006f7348;
extern char DAT_0071e648[];
extern int FUN_004039a0();
extern int FUN_00427c40();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004dcd80(int param_1)
{
#pragma pack(push, 1)
    struct {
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
        char local_cc[200];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_d0 = 0x8c;
    switch (*(int *)(DAT_005beb92 + (param_1 + 0) * 0xb7c + DAT_0069c99c * 0x2a)) {
    case 2:
        LoadStringA(DAT_006f7348, 0x1018, (int)DAT_006dace0, 0xff);
        _f.local_d8 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_d8, 0x78, 0x64, 0);
        LoadStringA(DAT_006f7348, 0x238d, (int)DAT_006dace0, 0xff);
        _f.local_dc = (int)DAT_006dace0;
        FUN_004039a0(_f.local_dc, 0x78, _f.local_d0, 0);
        LoadStringA(DAT_006f7348, 0x22ad, (int)DAT_006dace0, 0xff);
        _f.local_e0 = (int)DAT_006dace0;
        sprintf((int)_f.local_cc, _f.local_e0, (int)(DAT_006dfa30 + *(int *)(DAT_005beb96 + (param_1 + 0) * 0xb7c + DAT_0069c99c * 0x2a) * 0x24));
        _f.local_d0 += 0x10;
        _f.local_4 = FUN_004039a0((int)_f.local_cc, 0x78, _f.local_d0, 0);
        LoadStringA(DAT_006f7348, 0xa18, (int)DAT_006e8a00, 0xff);
        _f.local_d4 = (int)DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x22a2, (int)DAT_006dace0, 0xff);
        _f.local_e4 = (int)DAT_006dace0;
        sprintf((int)_f.local_cc, _f.local_e4, _f.local_d4);
        FUN_004039a0((int)_f.local_cc, 0x78, 0x57, 0);
        break;
    case 0:
        LoadStringA(DAT_006f7348, 0x1018, (int)DAT_006dace0, 0xff);
        _f.local_e8 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_e8, 0x78, 0x64, 0);
        LoadStringA(DAT_006f7348, 0x22a8, (int)DAT_006dace0, 0xff);
        _f.local_ec = (int)DAT_006dace0;
        sprintf((int)_f.local_cc, _f.local_ec, (int)(DAT_006dfa30 + *(int *)(DAT_005beb96 + (param_1 + 0) * 0xb7c + DAT_0069c99c * 0x2a) * 0x24));
        _f.local_4 = FUN_004039a0((int)_f.local_cc, 0x78, _f.local_d0, 0);
        LoadStringA(DAT_006f7348, 0x22ab, (int)DAT_006dace0, 0xff);
        _f.local_f0 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_f0, _f.local_4, _f.local_d0, 0);
        _f.local_d0 += 0x10;
        LoadStringA(DAT_006f7348, 0x22ac, (int)DAT_006dace0, 0xff);
        _f.local_f4 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_f4, 0x78, _f.local_d0, 0);
        LoadStringA(DAT_006f7348, 0xa18, (int)DAT_006e8a00, 0xff);
        _f.local_d4 = (int)DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x22a2, (int)DAT_006dace0, 0xff);
        _f.local_f8 = (int)DAT_006dace0;
        sprintf((int)_f.local_cc, _f.local_f8, _f.local_d4);
        FUN_004039a0((int)_f.local_cc, 0x78, 0x57, 0);
        break;
    case 1:
        LoadStringA(DAT_006f7348, 0x1018, (int)DAT_006dace0, 0xff);
        _f.local_fc = (int)DAT_006dace0;
        FUN_004039a0(_f.local_fc, 0x78, 0x64, 0);
        LoadStringA(DAT_006f7348, 0x1019, (int)DAT_006dace0, 0xff);
        _f.local_100 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_100, 0x78, _f.local_d0 - 0x10, 0);
        _f.local_d0 += 0x10;
        LoadStringA(DAT_006f7348, 0x101a, (int)DAT_006dace0, 0xff);
        _f.local_104 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_104, 0x78, _f.local_d0, 0);
        _f.local_d0 += 0x10;
        LoadStringA(DAT_006f7348, 0x101b, (int)DAT_006dace0, 0xff);
        _f.local_108 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_108, 0x78, _f.local_d0, 0);
        _f.local_d4 = *(int *)(DAT_0071e648 + *(unsigned char *)(DAT_0069eb50 + param_1 * 0xe78) * 4);
        LoadStringA(DAT_006f7348, 0x101c, (int)DAT_006dace0, 0xff);
        _f.local_10c = (int)DAT_006dace0;
        sprintf((int)_f.local_cc, _f.local_10c, _f.local_d4);
        FUN_004039a0((int)_f.local_cc, 0x78, 0x57, 0);
        break;
    }
    FUN_00427c40(_f.local_d4, 0x122, _f.local_d0 + 0x20, 0xb);
    DAT_006dd4f8 = 0xb;
    FUN_004039a0(_f.local_d4, 0x122, _f.local_d0 + 0x32, 0);
}
