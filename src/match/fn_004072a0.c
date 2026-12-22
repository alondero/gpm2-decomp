// MATCH: exact
// Oracle function at virtual address 0x004072a0.

extern int DAT_006be6f4;
extern int pressed_key;
extern int panel_control;
int FUN_00406830();

void FUN_004072a0(void)
{
    if (pressed_key != 0) {
        if (panel_control != 0x270f) {
            FUN_00406830(panel_control, 0);
            ((void (*)(void))DAT_006be6f4)();
            panel_control = 0x270f;
        }
    }
    pressed_key = 0;
}
