// MATCH: exact
// Oracle function at virtual address 0x004e06a0.

extern char draw_advice_panel[];
extern char advice_panel_action[];
extern char DAT_005c80fa;
extern unsigned short game_options;
extern int panel_y;
extern char text_buffer[];
extern short player_team;
extern int app_instance;
extern char DAT_00716122[];
extern int open_panel();
extern int add_panel_buttons();
extern int show_panel();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int strcpy();

void show_advice_panel(int advice)
{
#pragma pack(push, 1)
    struct {
        int title;
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int text_8;
        int text_9;
        int height;
        int local_68;
        int local_64;
        char text_10[92];
        int width;
    } _f;
#pragma pack(pop)

    _f.height = 0xe4;
    _f.width = 0x1a0;
    _f.local_64 = 0x32;
    _f.local_68 = 0x32;
    switch (advice) {
        break;
    default:
        if ((game_options & 8) == 0) {
            return;
        }
        if ((*(int *)(DAT_00716122 + player_team * 4) & 1 << advice - 0x14) != 0) {
            return;
        }
    case 0x25:
    case 0x26:
    case 0x27:
        ;
    }
    switch (advice) {
    case 0x24:
        LoadStringA(app_instance, 0x22b6, (int)text_buffer, 0xff);
        _f.text_9 = (int)text_buffer;
        strcpy((int)_f.text_10, _f.text_9);
        break;
    case 0x1b:
        LoadStringA(app_instance, 0x2358, (int)text_buffer, 0xff);
        _f.text_8 = (int)text_buffer;
        strcpy((int)_f.text_10, _f.text_8);
        break;
    case 0x1a:
    case 0x23:
    case 0x27:
        LoadStringA(app_instance, 0x22b7, (int)text_buffer, 0xff);
        _f.text_7 = (int)text_buffer;
        strcpy((int)_f.text_10, _f.text_7);
        break;
    case 0x25:
        _f.width -= 0x40;
        _f.height -= 0x20;
    case 0x15:
    case 0x22:
        LoadStringA(app_instance, 0x22b8, (int)text_buffer, 0xff);
        _f.text_6 = (int)text_buffer;
        strcpy((int)_f.text_10, _f.text_6);
        break;
    case 0x1c:
    case 0x20:
        LoadStringA(app_instance, 0x7d4, (int)text_buffer, 0xff);
        _f.text_5 = (int)text_buffer;
        strcpy((int)_f.text_10, _f.text_5);
        break;
    case 0x1d:
    case 0x28:
    case 0x29:
        LoadStringA(app_instance, 0x22b9, (int)text_buffer, 0xff);
        _f.text_4 = (int)text_buffer;
        strcpy((int)_f.text_10, _f.text_4);
        break;
    case 0x17:
    case 0x18:
    case 0x21:
        LoadStringA(app_instance, 0x7d5, (int)text_buffer, 0xff);
        _f.text_3 = (int)text_buffer;
        strcpy((int)_f.text_10, _f.text_3);
        break;
    case 0x14:
        LoadStringA(app_instance, 0x7d6, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        strcpy((int)_f.text_10, _f.text_2);
        break;
    default:
        LoadStringA(app_instance, 0x7d7, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        strcpy((int)_f.text_10, _f.text);
        break;
    }
    switch (advice) {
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
    LoadStringA(app_instance, 0x3b01, (int)text_buffer, 0xff);
    _f.title = (int)text_buffer;
    open_panel(_f.title, _f.width, _f.height, 0, (int)draw_advice_panel, (int)advice_panel_action);
    panel_y = 0x3c;
    DAT_005c80fa = (char)advice;
    add_panel_buttons(1);
    show_panel(0);
}
