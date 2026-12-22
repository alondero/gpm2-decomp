// MATCH: exact
// Oracle function at virtual address 0x004eec70.

int no_key_action();
int FUN_00407730();
int stop_page_timer();
int open_page();
int add_hotspot_key();
int show_page();
int draw_title_page();

void show_title_page()
{
    stop_page_timer();
    open_page(draw_title_page, FUN_00407730, no_key_action);
    add_hotspot_key(2, 0, 0, 0x280, 0x1cc, 0x20);
    show_page(0);
}
