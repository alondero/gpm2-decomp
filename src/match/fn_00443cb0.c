// MATCH: exact
// Oracle function at virtual address 0x00443cb0.

#include "control.h"
#include "track.h"

extern unsigned char DAT_006973d8;
extern char DAT_006973d9;
extern char DAT_006973f0[];
extern int DAT_0069c8fc;
extern char season_tracks[];
extern char DAT_006b6604[];
extern char ui_mode;
extern char DAT_00715080;
extern int panel_control;
extern int active_control;
extern int show_customise_game_panel();
extern int FUN_004428f0();
extern int FUN_00443bd0();
extern int show_area();
extern int restore_area();

void race_calendar_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int control_value;
        int local_10;
        int local_c;
        int local_8;
        int i;
    } _f;
#pragma pack(pop)

    _f.i = DAT_006973d8;
    _f.local_c = _f.i % 5 * 0x51 + 0x21;
    _f.local_10 = (_f.i / 5 & 3) * 0x64 + 0x32;
    switch (active_control) {
        return;
    case 2:
        for (_f.i = 0; _f.i < 0x10; _f.i++) {
            *(short *)(season_tracks + _f.i * 2) = *(int *)(DAT_006973f0 + _f.i * 4);
        }
    case 1:
        current_track = tracks[*(short *)season_tracks];
        DAT_00715080 = 0xff;
        show_customise_game_panel();
        return;
    default:
        if (ui_mode == 0xa) {
            _f.control_value = panel_controls[panel_control].value;
        }
        else {
            _f.control_value = page_controls[active_control].value;
        }
        if (_f.control_value == 1) {
            _f.local_8 = DAT_0069c8fc;
            DAT_0069c8fc = active_control - 0x17;
            if (((&DAT_0069c8fc)[0] + 0) != _f.local_8) {
                FUN_00443bd0(_f.local_8, 1);
                FUN_00443bd0(DAT_0069c8fc, 1);
                restore_area(_f.local_c - 4, _f.local_10 - 4, 0x48, 0x48);
                show_area(_f.local_c - 4, _f.local_10 - 4, 0x48, 0x48);
                DAT_006973d8 = *(char *)(season_tracks + DAT_0069c8fc * 2);
                DAT_006973d9 = *(char *)(DAT_006b6604 + DAT_006973d8 * 0x94);
                FUN_004428f0(1);
            }
        }
        else {
            restore_area(_f.local_c - 4, _f.local_10 - 4, 0x48, 0x48);
            DAT_006973d8 = active_control - 3;
            DAT_006973d9 = *(char *)(DAT_006b6604 + DAT_006973d8 * 0x94);
            *(short *)(season_tracks + DAT_0069c8fc * 2) = DAT_006973d8;
            FUN_004428f0(1);
            FUN_00443bd0(DAT_0069c8fc, 1);
            show_area(_f.local_c - 4, _f.local_10 - 4, 0x48, 0x48);
        }
        return;
    case 0:
        ;
    }
}
