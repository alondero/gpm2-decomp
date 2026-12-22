// MATCH: exact
extern int active_control;
void FUN_004a3cf0();
void free_race_cars();
void show_main_page();

void post_test_report_page_action()
{
    if (active_control != 0) {
        FUN_004a3cf0();
        free_race_cars();
        show_main_page();
    }
}
