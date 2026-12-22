// MATCH: exact
// Oracle function at virtual address 0x00485690.

extern unsigned int panel_y;
extern unsigned int panel_x;
extern unsigned int main_window;
extern unsigned int panel_flags;
extern unsigned char DAT_0071888c;
extern unsigned int _DAT_00645fcc;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_hotspot_key(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6);
int show_panel(unsigned char param_1);
int draw_car_details_panel(void);
int car_details_panel_action(void);
int redraw_window(int param_1);
int find_window(int param_1);
int store_window(int param_1, unsigned int param_2);

void show_car_details_panel(unsigned int param_1)
{
    _DAT_00645fcc = param_1;
    open_panel(&DAT_0071888c, 100, 0x32, 1, draw_car_details_panel, car_details_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_y = 0;
    panel_x = panel_y;
    add_panel_hotspot_key(0, 0, 0, 0x280, 0x1cc, 0x401b);
    add_panel_hotspot_key(0, 0, 0, 10, 10, 0x4026);
    add_panel_hotspot_key(0, 0, 0, 10, 10, 0x4028);
    add_panel_hotspot_key(0, 0, 0, 10, 10, 0x4027);
    add_panel_hotspot_key(0, 0, 0, 10, 10, 0x4025);
    show_panel(0);
    store_window(0, main_window);
    redraw_window(find_window(1));
}
