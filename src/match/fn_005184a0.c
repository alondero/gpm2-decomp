// MATCH: exact
// Oracle function at virtual address 0x005184a0.

extern int page_choice_1;
extern int main_window;
extern int graphics_buffer;
extern int panel_flags;
extern int DAT_0071c0c4;
void load_file();
void open_panel();
void add_panel_hotspot_key(int, int, int, int, int, int);
void show_panel();
void store_window();
void push_window();
void pop_window();
void close_notice();
int FUN_00518310();
void FUN_00518580();
void draw_pit_board_panel();
void pit_board_panel_action();
void disable_race_menus();
void hide_race_windows();
void FUN_00533c40();

int show_pit_board_panel(int mode)
{
    if (FUN_00518310(mode) == 0) {
        return 0;
    }
    page_choice_1 = mode;
    load_file("pgmfont.edy", graphics_buffer, 0x2e40);
    FUN_00518580();
    close_notice();
    push_window(0);
    disable_race_menus();
    hide_race_windows();
    open_panel((int)&DAT_0071c0c4, 0, 0, 1, draw_pit_board_panel, pit_board_panel_action);
    panel_flags |= 0x20;
    add_panel_hotspot_key(0, 0, 0, 0x280, 0x1cc, 0x400d);
    store_window(0, main_window);
    show_panel(0);
    pop_window();
    FUN_00533c40();
    return 1;
}
