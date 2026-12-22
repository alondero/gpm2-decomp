// MATCH: exact
// Oracle function at virtual address 0x004fa1c0.

extern int pressed_key;
extern int active_control;
extern int DAT_00695f04;
int FUN_00450060();

void FUN_004fa1c0()
{
    if (pressed_key == 0x20) {
        if (FUN_00450060(8) == 0) {
            active_control = 8;
            (*(void (*)())DAT_00695f04)();
            pressed_key = 0;
        }
    }
}
