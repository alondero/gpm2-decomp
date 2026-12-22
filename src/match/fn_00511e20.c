// MATCH: exact
// Oracle function at virtual address 0x00511e20.

extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_flags;
void FUN_0050ac70();
void stop_race_clock();
void FUN_005232f0();
void FUN_00527040();
int FUN_00511ec0();
int FUN_005120e0();
void open_panel();
void add_panel_area();
void show_panel();
void store_window();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void FUN_00511e20()
{
    int pp;

    FUN_0050ac70();
    stop_race_clock();
    FUN_005232f0();
    FUN_00527040();
    LoadStringA(app_instance, 0x23a7, text_buffer, 0xff);
    pp = (int)text_buffer;
    open_panel(pp, 0x140, 0x100, 0, FUN_00511ec0, FUN_005120e0);
    panel_flags |= 0x20;
    add_panel_area(0, 0, 0, 0x280, 0x1cc);
    show_panel(0);
    store_window(0, main_window);
}
