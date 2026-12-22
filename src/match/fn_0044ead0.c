// MATCH: exact
// Oracle function at virtual address 0x0044ead0.

int draw_page();

void show_page(int flags)
{
    draw_page(flags);
}
