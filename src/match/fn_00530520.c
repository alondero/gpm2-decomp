// MATCH: exact
extern int active_control;
extern short two_cars_view_on;
void FUN_00533b50();
void open_two_cars_page();
void FUN_00519760();

void fastest_pit_times_page_action()
{
    if (active_control == 1) {
        FUN_00533b50();
        if (two_cars_view_on != 0) {
            open_two_cars_page();
        } else {
            FUN_00519760();
        }
    }
}
