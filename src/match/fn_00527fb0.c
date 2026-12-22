// MATCH: exact
// Oracle function at virtual address 0x00527fb0.

extern int DAT_0066d3ac;
extern char ui_mode;
void close_panel();
void resume_race_clock();
void FUN_00517190();
int FUN_00520e50();
void FUN_00523390();
void FUN_005270a0();
void FUN_005274b0();
void FUN_00528030();
int FUN_00528050();

void FUN_00527fb0()
{
    DAT_0066d3ac++;
    if (FUN_00528050() <= DAT_0066d3ac) {
        if (ui_mode == 0xa) {
            close_panel(0);
        }
        FUN_00528030();
        if (FUN_00520e50() != 0) {
            FUN_00517190();
        } else {
            FUN_005270a0();
            FUN_00523390();
            resume_race_clock();
        }
    } else {
        close_panel(4);
        FUN_005274b0();
    }
}
