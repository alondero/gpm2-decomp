// MATCH: exact
// Oracle function at virtual address 0x00450770.

extern char ui_mode;
extern int panel_control;
extern int active_control;
int draw_panel_control(int param_1, unsigned char param_2);
int draw_control(int param_1, unsigned int param_2);
int FUN_00450620(void);

void FUN_00450770(void)
{
    switch ((int)ui_mode) {
    case 11:
        if (active_control != 9999) {
            draw_control(active_control, 0);
        }
        active_control = 9999;
        FUN_00450620();
        break;
    case 10:
        if (panel_control != 9999) {
            draw_panel_control(panel_control, 0);
        }
        panel_control = 9999;
        FUN_00450620();
        break;
    }
}
