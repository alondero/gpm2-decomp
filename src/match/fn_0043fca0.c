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
    char the_title[100];
    int x;
    int i;
    int local_1;
    int format_2;

    i = 0;
    load_file((int)DAT_00717130, graphics_buffer, 0xc000);
    LoadStringA(app_instance, 0x11b2, (int)text_buffer, 0xff);
    format_2 = (int)text_buffer;
    sprintf((int)the_title, format_2, driver_name(page_choice_2));
    DAT_0069cba8 = drivers[page_choice_2].country;
    DAT_0069c9a0 = DAT_0069cba8;
    open_panel((int)the_title, 0x1a8, 0x180, 8, (int)draw_driver_nationality_panel, (int)driver_nationality_panel_action);
    panel_flags |= 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (i = 0; i < 0x18; i++) {
        x = i % 4 * 0x66 + 0xf;
        local_1 = i / 4 * 0x39 + 0x23;
        add_panel_hotspot(0, x, local_1 - 3, 0x41, 0x37);
    }
    show_panel(0);
}
