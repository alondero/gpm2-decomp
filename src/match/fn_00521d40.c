// MATCH: exact
// Oracle function at virtual address 0x00521d40.

extern char text_buffer[];
extern int app_instance;
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int strcpy();

void FUN_00521d40(int param_1, int text)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int text_8;
        int text_9;
        int text_10;
        int text_11;
        int text_12;
        int text_13;
        int text_14;
        int text_15;
        int text_16;
        int text_17;
        int text_18;
    } _f;
#pragma pack(pop)

    switch (param_1) {
    case 1:
        LoadStringA(app_instance, 0x2324, (int)text_buffer, 0xff);
        _f.text_18 = (int)text_buffer;
        strcpy(text, _f.text_18);
        return;
    case 2:
        LoadStringA(app_instance, 0x2325, (int)text_buffer, 0xff);
        _f.text_17 = (int)text_buffer;
        strcpy(text, _f.text_17);
        return;
    case 0xa:
        LoadStringA(app_instance, 0x2357, (int)text_buffer, 0xff);
        _f.text_16 = (int)text_buffer;
        strcpy(text, _f.text_16);
        return;
    case 0xb:
        LoadStringA(app_instance, 0x2326, (int)text_buffer, 0xff);
        _f.text_15 = (int)text_buffer;
        strcpy(text, _f.text_15);
        return;
    case 0xc:
        LoadStringA(app_instance, 0x2327, (int)text_buffer, 0xff);
        _f.text_14 = (int)text_buffer;
        strcpy(text, _f.text_14);
        return;
    case 3:
        LoadStringA(app_instance, 0x2328, (int)text_buffer, 0xff);
        _f.text_13 = (int)text_buffer;
        strcpy(text, _f.text_13);
        return;
    case 4:
        LoadStringA(app_instance, 0x2329, (int)text_buffer, 0xff);
        _f.text_12 = (int)text_buffer;
        strcpy(text, _f.text_12);
        return;
    case 5:
        LoadStringA(app_instance, 0x232a, (int)text_buffer, 0xff);
        _f.text_11 = (int)text_buffer;
        strcpy(text, _f.text_11);
        return;
    case 6:
        LoadStringA(app_instance, 0x232b, (int)text_buffer, 0xff);
        _f.text_10 = (int)text_buffer;
        strcpy(text, _f.text_10);
        return;
    case 7:
        LoadStringA(app_instance, 0x232c, (int)text_buffer, 0xff);
        _f.text_9 = (int)text_buffer;
        strcpy(text, _f.text_9);
        return;
    case 8:
        LoadStringA(app_instance, 0x232d, (int)text_buffer, 0xff);
        _f.text_8 = (int)text_buffer;
        strcpy(text, _f.text_8);
        return;
    case 9:
        LoadStringA(app_instance, 0x232e, (int)text_buffer, 0xff);
        _f.text_7 = (int)text_buffer;
        strcpy(text, _f.text_7);
        return;
    case 0xd:
        LoadStringA(app_instance, 0x232f, (int)text_buffer, 0xff);
        _f.text_6 = (int)text_buffer;
        strcpy(text, _f.text_6);
        return;
    case 0xe:
        LoadStringA(app_instance, 0x2330, (int)text_buffer, 0xff);
        _f.text_5 = (int)text_buffer;
        strcpy(text, _f.text_5);
        return;
    case 0xf:
        LoadStringA(app_instance, 0x2331, (int)text_buffer, 0xff);
        _f.text_4 = (int)text_buffer;
        strcpy(text, _f.text_4);
        return;
    case 0x46:
        LoadStringA(app_instance, 0x2408, (int)text_buffer, 0xff);
        _f.text_3 = (int)text_buffer;
        strcpy(text, _f.text_3);
        return;
    case 0x11:
        LoadStringA(app_instance, 0x276e, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        strcpy(text, _f.text_2);
        return;
    default:
        LoadStringA(app_instance, 0x2332, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        strcpy(text, _f.text);
        return;
    }
}
