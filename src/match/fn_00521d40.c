// MATCH: exact
// Oracle function at virtual address 0x00521d40.

extern char DAT_006dace0[];
extern int DAT_006f7348;
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int strcpy();

void FUN_00521d40(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_48;
        int local_44;
        int local_40;
        int local_3c;
        int local_38;
        int local_34;
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (param_1) {
    case 1:
        LoadStringA(DAT_006f7348, 0x2324, (int)DAT_006dace0, 0xff);
        _f.local_4 = (int)DAT_006dace0;
        strcpy(param_2, _f.local_4);
        return;
    case 2:
        LoadStringA(DAT_006f7348, 0x2325, (int)DAT_006dace0, 0xff);
        _f.local_8 = (int)DAT_006dace0;
        strcpy(param_2, _f.local_8);
        return;
    case 0xa:
        LoadStringA(DAT_006f7348, 0x2357, (int)DAT_006dace0, 0xff);
        _f.local_c = (int)DAT_006dace0;
        strcpy(param_2, _f.local_c);
        return;
    case 0xb:
        LoadStringA(DAT_006f7348, 0x2326, (int)DAT_006dace0, 0xff);
        _f.local_10 = (int)DAT_006dace0;
        strcpy(param_2, _f.local_10);
        return;
    case 0xc:
        LoadStringA(DAT_006f7348, 0x2327, (int)DAT_006dace0, 0xff);
        _f.local_14 = (int)DAT_006dace0;
        strcpy(param_2, _f.local_14);
        return;
    case 3:
        LoadStringA(DAT_006f7348, 0x2328, (int)DAT_006dace0, 0xff);
        _f.local_18 = (int)DAT_006dace0;
        strcpy(param_2, _f.local_18);
        return;
    case 4:
        LoadStringA(DAT_006f7348, 0x2329, (int)DAT_006dace0, 0xff);
        _f.local_1c = (int)DAT_006dace0;
        strcpy(param_2, _f.local_1c);
        return;
    case 5:
        LoadStringA(DAT_006f7348, 0x232a, (int)DAT_006dace0, 0xff);
        _f.local_20 = (int)DAT_006dace0;
        strcpy(param_2, _f.local_20);
        return;
    case 6:
        LoadStringA(DAT_006f7348, 0x232b, (int)DAT_006dace0, 0xff);
        _f.local_24 = (int)DAT_006dace0;
        strcpy(param_2, _f.local_24);
        return;
    case 7:
        LoadStringA(DAT_006f7348, 0x232c, (int)DAT_006dace0, 0xff);
        _f.local_28 = (int)DAT_006dace0;
        strcpy(param_2, _f.local_28);
        return;
    case 8:
        LoadStringA(DAT_006f7348, 0x232d, (int)DAT_006dace0, 0xff);
        _f.local_2c = (int)DAT_006dace0;
        strcpy(param_2, _f.local_2c);
        return;
    case 9:
        LoadStringA(DAT_006f7348, 0x232e, (int)DAT_006dace0, 0xff);
        _f.local_30 = (int)DAT_006dace0;
        strcpy(param_2, _f.local_30);
        return;
    case 0xd:
        LoadStringA(DAT_006f7348, 0x232f, (int)DAT_006dace0, 0xff);
        _f.local_34 = (int)DAT_006dace0;
        strcpy(param_2, _f.local_34);
        return;
    case 0xe:
        LoadStringA(DAT_006f7348, 0x2330, (int)DAT_006dace0, 0xff);
        _f.local_38 = (int)DAT_006dace0;
        strcpy(param_2, _f.local_38);
        return;
    case 0xf:
        LoadStringA(DAT_006f7348, 0x2331, (int)DAT_006dace0, 0xff);
        _f.local_3c = (int)DAT_006dace0;
        strcpy(param_2, _f.local_3c);
        return;
    case 0x46:
        LoadStringA(DAT_006f7348, 0x2408, (int)DAT_006dace0, 0xff);
        _f.local_40 = (int)DAT_006dace0;
        strcpy(param_2, _f.local_40);
        return;
    case 0x11:
        LoadStringA(DAT_006f7348, 0x276e, (int)DAT_006dace0, 0xff);
        _f.local_44 = (int)DAT_006dace0;
        strcpy(param_2, _f.local_44);
        return;
    default:
        LoadStringA(DAT_006f7348, 0x2332, (int)DAT_006dace0, 0xff);
        _f.local_48 = (int)DAT_006dace0;
        strcpy(param_2, _f.local_48);
        return;
    }
}
