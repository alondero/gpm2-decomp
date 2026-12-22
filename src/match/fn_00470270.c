// MATCH: exact
// Oracle function at virtual address 0x00470270.

extern int DAT_006803b8;
extern int DAT_006803c0;
extern int DAT_006803c4;
extern char DAT_006803d0;
extern int (*page_handler)();
extern int (*panel_handler)();
extern char DAT_006e89ef;
extern char ui_mode;
extern int pressed_key;
extern int panel_control;
extern int active_control;
int FUN_00470430(char *param_1, unsigned int param_2);
int memmove();
int strcpy();
int strlen();

void FUN_00470270(int param_1)
{
    int local_8;

    ui_mode = DAT_006e89ef;
    if ((param_1 == 1) && ((&DAT_006803d0)[0] != 0)) {
        if ((DAT_006803c4 & 8) != 0) {
            strcpy(DAT_006803b8, &DAT_006803d0);
        }
        else {
            local_8 = 0;
            while (((int)strlen(&DAT_006803d0) > local_8) && ((&DAT_006803d0)[local_8] != 0)) {
                if ((&DAT_006803d0)[local_8] == ',') {
                    memmove(&DAT_006803d0 + local_8, &(&DAT_006803d0)[local_8 + 1], strlen(&(&DAT_006803d0)[local_8 + 1]) + 1);
                }
                else {
                    local_8 = local_8 + 1;
                }
            }
            strcpy(DAT_006803b8, &DAT_006803d0);
        }
    }
    FUN_00470430(DAT_006803b8, DAT_006803c4 | 2);
    pressed_key = 0;
    if (ui_mode == '\n') {
        if (panel_control == -1) {
            panel_control = DAT_006803c0;
            (*panel_handler)();
            panel_control = 0xffffffff;
            (*panel_handler)();
        }
        else {
            panel_control = DAT_006803c0;
            (*panel_handler)();
        }
    }
    else if (active_control == -1) {
        active_control = DAT_006803c0;
        (*page_handler)();
        active_control = 0xffffffff;
        (*page_handler)();
    }
    else {
        active_control = DAT_006803c0;
        (*page_handler)();
    }
    panel_control = 9999;
    active_control = 9999;
}
