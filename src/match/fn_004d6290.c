// MATCH: exact
// Oracle function at virtual address 0x004d6290.

extern int DAT_005c948c;
extern int DAT_005c94d0;
int clear_screen();
int save_screen();
int open_page();
int show_page();
int FUN_004d62f0();
int FUN_004d65c0();
int FUN_004d6660();
int FUN_004d6e60();

__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void FUN_004d6290(void)
{
    clear_screen(0xb);
    save_screen();
    open_page((int)FUN_004d62f0, (int)FUN_004d65c0, (int)FUN_004d6660);
    show_page(0);
    DAT_005c948c = (int)FUN_004d6e60;
    DAT_005c94d0 = SetTimer(0, 1, 0x1f4, DAT_005c948c);
}
