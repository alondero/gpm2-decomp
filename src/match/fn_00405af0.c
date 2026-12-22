// MATCH: exact
// Oracle function at virtual address 0x00405af0.

extern char ui_mode;
void show_page();

void FUN_00405af0(int flags)
{
    int aa;

    aa = ui_mode;
    ui_mode = 0xb;
    show_page(flags);
    ui_mode = aa;
}
