// MATCH: exact
// Oracle function at virtual address 0x005168e0.

extern int DAT_0054e138;
extern int panel_y;
extern char text_buffer[];
extern int panel_x;
extern int main_window;
extern int app_instance;
extern int panel_flags;
extern int DAT_0071bfc0;
void open_panel();
void add_panel_control();
void add_panel_hotspot();
void show_panel();
void store_window();
int draw_pit_job_menu_panel();
int pit_job_menu_panel_action();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void show_pit_job_menu_panel(int mode)
{
    struct frame {
        int text;
        int value;
    } f;

    f.value = 0;
    DAT_0054e138 = mode;
    open_panel((int)&DAT_0071bfc0, 0xa0, 0x70, 0, (int)draw_pit_job_menu_panel, (int)pit_job_menu_panel_action);
    panel_flags |= 0x20;
    panel_y = mode * 0x16 + 0xca;
    panel_x = 0x9c;
    LoadStringA(app_instance, 0x11de, (int)text_buffer, 0xff);
    f.text = (int)text_buffer;
    add_panel_control(0, f.text, 0x57, 0x3d, 2, 0x63, 1, 0, 0);
    for (; f.value < 4; f.value++) {
        add_panel_hotspot(f.value, 8, f.value * 0x10 + 5, 0x8c, 0x10);
    }
    show_panel(0);
    store_window(0, main_window);
}
