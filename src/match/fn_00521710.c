// MATCH: exact
// Oracle function at virtual address 0x00521710.

extern int active_control;
void show_race_results_page();

void retirements_page_action()
{
    if (active_control != 0) {
        show_race_results_page();
    }
}
