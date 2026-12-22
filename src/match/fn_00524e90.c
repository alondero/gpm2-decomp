// MATCH: exact
// Oracle function at virtual address 0x00524e90.

extern int DAT_00690a00;
extern char ui_mode;
extern int panel_flags;
extern int active_control;
void FUN_00524f00();
void FUN_005250c0();

void FUN_00524e90()
{
    int pp;

    if (active_control == 1) {
        if (ui_mode == 0xa) {
            pp = panel_flags & 1;
        } else {
            pp = DAT_00690a00 & 1;
        }
        if (pp != 0) {
            FUN_00524f00(0);
            FUN_005250c0(1);
        }
    }
}
