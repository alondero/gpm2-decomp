// MATCH: exact
// Oracle function at virtual address 0x004506e0.

extern int page_handler;
extern int panel_handler;
extern char ui_mode;
extern int panel_control;
extern int DAT_0071755c;
extern int active_control;
int panel_control_under_mouse();
int control_under_mouse();
int FUN_00450770();

void FUN_004506e0(void)
{
    if (DAT_0071755c == 1) {
        FUN_00450770();
    }
    else {
        switch ((int)ui_mode) {
        case 11:
            if (control_under_mouse() == active_control) {
                ((void (*)(void))page_handler)();
            }
            break;
        case 10:
            if (panel_control_under_mouse() == panel_control) {
                ((void (*)(void))panel_handler)();
            }
            break;
        }
    }
}
