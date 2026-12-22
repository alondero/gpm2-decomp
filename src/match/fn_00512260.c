// MATCH: exact
// Oracle function at virtual address 0x00512260.

extern char text_buffer[];
extern int main_window;
extern int app_instance;
void stop_race_clock();
void disable_race_menus();
void hide_race_windows();
int draw_car_numbers_panel();
int car_numbers_panel_action();
void open_panel();
void add_panel_buttons();
void show_panel();
void store_window();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void show_car_numbers_panel()
{
    int title;

    stop_race_clock();
    disable_race_menus();
    hide_race_windows();
    LoadStringA(app_instance, 0x2425, text_buffer, 0xff);
    title = (int)text_buffer;
    open_panel(title, 0x1e2, 0x170, 0, draw_car_numbers_panel, car_numbers_panel_action);
    add_panel_buttons(1);
    show_panel(0);
    store_window(0, main_window);
}
