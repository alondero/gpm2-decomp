// MATCH: exact
// Oracle function at virtual address 0x0046ec20.

extern int page_draw;
int draw_internals_page();
int draw_externals_page();
void FUN_00453b20();
void FUN_00453a20();
void show_page_busy();

void FUN_0046ec20()
{
    if (page_draw == (int)draw_internals_page) {
        FUN_00453b20();
    } else if (page_draw == (int)draw_externals_page) {
        FUN_00453a20();
    }
    show_page_busy(0);
}
