// MATCH: exact
// Oracle function at virtual address 0x004072a0.

extern int panel_handler;
extern int pressed_key;
extern int panel_control;
int draw_panel_control();

void FUN_004072a0(void)
{
    if (pressed_key != 0) {
        if (panel_control != 0x270f) {
            draw_panel_control(panel_control, 0);
            ((void (*)(void))panel_handler)();
            panel_control = 0x270f;
        }
    }
    pressed_key = 0;
}
