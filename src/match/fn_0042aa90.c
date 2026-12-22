// MATCH: exact
// Oracle function at virtual address 0x0042aa90.

#include "driver.h"

extern char DAT_0042a450[];
extern char DAT_0042a9b0[];
extern int DAT_006b7580;
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int open_panel();
extern int add_panel_control();
extern int add_panel_area();
extern int show_panel();
extern int close_panel();
extern int show_pick_driver_to_hire_panel();
extern int driver_is_known();
extern int show_message();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_0042aa90(void)
{
#pragma pack(push, 1)
    struct {
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    LoadStringA(app_instance, 0x1914, (int)text_buffer, 0xff);
    _f.local_10 = (int)text_buffer;
    open_panel(_f.local_10, 0, 0, 1, (int)DAT_0042a450, (int)DAT_0042a9b0);
    LoadStringA(app_instance, 0x12f0, (int)text_buffer, 0xff);
    _f.local_14 = (int)text_buffer;
    add_panel_control(0, _f.local_14, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    LoadStringA(app_instance, 0x1ef1, (int)text_buffer, 0xff);
    _f.local_18 = (int)text_buffer;
    add_panel_control(0, _f.local_18, 0, 0, 2, 0x66, 2, 0, 0x5000);
    _f.local_c = 0;
    DAT_006b7580 = 2;
    for (_f.local_8 = 0; _f.local_8 < 0x4e; _f.local_8++) {
        _f.local_4 = (int)(&drivers[_f.local_8]);
        if (driver_is_known(_f.local_8) != 0 && drivers[_f.local_8].team >= 0xd) {
            add_panel_area(_f.local_8, _f.local_c % 4 * 0x96 + 0x2d, _f.local_c / 4 * 0x11 + 0x46, _f.local_c % 4 * 0x96 + 0xb9, _f.local_c / 4 * 0x11 + 0x56);
            _f.local_c++;
        }
    }
    if (_f.local_c == 0) {
        LoadStringA(app_instance, 0x2201, (int)title_buffer, 0xff);
        _f.local_1c = (int)title_buffer;
        LoadStringA(app_instance, 0x273a, (int)text_buffer, 0xff);
        _f.local_20 = (int)text_buffer;
        show_message(main_window, _f.local_20, _f.local_1c, 0);
        close_panel(4);
        show_pick_driver_to_hire_panel();
    }
    else {
        show_panel(0);
    }
}
