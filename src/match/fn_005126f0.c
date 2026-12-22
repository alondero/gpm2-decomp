// MATCH: exact
// Oracle function at virtual address 0x005126f0.

extern int DAT_00638ba8;
extern char DAT_00647460[];
extern char DAT_00651b50[];
extern short DAT_0066d40a;
extern unsigned char DAT_0066dc37;
extern char DAT_0069eb3b[];
extern char DAT_006dace0[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_0071d330[];
extern int FUN_004087b0();
extern int FUN_00512f50();
extern int FUN_00520450();
extern int FUN_00521d40();
extern int FUN_00527180();
extern int FUN_00531b00();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strchr();

void FUN_005126f0(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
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
        int local_c8;
        int local_c4;
        int local_c0;
        int local_bc;
        int local_b8;
        int local_b4;
        int local_b0;
        int local_ac;
        int local_a8;
        int local_a4;
        int local_a0;
        int local_9c;
        char local_98[152];
    } _f;
#pragma pack(pop)

    _f.local_a0 = param_3;
    _f.local_9c = FUN_00527180(param_1);
    _f.local_a4 = FUN_00520450(FUN_004087b0(*(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x22)));
    switch (param_3) {
    case 0x67:
    case 0x69:
    case 0x6a:
    case 0x71:
        if (DAT_0066dc37 != 5 && *(unsigned char *)(DAT_0069eb3b + *(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) == 1 && *(unsigned char *)(DAT_00651b50 + param_1) == 0) {
            LoadStringA(DAT_006f7348, 0x242d, (int)DAT_006dace0, 0xff);
            _f.local_a8 = (int)DAT_006dace0;
            sprintf((int)_f.local_98, _f.local_a8, _f.local_a4);
            if (*(char *)(DAT_00647460 + param_1) == 0) {
                *(char *)(DAT_00647460 + param_1) = 1;
                FUN_00521d40(*(char *)(DAT_00647460 + param_1), strchr((int)_f.local_98, 0));
            }
            else {
                FUN_00521d40(*(char *)(DAT_00647460 + param_1), strchr((int)_f.local_98, 0));
            }
            if (DAT_0066dc37 == 2 && DAT_0066d40a == 0 && *(char *)(DAT_00647460 + param_1) == 2) {
            }
            else {
                LoadStringA(DAT_006f7348, 0x2404, (int)DAT_006dace0, 0xff);
                _f.local_ac = (int)DAT_006dace0;
                FUN_00531b00(DAT_006e932c, (int)_f.local_98, _f.local_ac, 0);
            }
            *(char *)(DAT_00651b50 + param_1) = 1;
        }
    case 0x68:
        break;
    default:
        if (DAT_0066dc37 != 5) {
            return;
        }
    }
    switch (param_3) {
    case 0x77:
        LoadStringA(DAT_006f7348, 0x26ba, (int)DAT_006dace0, 0xff);
        _f.local_b0 = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_b0, _f.local_9c);
        break;
    case 0x76:
        LoadStringA(DAT_006f7348, 0x26bb, (int)DAT_006dace0, 0xff);
        _f.local_b4 = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_b4, _f.local_9c);
        break;
    case 0x65:
        LoadStringA(DAT_006f7348, 0x230b, (int)DAT_006dace0, 0xff);
        _f.local_b8 = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_b8, _f.local_9c);
        break;
    case 0x66:
        LoadStringA(DAT_006f7348, 0x230c, (int)DAT_006dace0, 0xff);
        _f.local_bc = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_bc, _f.local_9c);
        break;
    case 0x73:
        LoadStringA(DAT_006f7348, 0x230d, (int)DAT_006dace0, 0xff);
        _f.local_c0 = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_c0);
        break;
    case 0x67:
        LoadStringA(DAT_006f7348, 0x230e, (int)DAT_006dace0, 0xff);
        _f.local_c4 = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_c4, _f.local_a4);
        break;
    case 0x68:
        LoadStringA(DAT_006f7348, 0x230f, (int)DAT_006dace0, 0xff);
        _f.local_c8 = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_c8, _f.local_a4);
        break;
    case 0x69:
        LoadStringA(DAT_006f7348, 0x2310, (int)DAT_006dace0, 0xff);
        _f.local_cc = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_cc, _f.local_a4);
        break;
    case 0x6a:
        LoadStringA(DAT_006f7348, 0x2311, (int)DAT_006dace0, 0xff);
        _f.local_d0 = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_d0, _f.local_a4);
        break;
    case 0x6b:
        LoadStringA(DAT_006f7348, 0x230f, (int)DAT_006dace0, 0xff);
        _f.local_d4 = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_d4, _f.local_a4);
        break;
    case 0x6c:
        LoadStringA(DAT_006f7348, 0x2313, (int)DAT_006dace0, 0xff);
        _f.local_d8 = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_d8, _f.local_a4);
        break;
    case 0x6f:
        LoadStringA(DAT_006f7348, 0x2314, (int)DAT_006dace0, 0xff);
        _f.local_dc = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_dc, _f.local_a4);
        break;
    case 0x70:
        LoadStringA(DAT_006f7348, 0x2317, (int)DAT_006dace0, 0xff);
        _f.local_e0 = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_e0, _f.local_9c);
        break;
    case 0x71:
        LoadStringA(DAT_006f7348, 0x2318, (int)DAT_006dace0, 0xff);
        _f.local_e4 = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_e4, _f.local_a4);
        break;
    case 0x72:
        LoadStringA(DAT_006f7348, 0x2319, (int)DAT_006dace0, 0xff);
        _f.local_e8 = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_e8, _f.local_9c);
        break;
    case 0x74:
        LoadStringA(DAT_006f7348, 0x231a, (int)DAT_006dace0, 0xff);
        _f.local_ec = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_ec, _f.local_9c, *(int *)(DAT_0071d330 + param_4 * 4));
        break;
    case 0x75:
        LoadStringA(DAT_006f7348, 0x25e8, (int)DAT_006dace0, 0xff);
        _f.local_f0 = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_f0, _f.local_9c);
        break;
    case 0x78:
        LoadStringA(DAT_006f7348, 0x2747, (int)DAT_006dace0, 0xff);
        _f.local_f4 = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_f4, _f.local_9c);
        break;
    case 0x79:
        LoadStringA(DAT_006f7348, 0x2748, (int)DAT_006dace0, 0xff);
        _f.local_f8 = (int)DAT_006dace0;
        sprintf((int)_f.local_98, _f.local_f8, _f.local_9c);
        break;
    default:
        return;
    }
    FUN_00512f50((int)_f.local_98);
}
