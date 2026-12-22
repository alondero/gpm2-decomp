// MATCH: exact
// Oracle function at virtual address 0x004ef2b0.

int no_key_action();
int call_after();
int open_page();
int add_hotspot_key();
int show_page();
int FUN_004ef310();
int FUN_004ef330();

void FUN_004ef2b0()
{
    open_page(FUN_004ef310, FUN_004ef330, no_key_action);
    add_hotspot_key(2, 0, 0, 0x280, 0x1cc, 0x20);
    show_page(0);
    call_after(FUN_004ef330, 0xbb8);
}
