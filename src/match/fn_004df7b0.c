// MATCH: exact
// Oracle function at virtual address 0x004df7b0.

extern int page_choice_1;
extern int DAT_0071a8fc;
extern int DAT_0071a900;
extern int DAT_0071a904;
int ignore_key();
int open_page();
int add_control();
int show_page();
int FUN_0044fe20();
int add_icon_bar();
int FUN_004df870();
int FUN_004e0580();

void FUN_004df7b0()
{
    page_choice_1 = 0;
    open_page(FUN_004df870, FUN_004e0580, ignore_key);
    add_control(0, &DAT_0071a8fc, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, &DAT_0071a900, 0x1f4, 0x199, 0, 0x4027, 0, 5, 0);
    add_control(0, &DAT_0071a904, 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
    FUN_0044fe20(3, 0);
    add_icon_bar();
    show_page(0);
}
