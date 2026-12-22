// MATCH: exact
// Oracle function at virtual address 0x004506e0.

extern int DAT_00695f04;
extern int DAT_006be6f4;
extern char ui_mode;
extern int panel_control;
extern int DAT_0071755c;
extern int active_control;
int FUN_004074b0();
int FUN_0044fce0();
int FUN_00450770();

void FUN_004506e0(void)
{
    if (DAT_0071755c == 1) {
        FUN_00450770();
    }
    else {
        switch ((int)ui_mode) {
        case 11:
            if (FUN_0044fce0() == active_control) {
                ((void (*)(void))DAT_00695f04)();
            }
            break;
        case 10:
            if (FUN_004074b0() == panel_control) {
                ((void (*)(void))DAT_006be6f4)();
            }
            break;
        }
    }
}
