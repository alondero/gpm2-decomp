// MATCH: exact
// Oracle function at virtual address 0x0044ea90.

int show_page();
int set_cursor();

void show_page_busy(int flags)
{
    set_cursor(0x7f02);
    show_page(flags);
    set_cursor(0x7f00);
}
