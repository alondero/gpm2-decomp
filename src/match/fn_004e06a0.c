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

void show_advice_panel(int param_1)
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
        if ((game_options & 8) == 0) {
            return;
        }
        if ((*(int *)(DAT_00716122 + player_team * 4) & 1 << param_1 - 0x14) != 0) {
            return;
        }
    case 0x25:
    case 0x26:
    case 0x27:
        ;
    }
    switch (param_1) {
    case 0x24:
        LoadStringA(app_instance, 0x22b6, (int)text_buffer, 0xff);
        _f.local_70 = (int)text_buffer;
        strcpy((int)_f.local_60, _f.local_70);
        break;
    case 0x1b:
        LoadStringA(app_instance, 0x2358, (int)text_buffer, 0xff);
        _f.local_74 = (int)text_buffer;
        strcpy((int)_f.local_60, _f.local_74);
        break;
    case 0x1a:
    case 0x23:
    case 0x27:
        LoadStringA(app_instance, 0x22b7, (int)text_buffer, 0xff);
        _f.local_78 = (int)text_buffer;
        strcpy((int)_f.local_60, _f.local_78);
        break;
    case 0x25:
        _f.local_4 -= 0x40;
        _f.local_6c -= 0x20;
    case 0x15:
    case 0x22:
        LoadStringA(app_instance, 0x22b8, (int)text_buffer, 0xff);
        _f.local_7c = (int)text_buffer;
        strcpy((int)_f.local_60, _f.local_7c);
        break;
    case 0x1c:
    case 0x20:
        LoadStringA(app_instance, 0x7d4, (int)text_buffer, 0xff);
        _f.local_80 = (int)text_buffer;
        strcpy((int)_f.local_60, _f.local_80);
        break;
    case 0x1d:
    case 0x28:
    case 0x29:
        LoadStringA(app_instance, 0x22b9, (int)text_buffer, 0xff);
        _f.local_84 = (int)text_buffer;
        strcpy((int)_f.local_60, _f.local_84);
        break;
    case 0x17:
    case 0x18:
    case 0x21:
        LoadStringA(app_instance, 0x7d5, (int)text_buffer, 0xff);
        _f.local_88 = (int)text_buffer;
        strcpy((int)_f.local_60, _f.local_88);
        break;
    case 0x14:
        LoadStringA(app_instance, 0x7d6, (int)text_buffer, 0xff);
        _f.local_8c = (int)text_buffer;
        strcpy((int)_f.local_60, _f.local_8c);
        break;
    default:
        LoadStringA(app_instance, 0x7d7, (int)text_buffer, 0xff);
        _f.local_90 = (int)text_buffer;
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
    LoadStringA(app_instance, 0x3b01, (int)text_buffer, 0xff);
    _f.local_94 = (int)text_buffer;
    open_panel(_f.local_94, _f.local_4, _f.local_6c, 0, (int)draw_advice_panel, (int)advice_panel_action);
    panel_y = 0x3c;
    DAT_005c80fa = (char)param_1;
    add_panel_buttons(1);
    show_panel(0);
}
