// MATCH: exact
// Oracle function at virtual address 0x00450770.

extern char ui_mode;
extern int panel_control;
extern int active_control;
int FUN_00406830(int param_1, unsigned char param_2);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_00450620(void);

void FUN_00450770(void)
{
    switch ((int)ui_mode) {
    case 11:
        if (active_control != 9999) {
            FUN_0044eb90(active_control, 0);
        }
        active_control = 9999;
        FUN_00450620();
        break;
    case 10:
        if (panel_control != 9999) {
            FUN_00406830(panel_control, 0);
        }
        panel_control = 9999;
        FUN_00450620();
        break;
    }
}
