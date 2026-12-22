// MATCH: exact
// Oracle function at virtual address 0x00443cb0.

#include "control.h"
#include "track.h"

extern unsigned char chosen_circuit;
extern char chosen_country;
extern char edited_calendar[];
extern int calendar_race;
extern char season_tracks[];
extern char DAT_006b6604[];
extern char ui_mode;
extern char page_background;
extern int panel_control;
extern int active_control;
extern int show_customise_game_panel();
extern int draw_chosen_circuit();
extern int draw_calendar_row();
extern int show_area();
extern int restore_area();

void race_calendar_page_action(void)
{
    int row_j;
    int i;
    int control_value_o;
    int local_c;
    int local_10;

    i = chosen_circuit;
    local_c = i % 5 * 0x51 + 0x21;
    local_10 = (i / 5 & 3) * 0x64 + 0x32;
    switch (active_control) {
        return;
    case 2:
        for (i = 0; i < 0x10; i++) {
            *(short *)(season_tracks + i * 2) = *(int *)(edited_calendar + i * 4);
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
            row_j = calendar_race;
            calendar_race = active_control - 0x17;
            if ((calendar_race + 0) != row_j) {
                draw_calendar_row(row_j, 1);
                draw_calendar_row(calendar_race, 1);
                restore_area(local_c - 4, local_10 - 4, 0x48, 0x48);
                show_area(local_c - 4, local_10 - 4, 0x48, 0x48);
                chosen_circuit = *(char *)(season_tracks + calendar_race * 2);
                chosen_country = *(char *)(DAT_006b6604 + chosen_circuit * 0x94);
                draw_chosen_circuit(1);
            }
        }
        else {
            restore_area(local_c - 4, local_10 - 4, 0x48, 0x48);
            chosen_circuit = active_control - 3;
            chosen_country = *(char *)(DAT_006b6604 + chosen_circuit * 0x94);
            *(short *)(season_tracks + calendar_race * 2) = chosen_circuit;
            draw_chosen_circuit(1);
            draw_calendar_row(calendar_race, 1);
            show_area(local_c - 4, local_10 - 4, 0x48, 0x48);
        }
        return;
    case 0:
        ;
    }
}
