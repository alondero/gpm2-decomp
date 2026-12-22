// MATCH: exact
// Oracle function at virtual address 0x00527fb0.

extern int DAT_0066d3ac;
extern char ui_mode;
void close_panel();
void resume_race_clock();
void show_tv_report_panel();
int FUN_00520e50();
void enable_race_menus();
void show_race_windows();
void show_car_out_panel();
void FUN_00528030();
int FUN_00528050();

void car_out_panel_action()
{
    DAT_0066d3ac++;
    if (FUN_00528050() <= DAT_0066d3ac) {
        if (ui_mode == 0xa) {
            close_panel(0);
        }
        FUN_00528030();
        if (FUN_00520e50() != 0) {
            show_tv_report_panel();
        } else {
            show_race_windows();
            enable_race_menus();
            resume_race_clock();
        }
    } else {
        close_panel(4);
        show_car_out_panel();
    }
}
