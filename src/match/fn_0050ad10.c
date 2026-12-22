// MATCH: exact
// Oracle function at virtual address 0x0050ad10.

extern int panel_draw;
extern char ui_mode;
extern int DAT_0071b9f8;
int set_cursor();
int FUN_0050ab10();
int FUN_0050ac70();
int draw_driver_orders_panel();
int set_window_title();

void __stdcall FUN_0050ad10(int param_1, int param_2, int param_3, int param_4)
{
    FUN_0050ac70();
    DAT_0071b9f8 = 1;
    if (ui_mode == 10 && panel_draw == (int)draw_driver_orders_panel) {
    } else {
        set_window_title(1);
        set_cursor(0x7f02);
        FUN_0050ab10();
    }
}
