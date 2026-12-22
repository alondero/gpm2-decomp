// MATCH: exact
// Oracle function at virtual address 0x004e06a0.

extern char DAT_004e0b10[];
extern char DAT_004e0f80[];
extern char DAT_005c80fa;
extern unsigned short DAT_006b4754;
extern int DAT_006be744;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern int DAT_006f7348;
extern char DAT_00716122[];
extern int FUN_00405b30();
extern int FUN_00405c90();
extern int FUN_00406770();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int strcpy();

void FUN_004e06a0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_94;
        int local_90;
        int local_8c;
        int local_88;
        int local_84;
        int local_80;
        int local_7c;
        int local_78;
        int local_74;
        int local_70;
        int local_6c;
        int local_68;
        int local_64;
        char local_60[92];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_6c = 0xe4;
    _f.local_4 = 0x1a0;
    _f.local_64 = 0x32;
    _f.local_68 = 0x32;
    switch (param_1) {
        break;
    default:
        if ((DAT_006b4754 & 8) == 0) {
            return;
        }
        if ((*(int *)(DAT_00716122 + DAT_006dc7e0 * 4) & 1 << param_1 - 0x14) != 0) {
            return;
        }
    case 0x25:
    case 0x26:
    case 0x27:
        ;
    }
    switch (param_1) {
    case 0x24:
        LoadStringA(DAT_006f7348, 0x22b6, (int)DAT_006dace0, 0xff);
        _f.local_70 = (int)DAT_006dace0;
        strcpy((int)_f.local_60, _f.local_70);
        break;
    case 0x1b:
        LoadStringA(DAT_006f7348, 0x2358, (int)DAT_006dace0, 0xff);
        _f.local_74 = (int)DAT_006dace0;
        strcpy((int)_f.local_60, _f.local_74);
        break;
    case 0x1a:
    case 0x23:
    case 0x27:
        LoadStringA(DAT_006f7348, 0x22b7, (int)DAT_006dace0, 0xff);
        _f.local_78 = (int)DAT_006dace0;
        strcpy((int)_f.local_60, _f.local_78);
        break;
    case 0x25:
        _f.local_4 -= 0x40;
        _f.local_6c -= 0x20;
    case 0x15:
    case 0x22:
        LoadStringA(DAT_006f7348, 0x22b8, (int)DAT_006dace0, 0xff);
        _f.local_7c = (int)DAT_006dace0;
        strcpy((int)_f.local_60, _f.local_7c);
        break;
    case 0x1c:
    case 0x20:
        LoadStringA(DAT_006f7348, 0x7d4, (int)DAT_006dace0, 0xff);
        _f.local_80 = (int)DAT_006dace0;
        strcpy((int)_f.local_60, _f.local_80);
        break;
    case 0x1d:
    case 0x28:
    case 0x29:
        LoadStringA(DAT_006f7348, 0x22b9, (int)DAT_006dace0, 0xff);
        _f.local_84 = (int)DAT_006dace0;
        strcpy((int)_f.local_60, _f.local_84);
        break;
    case 0x17:
    case 0x18:
    case 0x21:
        LoadStringA(DAT_006f7348, 0x7d5, (int)DAT_006dace0, 0xff);
        _f.local_88 = (int)DAT_006dace0;
        strcpy((int)_f.local_60, _f.local_88);
        break;
    case 0x14:
        LoadStringA(DAT_006f7348, 0x7d6, (int)DAT_006dace0, 0xff);
        _f.local_8c = (int)DAT_006dace0;
        strcpy((int)_f.local_60, _f.local_8c);
        break;
    default:
        LoadStringA(DAT_006f7348, 0x7d7, (int)DAT_006dace0, 0xff);
        _f.local_90 = (int)DAT_006dace0;
        strcpy((int)_f.local_60, _f.local_90);
        break;
    }
    switch (param_1) {
    case 0x15:
        _f.local_64 = 0x17;
        _f.local_68 = 0x30;
        break;
    case 0x21:
        _f.local_64 = 0x16;
        _f.local_68 = 0x33;
        break;
    case 0x1b:
        _f.local_64 = 0x17;
        _f.local_68 = 0x30;
        break;
    case 0x24:
        _f.local_64 = 0xf;
        _f.local_68 = 0x30;
        break;
    case 0x1d:
        _f.local_64 = 0x16;
        _f.local_68 = 0x2b;
        break;
    }
    LoadStringA(DAT_006f7348, 0x3b01, (int)DAT_006dace0, 0xff);
    _f.local_94 = (int)DAT_006dace0;
    FUN_00405b30(_f.local_94, _f.local_4, _f.local_6c, 0, (int)DAT_004e0b10, (int)DAT_004e0f80);
    DAT_006be744 = 0x3c;
    DAT_005c80fa = (char)param_1;
    FUN_00405c90(1);
    FUN_00406770(0);
}
