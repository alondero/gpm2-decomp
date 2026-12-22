// MATCH: exact
// Oracle function at virtual address 0x00525030.

extern int DAT_0054dfac;
extern int DAT_0054dfc8;
extern short DAT_006811aa[];
extern char page_text[];
extern int window_handle;
void push_window();
int sprintf();
void show_page();
void store_window();
void pop_window();

void FUN_00525030()
{
    push_window(1);
    sprintf((char *)((int)&page_text[0] + 0x32), "%d", DAT_006811aa[DAT_0054dfac * 7]);
    sprintf((char *)((int)&page_text[0] + 0x64), "%d", DAT_006811aa[DAT_0054dfc8 * 7]);
    show_page(0);
    store_window(1, window_handle);
    pop_window();
}
