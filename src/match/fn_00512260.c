// MATCH: exact
// Oracle function at virtual address 0x00512260.

extern char text_buffer[];
extern int main_window;
extern int app_instance;
void stop_race_clock();
void FUN_005232f0();
void FUN_00527040();
int FUN_005122f0();
int FUN_00512500();
void open_panel();
void add_panel_buttons();
void show_panel();
void store_window();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void FUN_00512260()
{
    int pp;

    stop_race_clock();
    FUN_005232f0();
    FUN_00527040();
    LoadStringA(app_instance, 0x2425, text_buffer, 0xff);
    pp = (int)text_buffer;
    open_panel(pp, 0x1e2, 0x170, 0, FUN_005122f0, FUN_00512500);
    add_panel_buttons(1);
    show_panel(0);
    store_window(0, main_window);
}
