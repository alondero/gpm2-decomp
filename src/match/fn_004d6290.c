// MATCH: exact
// Oracle function at virtual address 0x004d6290.

extern int DAT_005c948c;
extern int DAT_005c94d0;
int clear_screen();
int save_screen();
int open_page();
int show_page();
int draw_tag_page();
int tag_page_action();
int tag_page_key();
int tag_timer();

__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void show_tag_page(void)
{
    clear_screen(0xb);
    save_screen();
    open_page((int)draw_tag_page, (int)tag_page_action, (int)tag_page_key);
    show_page(0);
    DAT_005c948c = (int)tag_timer;
    DAT_005c94d0 = SetTimer(0, 1, 0x1f4, DAT_005c948c);
}
