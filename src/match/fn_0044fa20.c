// MATCH: exact
// Oracle function at virtual address 0x0044fa20.

extern int DAT_00695f04;
extern int pressed_key;
extern int active_control;
int FUN_0044eb90();

void FUN_0044fa20(void)
{
    if (pressed_key != 0) {
        if (active_control != 0x270f) {
            FUN_0044eb90(active_control, 0);
            ((void (*)(void))DAT_00695f04)();
            active_control = 0x270f;
        }
    }
    pressed_key = 0;
}
