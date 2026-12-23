// MATCH: exact
// Oracle function at virtual address 0x0040dda0.

#include "network_state.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern unsigned char session_type;
extern unsigned char stages_to_play;
extern int panel_control;
extern int draw_panel_control();
extern int close_panel();
extern int toggle_control();
extern int enable_race_menus();
extern int show_race_windows();
extern int send_race_action();

void race_stages_panel_action(void)
{
    switch (panel_control) {
    case 0:
        if (network.mode != 0 && network.player == 0) {
            send_race_action(1, 0, 0x6c, stages_to_play, session_type);
        }
        close_panel(0);
        enable_race_menus();
        show_race_windows();
        return;
    default:
        if ((stages_to_play >> panel_control - 1 & 1) != 0) {
            stages_to_play = (stages_to_play + 0) & ~(1 << panel_control - 1);
        }
        else {
            stages_to_play = stages_to_play | 1 << panel_control - 1;
        }
        toggle_control(panel_control, 2);
        draw_panel_control(panel_control, 0);
        return;
    }
}
