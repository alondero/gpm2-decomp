// MATCH: exact
// Oracle function at virtual address 0x004fb610.

extern int main_window;
extern int DAT_0071b614;
int no_key_action();
int open_page();
int add_control();
int show_page();
int store_window();
int FUN_004fb680();
int FUN_004fbbf0();

void FUN_004fb610()
{
    open_page(FUN_004fb680, FUN_004fbbf0, no_key_action);
    add_control(0, &DAT_0071b614, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    show_page(0);
    store_window(0, main_window);
}
