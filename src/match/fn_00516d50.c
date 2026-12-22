// MATCH: exact
// Oracle function at virtual address 0x00516d50.

extern char text_buffer[];
extern int main_window;
extern int app_instance;
int open_panel();
int add_panel_buttons();
int show_panel();
int store_window();
int FUN_00516dd0();
int FUN_00517040();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void FUN_00516d50()
{
    int pp;

    LoadStringA(app_instance, 0x1cb8, text_buffer, 0xff);
    pp = (int)text_buffer;
    open_panel(pp, 0x140, 0xe0, 0, FUN_00516dd0, FUN_00517040);
    add_panel_buttons(2);
    show_panel(0);
    store_window(0, main_window);
}
