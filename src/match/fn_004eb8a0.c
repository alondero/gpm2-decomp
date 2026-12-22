// MATCH: exact
// Oracle function at virtual address 0x004eb8a0.

extern int DAT_0071b150;
int no_key_action();
int open_page();
int add_control();
int show_page();
int draw_drivers_podium_page();
int drivers_podium_page_action();
int sort_drivers_by_points();

void show_drivers_podium_page()
{
    sort_drivers_by_points();
    open_page(draw_drivers_podium_page, drivers_podium_page_action, no_key_action);
    add_control(2, &DAT_0071b150, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    show_page(0);
}
