// MATCH: exact
// Oracle function at virtual address 0x0040e580.

extern char draw_advice_options_panel[];
extern char advice_options_panel_action[];
extern unsigned short game_options;
extern char text_buffer[];
extern int app_instance;
extern int advice_seen;
extern int advice_seen_2;
extern int advice_seen_3;
extern int advice_seen_4;
extern int open_panel();
extern int add_panel_control();
extern int show_panel();
extern int disable_race_menus();
extern int hide_race_windows();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void show_advice_options_panel(void)
{
    int the_title;
    int this_label;
    int label;

    if ((game_options & 8) != 0) {
        game_options = game_options & 0xfff7;
    }
    else {
        game_options = game_options | 8;
        advice_seen = 0;
        advice_seen_2 = 0;
        advice_seen_3 = 0;
        advice_seen_4 = 0;
    }
    return;
    disable_race_menus();
    hide_race_windows();
    LoadStringA(app_instance, 0x12c0, (int)text_buffer, 0xff);
    the_title = (int)text_buffer;
    open_panel(the_title, 0x184, 0x164, 0, (int)draw_advice_options_panel, (int)advice_options_panel_action);
    LoadStringA(app_instance, 0x12c1, (int)text_buffer, 0xff);
    label = (int)text_buffer;
    add_panel_control(0, label, 0xbe, 0x12c, 2, 0x79, 1, 0, 0);
    LoadStringA(app_instance, 0x12c2, (int)text_buffer, 0xff);
    this_label = (int)text_buffer;
    add_panel_control(0, this_label, 0x118, 0x12c, 2, 0x6e, 1, 0, 0);
    show_panel(0);
}
