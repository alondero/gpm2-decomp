// MATCH: exact
// Oracle function at virtual address 0x004ecf90.

extern char DAT_005b0ae0;
extern int DAT_005b0b04;
extern int graphics_buffer;
extern int DAT_0071b1ac;
int load_file();
int no_key_action();
int start_page_timer();
int open_page();
int add_control();
int show_page();
int play_music();
int FUN_004ed030();
int FUN_004ed050();
int FUN_004ed080();

void FUN_004ecf90()
{
    play_music(0x22, 0);
    DAT_005b0ae0 = 0;
    DAT_005b0b04 = 350;
    open_page(FUN_004ed030, FUN_004ed050, no_key_action);
    add_control(2, &DAT_0071b1ac, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    show_page(0);
    load_file("resulcar.edy", graphics_buffer, 0xf230);
    start_page_timer(FUN_004ed080, 0xf);
}
