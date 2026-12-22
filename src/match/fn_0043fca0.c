// MATCH: exact
// Oracle function at virtual address 0x0043fca0.

#include "driver.h"

extern char draw_driver_nationality_panel[];
extern char driver_nationality_panel_action[];
extern int page_choice_2;
extern int DAT_0069c9a0;
extern int DAT_0069cba8;
extern int panel_y;
extern char text_buffer[];
extern int panel_x;
extern int graphics_buffer;
extern int app_instance;
extern int panel_flags;
extern char DAT_00717130[];
extern int load_file();
extern int open_panel();
extern int add_panel_hotspot();
extern int show_panel();
extern int driver_name();
extern int add_customise_buttons();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void show_driver_nationality_panel(void)
{
#pragma pack(push, 1)
    struct {
        int format;
        int i;
        int local_6c;
        int x;
        char title[100];
    } _f;
#pragma pack(pop)

    _f.i = 0;
    load_file((int)DAT_00717130, graphics_buffer, 0xc000);
    LoadStringA(app_instance, 0x11b2, (int)text_buffer, 0xff);
    _f.format = (int)text_buffer;
    sprintf((int)_f.title, _f.format, driver_name(page_choice_2));
    DAT_0069cba8 = drivers[page_choice_2].country;
    DAT_0069c9a0 = DAT_0069cba8;
    open_panel((int)_f.title, 0x1a8, 0x180, 8, (int)draw_driver_nationality_panel, (int)driver_nationality_panel_action);
    panel_flags |= 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (_f.i = 0; _f.i < 0x18; _f.i++) {
        _f.x = _f.i % 4 * 0x66 + 0xf;
        _f.local_6c = _f.i / 4 * 0x39 + 0x23;
        add_panel_hotspot(0, _f.x, _f.local_6c - 3, 0x41, 0x37);
    }
    show_panel(0);
}
