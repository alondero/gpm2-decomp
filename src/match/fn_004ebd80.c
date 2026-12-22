// MATCH: exact
// Oracle function at virtual address 0x004ebd80.

extern int graphics_buffer;
extern int DAT_0071b164;
int load_file();
int no_key_action();
int open_page();
int add_control();
int show_page();
int FUN_004ebdf0();
int FUN_004ec130();

void FUN_004ebd80()
{
    load_file("resulcar.edy", graphics_buffer, 0xf230);
    open_page(FUN_004ebdf0, FUN_004ec130, no_key_action);
    add_control(2, &DAT_0071b164, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    show_page(0);
}
