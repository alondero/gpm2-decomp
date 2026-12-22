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
extern char page_background;
extern int panel_control;
extern int active_control;
extern int show_customise_game_panel();
extern int FUN_004428f0();
extern int FUN_00443bd0();
extern int show_area();
extern int restore_area();

void race_calendar_page_action(void)
{
    int local_1;
    int i;
    int control_value_o;
    int local_c;
    int local_10;

    i = DAT_006973d8;
    local_c = i % 5 * 0x51 + 0x21;
    local_10 = (i / 5 & 3) * 0x64 + 0x32;
    switch (active_control) {
        return;
    case 2:
        for (i = 0; i < 0x10; i++) {
            *(short *)(season_tracks + i * 2) = *(int *)(DAT_006973f0 + i * 4);
        }
    case 1:
        current_track = tracks[*(short *)season_tracks];
        page_background = 0xff;
        show_customise_game_panel();
        return;
    default:
        if (ui_mode == 0xa) {
            control_value_o = panel_controls[panel_control].value;
        }
        else {
            control_value_o = page_controls[active_control].value;
        }
        if (control_value_o == 1) {
            local_1 = DAT_0069c8fc;
            DAT_0069c8fc = active_control - 0x17;
            if ((DAT_0069c8fc + 0) != local_1) {
                FUN_00443bd0(local_1, 1);
                FUN_00443bd0(DAT_0069c8fc, 1);
                restore_area(local_c - 4, local_10 - 4, 0x48, 0x48);
                show_area(local_c - 4, local_10 - 4, 0x48, 0x48);
                DAT_006973d8 = *(char *)(season_tracks + DAT_0069c8fc * 2);
                DAT_006973d9 = *(char *)(DAT_006b6604 + DAT_006973d8 * 0x94);
                FUN_004428f0(1);
            }
        }
        else {
            restore_area(local_c - 4, local_10 - 4, 0x48, 0x48);
            DAT_006973d8 = active_control - 3;
            DAT_006973d9 = *(char *)(DAT_006b6604 + DAT_006973d8 * 0x94);
            *(short *)(season_tracks + DAT_0069c8fc * 2) = DAT_006973d8;
            FUN_004428f0(1);
            FUN_00443bd0(DAT_0069c8fc, 1);
            show_area(local_c - 4, local_10 - 4, 0x48, 0x48);
        }
        return;
    case 0:
        ;
    }
}
