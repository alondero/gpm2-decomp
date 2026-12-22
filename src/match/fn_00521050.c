// MATCH: exact
// Oracle function at virtual address 0x00521050.

extern int DAT_0071c308;
int no_key_action();
int open_page();
int add_control();
int show_page();
int draw_retirements_page();
int retirements_page_action();

void show_retirements_page()
{
    open_page(draw_retirements_page, retirements_page_action, no_key_action);
    add_control(0, &DAT_0071c308, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    show_page(0);
}
