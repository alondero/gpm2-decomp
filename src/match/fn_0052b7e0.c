// MATCH: exact
// Oracle function at virtual address 0x0052b7e0.

#include "car.h"

extern int DAT_0069c998;
extern int panel_y;
extern char DAT_006e574c[];
extern int panel_x;
extern int panel_control;
extern int draw_panel_text();
extern int FUN_00406e20();
extern int driver_name();
extern int show_area();
extern int FUN_0052b4d0();

void FUN_0052b7e0(void)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (panel_control) {
    case 0:
        FUN_00406e20(4);
        FUN_0052b4d0(*(int *)(DAT_006e574c + (DAT_0069c998 << 6)));
        return;
    case 1:
        FUN_00406e20(0);
        return;
    default:
        if (panel_control != DAT_0069c998) {
            _f.local_4 = DAT_0069c998 - 2;
            if (_f.local_4 >= 0) {
                if (_f.local_4 >= 0xd) {
                    _f.local_8 = _f.local_4 - 0xd << 4;
                }
                else {
                    _f.local_8 = _f.local_4 << 4;
                }
                draw_panel_text(driver_name(cars[*(int *)(DAT_006e574c + (DAT_0069c998 << 6))].driver), (_f.local_4 < 0xd ? 0x23 : 0xf0) - 0xa, _f.local_8 + 0x24, 0, 0xb);
                if (_f.local_4 >= 0xd) {
                    _f.local_c = _f.local_4 - 0xd << 4;
                }
                else {
                    _f.local_c = _f.local_4 << 4;
                }
                show_area((_f.local_4 < 0xd ? 0x23 : 0xf0) + panel_x - 0xa, (int)((unsigned int)_f.local_c + 0x24) + panel_y, 0x96, 0x10);
            }
            DAT_0069c998 = panel_control;
            _f.local_4 = DAT_0069c998 - 2;
            if (_f.local_4 >= 0xd) {
                _f.local_10 = _f.local_4 - 0xd << 4;
            }
            else {
                _f.local_10 = _f.local_4 << 4;
            }
            draw_panel_text(driver_name(cars[*(int *)(DAT_006e574c + (DAT_0069c998 << 6))].driver), (_f.local_4 < 0xd ? 0x23 : 0xf0) - 0xa, _f.local_10 + 0x24, 0, 0x64);
            if (_f.local_4 >= 0xd) {
                _f.local_14 = _f.local_4 - 0xd << 4;
            }
            else {
                _f.local_14 = _f.local_4 << 4;
            }
            show_area((_f.local_4 < 0xd ? 0x23 : 0xf0) + panel_x - 0xa, (int)((unsigned int)_f.local_14 + 0x24) + panel_y, 0x96, 0x10);
        }
        return;
    }
}
