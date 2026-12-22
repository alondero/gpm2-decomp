// MATCH: exact
// Oracle function at virtual address 0x00453950.

extern short page_context;
int show_main_page();

void FUN_00453950()
{
    page_context = 0;
    show_main_page();
}
