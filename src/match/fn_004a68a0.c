// MATCH: exact
// Oracle function at virtual address 0x004a68a0.

#include "transport.h"
#include "sponsor.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int network_player;
extern int network_mode;
extern char DAT_006515b0[];
extern char DAT_006515b2[];
extern char DAT_006515b4[];
extern char DAT_006515bc[];
extern char DAT_006515be[];
extern char DAT_006515c0[];
extern char session_type;
extern int page_choice_1;
extern char DAT_0069eccc[];
extern char unsaved_changes;
extern int mouse_x;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int active_control;
extern int show_main_page();
extern int load_team_logo();
extern int find_driver();
extern int show_message();
extern int show_message_box();
extern int show_page();
extern int disable_control();
extern int restore_control_area();
extern int start_session();
extern int free_track_pictures();
extern int free_race_cars();
extern int draw_transport_row();
extern int share_out_staff();
extern int cost_of_transport();
extern int clear_race_results();
extern int send_three_numbers();
extern int send_packet();
extern int wait_for_network();
extern int wait_for_race();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memcpy();
extern int rand();

void transport_page_action(void)
{
    int text_3;
    int title_8;
    int text_2;
    int title_7;
    int the_text;
    int title;
    int text;
    int title_4;
    unsigned char hospitality_2;
    struct {
        short data;
        char buffer[14];
    } packet_2;
    int local_9;
    int driver_2;
    int local_8;

    switch (active_control) {
    case 1:
    case 4:
    case 7:
    case 0xa:
    case 0xd:
    case 0x10:
        driver_2 = (active_control - 1) / 3;
        if (team_transport[page_choice_1].available[driver_2] > team_transport[page_choice_1].taken[driver_2]) {
            (team_transport[page_choice_1].taken[driver_2])++;
            draw_transport_row(driver_2, 1);
        }
        return;
    case 2:
    case 5:
    case 8:
    case 0xb:
    case 0xe:
    case 0x11:
        driver_2 = (active_control - 2) / 3;
        if (team_transport[page_choice_1].taken[driver_2] > 0) {
            (team_transport[page_choice_1].taken[driver_2])--;
            draw_transport_row(driver_2, 1);
        }
        return;
    case 3:
    case 6:
    case 9:
    case 0xc:
    case 0xf:
    case 0x12:
        driver_2 = (active_control - 3) / 3;
        local_8 = team_transport[page_choice_1].available[driver_2] * (mouse_x - 0x78) / 0x64;
        local_8 = (team_transport[page_choice_1].available[driver_2] < local_8 + 1 ? team_transport[page_choice_1].available[driver_2] : local_8 + 1) > 0 ? (team_transport[page_choice_1].available[driver_2] < local_8 + 1 ? team_transport[page_choice_1].available[driver_2] : local_8 + 1) : 0;
        team_transport[page_choice_1].taken[driver_2] = local_8;
        draw_transport_row(driver_2, 1);
        return;
    case 0x13:
        (team_transport[page_choice_1].hospitality)++;
        if (team_transport[page_choice_1].hospitality >= 5) {
            team_transport[page_choice_1].hospitality = 4;
        }
        draw_transport_row(6, 1);
        return;
    case 0x14:
        hospitality_2 = team_transport[page_choice_1].hospitality;
        (team_transport[page_choice_1].hospitality)--;
        if (hospitality_2 == 0) {
            team_transport[page_choice_1].hospitality = 0;
        }
        draw_transport_row(6, 1);
        return;
    case 0x15:
        local_8 = ((mouse_x - 0x78) * 5) / 0x64;
        team_transport[page_choice_1].hospitality = (local_8 < 4 ? local_8 : 4) > 0 ? (local_8 < 4 ? local_8 : 4) : 0;
        draw_transport_row(6, 1);
        return;
    case 0x17:
        load_team_logo();
        free_track_pictures();
        free_race_cars();
        session_type = 0;
        show_main_page();
        return;
    case 0x16:
        if (team_transport[page_choice_1].taken[4] < 2 && team_transport[page_choice_1].available[4] >= 2) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            title_4 = (int)title_buffer;
            LoadStringA(app_instance, 0x2401, (int)text_buffer, 0xff);
            text = (int)text_buffer;
            show_message(main_window, text, title_4, 0);
            return;
        }
        if (team_transport[page_choice_1].taken[3] < 2 && team_transport[page_choice_1].available[3] >= 2) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            title = (int)title_buffer;
            LoadStringA(app_instance, 0x2402, (int)text_buffer, 0xff);
            the_text = (int)text_buffer;
            show_message(main_window, the_text, title, 0);
            return;
        }
        if (((short (*)[49])DAT_006515be)[page_choice_1][0] + *(short *)(DAT_006515c0 + page_choice_1 * 0x62) + *(short *)(DAT_006515bc + page_choice_1 * 0x62) <= 0xb) {
        }
        else {
            if (((short (*)[49])DAT_006515b2)[page_choice_1][0] + *(short *)(DAT_006515b4 + page_choice_1 * 0x62) + *(short *)(DAT_006515b0 + page_choice_1 * 0x62) < 0xb) {
                LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                title_7 = (int)title_buffer;
                LoadStringA(app_instance, 0x2403, (int)text_buffer, 0xff);
                text_2 = (int)text_buffer;
                show_message(main_window, text_2, title_7, 0);
                return;
            }
        }
        unsaved_changes = 1;
        if ((unsigned int)teams[page_choice_1].cash < cost_of_transport(page_choice_1)) {
            LoadStringA(app_instance, 0x1c5a, (int)title_buffer, 0xff);
            title_8 = (int)title_buffer;
            LoadStringA(app_instance, 0x1c59, (int)text_buffer, 0xff);
            text_3 = (int)text_buffer;
            show_message_box(main_window, text_3, title_8, 0x30);
            team_transport[page_choice_1].flags = team_transport[page_choice_1].flags | 1;
        }
        share_out_staff();
        teams[page_choice_1].transport_cost = cost_of_transport(page_choice_1);
        for (driver_2 = 0; driver_2 < 0x1a; driver_2++) {
            if (sponsors[driver_2].team == page_choice_1) {
                local_9 = ((unsigned short *)(DAT_0069eccc + page_choice_1 * 0xe78))[driver_2];
                if (team_transport[page_choice_1].hospitality >= sponsors[driver_2].wealth) {
                    local_9 = local_9 * 0x69;
                }
                else {
                    if (team_transport[page_choice_1].hospitality < sponsors[driver_2].wealth) {
                        local_9 = local_9 * 0x5a;
                    }
                    else {
                        local_9 = local_9 * 0x64;
                    }
                }
                local_9 = (unsigned int)local_9 / 0x64;
                ((short *)(DAT_0069eccc + page_choice_1 * 0xe78))[driver_2] = local_9;
            }
        }
        for (driver_2 = 0; driver_2 < 6; driver_2++) {
            transport_plans[page_choice_1].wanted[driver_2] = team_transport[page_choice_1].taken[driver_2];
        }
        transport_plans[page_choice_1].hospitality = team_transport[page_choice_1].hospitality;
        if (network_mode != 0 && network_player != 0) {
            packet_2.data = page_choice_1;
            memcpy((int)packet_2.buffer, (int)(transport_plans[page_choice_1].wanted), 0xe);
            send_packet(0x8b, 0, 0xfc, 0, (int)&packet_2.data, 0x10);
            wait_for_network(0x5dc);
        }
        if (team_transport[page_choice_1].taken[3] == 3 && rand() * 7 / 0x7fff == 0) {
            driver_2 = find_driver(page_choice_1, 2);
            if (driver_2 != 0) {
                if ((char)drivers[driver_2].experience < 1) {
                    (drivers[driver_2].experience)++;
                }
                if (network_mode != 0 && network_player != 0) {
                }
                send_three_numbers(driver_2, 9, 1);
                wait_for_network(0x5dc);
            }
        }
        if (network_mode != 0) {
            clear_race_results();
            disable_control(active_control);
            restore_control_area(active_control, 1);
            wait_for_race();
            return;
        }
        do {
            page_choice_1++;
            if (page_choice_1 == 0xd) {
                clear_race_results();
                start_session(4);
                return;
            }
        } while (teams[page_choice_1].control != 1);
        driver_2 = player_team;
        player_team = page_choice_1;
        load_team_logo();
        show_page(0);
        player_team = driver_2;
        return;
    }
}
