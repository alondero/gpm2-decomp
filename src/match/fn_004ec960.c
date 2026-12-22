// MATCH: exact
// Oracle function at virtual address 0x004ec960.

extern char DAT_005b0ae0;
extern int DAT_005b0b04;
extern int graphics_buffer;
extern int DAT_0071b18c;
int load_file();
int no_key_action();
int start_page_timer();
int open_page();
int add_control();
int show_page();
int FUN_004ec9f0();
int FUN_004eca10();
int FUN_004eca40();
int FUN_004ecb70();

void FUN_004ec960()
{
    FUN_004eca40();
    DAT_005b0ae0 = 0;
    DAT_005b0b04 = 350;
    open_page(FUN_004ec9f0, FUN_004eca10, no_key_action);
    add_control(2, &DAT_0071b18c, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    show_page(0);
    load_file("resulcar.edy", graphics_buffer, 0xf230);
    start_page_timer(FUN_004ecb70, 0xf);
}
