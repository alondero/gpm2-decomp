// MATCH: exact
// Oracle function at virtual address 0x00485330.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned int network_player;
extern int network_mode;
extern int race_list_owner;
extern unsigned char DAT_0066d3b2;
extern int page_event;
extern unsigned char player_team;
extern char ui_mode;
extern unsigned char DAT_00715080;
extern int panel_control;
extern unsigned int panel_event;
extern int active_control;
extern unsigned int _DAT_00645fcc;
int restore_screen();
int show_area(int x, int y, int width, int height);
int show_race_page(void);
int draw_car_details_panel(void);
int resume_race_clock(void);
int redraw_window(int window);
int find_window(int kind);
int restore_window(int window);
unsigned int send_packet(int type, int param_2, int target, unsigned int flags);
int FUN_00533b50();

void pick_car_on_track_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int control_value;
    } _f;
#pragma pack(pop)

    switch (active_control) {
    case 1:
        if ((network_mode != 0) && ((network_player + 0) == race_list_owner)) {
            send_packet(100, 0, 0xfe, 0, &player_team, 1);
        }
        DAT_0066d3b2 = 0;
        FUN_00533b50();
        DAT_00715080 = 0xff;
        show_race_page();
        restore_window(0);
        resume_race_clock();
        break;
    default:
        if (ui_mode == '\n') {
            _f.control_value = panel_controls[panel_control].value;
        }
        else {
            _f.control_value = page_controls[active_control].value;
        }
        if (ui_mode == '\n') {
            _f.local_8 = panel_event == 1;
        }
        else {
            _f.local_8 = page_event == 1;
        }
        if (_f.local_8) {
            _DAT_00645fcc = _f.control_value;
            draw_car_details_panel();
        }
        else {
            if (ui_mode == '\n') {
                _f.local_c = panel_event == 3;
            }
            else {
                _f.local_c = page_event == 3;
            }
            if (_f.local_c) {
                restore_screen();
            }
        }
        show_area(0, 0, 0x280, 0x1cc);
        redraw_window(find_window(1));
        break;
    }
}
