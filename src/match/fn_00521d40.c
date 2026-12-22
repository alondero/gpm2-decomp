// MATCH: exact
// Oracle function at virtual address 0x00521d40.

extern char text_buffer[];
extern int app_instance;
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
        LoadStringA(app_instance, 0x2324, (int)text_buffer, 0xff);
        _f.local_4 = (int)text_buffer;
        strcpy(param_2, _f.local_4);
        return;
    case 2:
        LoadStringA(app_instance, 0x2325, (int)text_buffer, 0xff);
        _f.local_8 = (int)text_buffer;
        strcpy(param_2, _f.local_8);
        return;
    case 0xa:
        LoadStringA(app_instance, 0x2357, (int)text_buffer, 0xff);
        _f.local_c = (int)text_buffer;
        strcpy(param_2, _f.local_c);
        return;
    case 0xb:
        LoadStringA(app_instance, 0x2326, (int)text_buffer, 0xff);
        _f.local_10 = (int)text_buffer;
        strcpy(param_2, _f.local_10);
        return;
    case 0xc:
        LoadStringA(app_instance, 0x2327, (int)text_buffer, 0xff);
        _f.local_14 = (int)text_buffer;
        strcpy(param_2, _f.local_14);
        return;
    case 3:
        LoadStringA(app_instance, 0x2328, (int)text_buffer, 0xff);
        _f.local_18 = (int)text_buffer;
        strcpy(param_2, _f.local_18);
        return;
    case 4:
        LoadStringA(app_instance, 0x2329, (int)text_buffer, 0xff);
        _f.local_1c = (int)text_buffer;
        strcpy(param_2, _f.local_1c);
        return;
    case 5:
        LoadStringA(app_instance, 0x232a, (int)text_buffer, 0xff);
        _f.local_20 = (int)text_buffer;
        strcpy(param_2, _f.local_20);
        return;
    case 6:
        LoadStringA(app_instance, 0x232b, (int)text_buffer, 0xff);
        _f.local_24 = (int)text_buffer;
        strcpy(param_2, _f.local_24);
        return;
    case 7:
        LoadStringA(app_instance, 0x232c, (int)text_buffer, 0xff);
        _f.local_28 = (int)text_buffer;
        strcpy(param_2, _f.local_28);
        return;
    case 8:
        LoadStringA(app_instance, 0x232d, (int)text_buffer, 0xff);
        _f.local_2c = (int)text_buffer;
        strcpy(param_2, _f.local_2c);
        return;
    case 9:
        LoadStringA(app_instance, 0x232e, (int)text_buffer, 0xff);
        _f.local_30 = (int)text_buffer;
        strcpy(param_2, _f.local_30);
        return;
    case 0xd:
        LoadStringA(app_instance, 0x232f, (int)text_buffer, 0xff);
        _f.local_34 = (int)text_buffer;
        strcpy(param_2, _f.local_34);
        return;
    case 0xe:
        LoadStringA(app_instance, 0x2330, (int)text_buffer, 0xff);
        _f.local_38 = (int)text_buffer;
        strcpy(param_2, _f.local_38);
        return;
    case 0xf:
        LoadStringA(app_instance, 0x2331, (int)text_buffer, 0xff);
        _f.local_3c = (int)text_buffer;
        strcpy(param_2, _f.local_3c);
        return;
    case 0x46:
        LoadStringA(app_instance, 0x2408, (int)text_buffer, 0xff);
        _f.local_40 = (int)text_buffer;
        strcpy(param_2, _f.local_40);
        return;
    case 0x11:
        LoadStringA(app_instance, 0x276e, (int)text_buffer, 0xff);
        _f.local_44 = (int)text_buffer;
        strcpy(param_2, _f.local_44);
        return;
    default:
        LoadStringA(app_instance, 0x2332, (int)text_buffer, 0xff);
        _f.local_48 = (int)text_buffer;
        strcpy(param_2, _f.local_48);
        return;
    }
}
