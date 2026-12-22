// MATCH: exact
// Oracle function at virtual address 0x00521050.

extern int DAT_0071c308;
int no_key_action();
int open_page();
int add_control();
int show_page();
int FUN_005210b0();
int FUN_00521710();

void FUN_00521050()
{
    open_page(FUN_005210b0, FUN_00521710, no_key_action);
    add_control(0, &DAT_0071c308, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    show_page(0);
}
