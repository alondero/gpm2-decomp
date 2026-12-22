// MATCH: exact
// Oracle function at virtual address 0x004a5360.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "transport.h"
#include "sponsor.h"
#include "track.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern int network_player;
extern int network_mode;
extern unsigned char DAT_0064604e;
extern unsigned char DAT_006514ec;
extern unsigned short helicopter_view_on;
extern unsigned short race_flags;
extern int page_choice_1;
extern short race_index;
extern int common_button_pictures;
extern int control_pictures;
extern short player_team;
extern int main_window;
extern short current_year;
extern char DAT_007168d8;
extern int control_count;
extern char DAT_00718b28;
extern char DAT_00718b2c;
extern char DAT_00718b30;
extern char DAT_00718b34;
int no_key_action();
int count_assistants(unsigned int team, int role);
int find_driver(unsigned int team, unsigned int seat);
int open_page(int draw, int handler, int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_press_hotspot(int value, int x, int y, int width, int height);
int show_page(int flags);
int disable_control(int control);
int start_session(int session);
int plan_transport(void);
int draw_transport_page(void);
int transport_page_action(void);
int cost_of_transport(int team);
int allocate_race();
int clear_race_results(void);
int set_cursor(int cursor_id);
int wait_for_race();

void show_transport_page(void)
{
    int dd;
    int gg;
    int the_team;
    int team_4;
    int y_2;
    int jj;
    int count;
    unsigned int pp [18];

    team_4 = 0;
    pp[0] = 0x31;
    pp[1] = 0x71;
    pp[2] = 0x32;
    pp[3] = 0x77;
    pp[4] = 0x33;
    pp[5] = 0x65;
    pp[6] = 0x34;
    pp[7] = 0x72;
    pp[8] = 0x35;
    pp[9] = 0x74;
    pp[10] = 0x36;
    pp[0xb] = 0x79;
    pp[0xc] = 0x37;
    pp[0xd] = 0x75;
    pp[0xe] = 0x38;
    pp[0xf] = 0x69;
    pp[0x10] = 0x39;
    pp[0x11] = 0x6f;
    if ((network_mode == 2) && (network_player != 0)) {
        SetTimer(main_window, 0x1e, 4000, (TIMERPROC)0x0);
    }
    page_choice_1 = 0;
    if (network_mode != 0) {
        page_choice_1 = (int)player_team;
    }
    else {
        allocate_race();
    }
    if ((network_mode != 0) && (network_player != 0)) {
        set_cursor(0x7f02);
        start_session(8);
        control_pictures = common_button_pictures;
        set_cursor(0x7f00);
    }
    if ((race_index == 0) && (current_year == 0x7cc)) {
        plan_transport();
    }
    for (; team_4 < 0xd; team_4 = team_4 + 1) {
        dd = transport_plans[team_4].wanted[0];
        team_transport[team_4].available[0] = count_assistants(team_4, 4) + 1;
        if (team_transport[team_4].available[0] < dd) {
            dd = team_transport[team_4].available[0];
        }
        team_transport[team_4].taken[0] = dd;
        dd = transport_plans[team_4].wanted[1];
        team_transport[team_4].available[1] = count_assistants(team_4, 5) + 1;
        if (team_transport[team_4].available[1] < dd) {
            dd = team_transport[team_4].available[1];
        }
        team_transport[team_4].taken[1] = dd;
        dd = transport_plans[team_4].wanted[2];
        team_transport[team_4].available[2] = count_assistants(team_4, 6) + 1;
        if (team_transport[team_4].available[2] < dd) {
            dd = team_transport[team_4].available[2];
        }
        team_transport[team_4].taken[2] = dd;
        count = 0;
        for (the_team = 0; the_team < 3; the_team = the_team + 1) {
            if (chassis[team_4][the_team].season_built != -1) {
                count = count + 1;
            }
        }
        dd = transport_plans[team_4].wanted[3];
        if (find_driver(team_4, 2) != 0) {
            team_transport[team_4].available[3] = 3;
        }
        else {
            team_transport[team_4].available[3] = 2;
        }
        if (team_transport[team_4].available[3] < dd) {
            dd = team_transport[team_4].available[3];
        }
        team_transport[team_4].taken[3] = dd;
        team_transport[team_4].available[4] = (short)count;
        team_transport[team_4].taken[4] =
            min(transport_plans[team_4].wanted[4], count);
        team_transport[team_4].available[5] = 100;
        team_transport[team_4].taken[5] =
            transport_plans[team_4].wanted[5];
        team_transport[team_4].sponsors = 0;
        team_transport[team_4].home_sponsor = 0;
        for (the_team = 0; the_team < 0x1a; the_team = the_team + 1) {
            if (sponsors[the_team].team == team_4) {
                ++team_transport[team_4].sponsors;
                if (sponsors[the_team].country == current_track.country) {
                    team_transport[team_4].home_sponsor = 1;
                }
            }
        }
        team_transport[team_4].hospitality = (&DAT_006514ec)[team_4 * 0xe];
        team_transport[team_4].flags = 0;
        gg = *(int *)(&DAT_007168d8 +
            (unsigned int)teams[team_4].home_country * 0x54 + current_track.country * 4);
        team_transport[team_4].person_cost = (unsigned int)(gg * 0x12) / 100 / 20;
        team_transport[team_4].car_cost = (unsigned int)(gg * 0x36) / 100 / 3;
        team_transport[team_4].parts_cost = (unsigned int)(gg * 0x1c) / 100 / 100;
        teams[team_4].transport_cost = 0;
    }
    page_choice_1 = -1;
    if (network_mode != 0) {
        if (teams[player_team].absent == 0) {
            page_choice_1 = (int)player_team;
        }
        else {
            wait_for_race();
            return;
        }
    }
    else {
        for (the_team = 0; the_team < 0xd; the_team = the_team + 1) {
            if (teams[the_team].absent != 0) {
                team_transport[the_team].flags = 1;
            }
            else {
                if (teams[the_team].control == 1) {
                    page_choice_1 = the_team;
                    the_team = 0xd;
                }
                else {
                    teams[the_team].transport_cost = cost_of_transport(the_team);
                }
            }
        }
    }
    if (page_choice_1 == -1) {
        clear_race_results();
        start_session(4);
    }
    else {
        helicopter_view_on = 0;
        race_flags = race_flags & 0xffef;
        DAT_0064604e = 0;
        open_page((void *)draw_transport_page, (void *)transport_page_action, (void *)no_key_action);
        for (the_team = 0; the_team < 7; the_team = the_team + 1) {
            jj = 0x78;
            if (the_team >= 4) {
                if (the_team >= 6) {
                    y_2 = the_team * 0x14 + 0xa0;
                }
                else {
                    y_2 = the_team * 0x14 + 0x82;
                }
            }
            else {
                y_2 = the_team * 0x14 + 100;
            }
            add_control(0, &DAT_00718b28, jj + 0x82, y_2 - 2, 0, pp[the_team * 2], 0, 0, 8);
            add_control(0, &DAT_00718b2c, jj + 0x6e, y_2 - 2, 0, pp[the_team * 2 + 1], 0, 0, 0x10);
            add_press_hotspot(0, jj - 10, y_2, 0x78, 0x10);
        }
        add_control(0, &DAT_00718b30, 0x23a, 0x199, 2, 0x400d, 1, 7, 0);
        add_control(0, &DAT_00718b34, 500, 0x199, 2, 0x401b, 1, 9, 0);
        if (network_mode != 0) {
            disable_control(control_count - 1);
        }
        show_page(0);
    }
}
