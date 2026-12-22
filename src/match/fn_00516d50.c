// MATCH: exact
// Oracle function at virtual address 0x00516d50.

extern char text_buffer[];
extern int main_window;
extern int app_instance;
int open_panel();
int add_panel_buttons();
int show_panel();
int store_window();
int draw_pit_repair_panel();
int pit_repair_panel_action();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void show_pit_repair_panel()
{
    int title;

    LoadStringA(app_instance, 0x1cb8, text_buffer, 0xff);
    title = (int)text_buffer;
    open_panel(title, 0x140, 0xe0, 0, draw_pit_repair_panel, pit_repair_panel_action);
    add_panel_buttons(2);
    show_panel(0);
    store_window(0, main_window);
}
