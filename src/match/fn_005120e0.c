// MATCH: exact
// Oracle function at virtual address 0x005120e0.

int close_panel();
int resume_race_clock();
int FUN_0050abc0();
int enable_race_menus();
int show_race_windows();

void weather_report_panel_action()
{
    close_panel(0);
    show_race_windows();
    resume_race_clock();
    enable_race_menus();
    FUN_0050abc0();
}
