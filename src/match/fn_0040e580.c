// MATCH: exact
// Oracle function at virtual address 0x0040e580.

extern char draw_advice_options_panel[];
extern char advice_options_panel_action[];
extern unsigned short game_options;
extern char text_buffer[];
extern int app_instance;
extern int DAT_00716122;
extern int DAT_00716126;
extern int DAT_0071612a;
extern int DAT_0071612e;
extern int open_panel();
extern int add_panel_control();
extern int show_panel();
extern int disable_race_menus();
extern int hide_race_windows();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void show_advice_options_panel(void)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if ((game_options & 8) != 0) {
        game_options = game_options & 0xfff7;
    }
    else {
        game_options = game_options | 8;
        DAT_00716122 = 0;
        DAT_00716126 = 0;
        DAT_0071612a = 0;
        DAT_0071612e = 0;
    }
    return;
    disable_race_menus();
    hide_race_windows();
    LoadStringA(app_instance, 0x12c0, (int)text_buffer, 0xff);
    _f.local_4 = (int)text_buffer;
    open_panel(_f.local_4, 0x184, 0x164, 0, (int)draw_advice_options_panel, (int)advice_options_panel_action);
    LoadStringA(app_instance, 0x12c1, (int)text_buffer, 0xff);
    _f.local_8 = (int)text_buffer;
    add_panel_control(0, _f.local_8, 0xbe, 0x12c, 2, 0x79, 1, 0, 0);
    LoadStringA(app_instance, 0x12c2, (int)text_buffer, 0xff);
    _f.local_c = (int)text_buffer;
    add_panel_control(0, _f.local_c, 0x118, 0x12c, 2, 0x6e, 1, 0, 0);
    show_panel(0);
}
