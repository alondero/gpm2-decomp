// MATCH: exact
// Oracle function at virtual address 0x00512110.

extern char text_buffer[];
extern int main_window;
extern int app_instance;
void stop_race_clock();
void FUN_005232f0();
void FUN_00527040();
int open_panel();
int add_panel_buttons();
int show_panel();
int store_window();
int FUN_005121a0();
int FUN_00512230();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void FUN_00512110()
{
    int pp;

    stop_race_clock();
    FUN_005232f0();
    FUN_00527040();
    LoadStringA(app_instance, 0x23a7, text_buffer, 0xff);
    pp = (int)text_buffer;
    open_panel(pp, 0x140, 0x100, 0, FUN_005121a0, FUN_00512230);
    add_panel_buttons(1);
    show_panel(0);
    store_window(0, main_window);
}
