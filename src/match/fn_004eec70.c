// MATCH: exact
// Oracle function at virtual address 0x004eec70.

int no_key_action();
int FUN_00407730();
int stop_page_timer();
int open_page();
int FUN_0044e7c0();
int show_page();
int FUN_004ef0e0();

void FUN_004eec70()
{
    stop_page_timer();
    open_page(FUN_004ef0e0, FUN_00407730, no_key_action);
    FUN_0044e7c0(2, 0, 0, 0x280, 0x1cc, 0x20);
    show_page(0);
}
