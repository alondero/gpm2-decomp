// MATCH: exact
// Oracle function at virtual address 0x0044ac00.

extern int DAT_00697444;
extern int panel_draw;
extern char ui_mode;
int close_panel(unsigned char param_1);
int draw_toolbar_menu_panel(void);
int FUN_0044ac50(int param_1, unsigned char param_2);

void FUN_0044ac00(void)
{
    if ((ui_mode == '\n') && (panel_draw == draw_toolbar_menu_panel)) {
        close_panel(0);
        FUN_0044ac50(DAT_00697444, 2);
    }
}
