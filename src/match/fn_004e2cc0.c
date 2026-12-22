// MATCH: exact
// Oracle function at virtual address 0x004e2cc0.

extern int page_choice_2;
extern int DAT_0071aa8c;
extern int DAT_0071aa90;
int ignore_key();
int open_page();
int add_control();
int show_page();
int FUN_004e2d40();
int FUN_004e33a0();

void FUN_004e2cc0()
{
    page_choice_2 = 0;
    open_page(FUN_004e2d40, FUN_004e33a0, ignore_key);
    add_control(0, &DAT_0071aa8c, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, &DAT_0071aa90, 0x23a, 0x167, 0, 0x67, 0, 9, 0);
    show_page(0);
}
