// MATCH: exact
// Oracle function at virtual address 0x004eea70.

int no_key_action();
int FUN_00407730();
int open_page();
int FUN_0044e7c0();
int show_page();
int fade_to_black();
int FUN_004eead0();

void FUN_004eea70()
{
    fade_to_black(no_key_action);
    open_page(FUN_004eead0, FUN_00407730, no_key_action);
    FUN_0044e7c0(2, 0, 0, 0x280, 0x1cc, 0x20);
    show_page(0);
    FUN_004eead0();
}
