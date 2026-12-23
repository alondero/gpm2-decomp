// MATCH: exact
// Oracle function at virtual address 0x0045d7e0.

#include "speed.h"
#include "control.h"
#include "track.h"
#include "chassis.h"
#include "team.h"

extern char wind_tunnel_step[];
extern int network_mode;
extern char tunnel_points[];
extern char tunnel_points_y[];
extern short tunnel_last_point;
extern char tunnel_point_count[];
extern unsigned char tunnel_opened_from_setup;
extern char wind_tunnel_ticks;
extern int wind_tunnel_state;
extern unsigned short tunnel_point;
extern unsigned char wind_tunnel_was_used;
extern int page_event;
extern int page_choice_1;
extern int page_choice_2;
extern int mouse_x;
extern int mouse_y;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int panel_event;
extern int active_control;
extern int start_page_timer();
extern int restart_timers();
extern int stop_page_timer();
extern int advance_game();
extern int show_message();
extern int show_page();
extern int icon_bar_action();
extern int show_externals_page();
extern int draw_wing_angles();
extern int work_out_performance();
extern int show_car_setup_page();
extern int send_wing_angles();
extern int book_payment();
extern int wing_angle_for_weather();
extern int wing_reference_angle();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _lcreat(int, int);
__declspec(dllimport) int __stdcall _lwrite(int, int, int);
extern double atan2();

void wind_tunnel_page_action(void)
{
    int unread;
    char local_4[4];
    int unread_n;
    int local_50;
    char local_34[4];
    char local_10[4];
    int the_unread;
    int text_8;
    int local_6;
    char local_24[4];
    int local_20;
    int the_control_value;
    struct {
        int file;
        int top_speed;
        int wing_angle;
        char local_c;
        char pad_1[3];
        short front_wing;
        short rear_wing;
        int wing_angle_2;
    } packet_2;
    int local_2;
    int title_m;
    char local_1[4];
    char local_44[4];

    switch (active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        if (wind_tunnel_was_used != 0 && teams[player_team].facility_state[3] != 2) {
            book_payment(player_team, 0x15, 0xc350);
        }
        if (tunnel_opened_from_setup == 0) {
            show_externals_page();
        }
        else {
            show_car_setup_page();
        }
        break;
    case 2:
        if (wind_tunnel_state == 0) {
            wind_tunnel_was_used = 1;
            packet_2.local_c = current_track.wing_angle;
            current_track.wing_angle = 1;
            packet_2.wing_angle_2 = wing_angle_for_weather();
            packet_2.wing_angle = wing_reference_angle();
            packet_2.front_wing = chassis[player_team][page_choice_2].front_wing;
            packet_2.rear_wing = chassis[player_team][page_choice_2].rear_wing;
            chassis[player_team][page_choice_2].front_wing = 0;
            chassis[player_team][page_choice_2].rear_wing = 0;
            work_out_performance(0);
            chassis[player_team][page_choice_2].front_wing = packet_2.front_wing;
            chassis[player_team][page_choice_2].rear_wing = packet_2.rear_wing;
            current_track.wing_angle = packet_2.local_c;
            packet_2.top_speed = (chassis[player_team][page_choice_2].top_speed / 0x64 + 0x32) * 0x64;
            if (packet_2.front_wing != packet_2.wing_angle_2) {
                if (packet_2.front_wing > packet_2.wing_angle_2) {
                    packet_2.front_wing = packet_2.front_wing - packet_2.wing_angle_2 >> 1;
                }
                else {
                    packet_2.front_wing = packet_2.wing_angle_2 - packet_2.front_wing >> 1;
                }
            }
            if (packet_2.rear_wing != packet_2.wing_angle) {
                if (packet_2.rear_wing > packet_2.wing_angle) {
                    packet_2.rear_wing = packet_2.rear_wing - packet_2.wing_angle >> 1;
                }
                else {
                    packet_2.rear_wing = packet_2.wing_angle - packet_2.rear_wing >> 1;
                }
                packet_2.front_wing = ((&packet_2.rear_wing)[0]) + packet_2.front_wing;
            }
            if (packet_2.front_wing < 0xa) {
                packet_2.top_speed -= packet_2.front_wing * 0x50;
            }
            else {
                packet_2.top_speed -= packet_2.front_wing * 0x3c;
            }
            straight_speeds[player_team][page_choice_2].speed[0] = packet_2.top_speed / 0x64;
            corner_speeds[player_team][page_choice_2].speed[0] = ((0xb4 - chassis[player_team][page_choice_2].front_wing) + chassis[player_team][page_choice_2].rear_wing >> 1) + chassis[player_team][page_choice_2].corner_penalty / 0x64 + 0x28;
            if (straight_speeds[player_team][page_choice_2].speed[0] - 0xa <= corner_speeds[player_team][page_choice_2].speed[0]) {
                corner_speeds[player_team][page_choice_2].speed[0] = straight_speeds[player_team][page_choice_2].speed[0] - 0xa;
            }
            wind_tunnel_state = 1;
            tunnel_point = 0;
            tunnel_last_point = 0x18;
            wind_tunnel_ticks = 0;
            start_page_timer((int)wind_tunnel_step, 0xa);
        }
        break;
    case 3:
        stop_page_timer();
        wind_tunnel_state = 0;
        show_page(0);
        break;
    case 6:
        *(short *)(tunnel_points + tunnel_point * 4) = mouse_x;
        *(short *)(tunnel_points_y + tunnel_point * 4) = mouse_y;
        tunnel_point++;
        *(short *)tunnel_point_count = (short)tunnel_point;
        break;
    case 7:
        packet_2.file = _lcreat("tunnel1.wtd", 0);
        _lwrite(packet_2.file, (int)tunnel_point_count, 2);
        _lwrite(packet_2.file, (int)tunnel_points, 0x960);
        _lclose(packet_2.file);
        break;
    default:
        if (ui_mode == 0xa) {
            the_control_value = panel_controls[panel_control].value;
        }
        else {
            the_control_value = page_controls[active_control].value;
        }
        if (the_control_value >= 0x64) {
            icon_bar_action();
            return;
        }
    }
    if (wind_tunnel_state == 0) {
        switch (active_control) {
        case 4:
            if (atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x1ea)) * -57.0 >= 90.0) {
                *(int *)local_1 = 0;
                unread_n = 0x40568000;
            }
            else {
                *(double *)local_1 = atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x1ea)) * -57.0;
            }
            if (*(double *)local_1 > 0.0) {
                if (atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x1ea)) * -57.0 >= 90.0) {
                    *(int *)local_34 = 0;
                    local_2 = 0x40568000;
                }
                else {
                    *(double *)local_34 = atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x1ea)) * -57.0;
                }
                local_20 = local_2;
                *(int *)local_24 = *(int *)local_34;
            }
            else {
                *(int *)local_24 = 0;
                local_20 = 0;
            }
            chassis[page_choice_1][page_choice_2].front_wing = (int)*(double *)local_24;
            draw_wing_angles(1, 1);
            break;
        case 5:
            if (atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x230)) * -57.0 >= 90.0) {
                *(int *)local_44 = 0;
                unread = 0x40568000;
            }
            else {
                *(double *)local_44 = atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x230)) * -57.0;
            }
            if (*(double *)local_44 > 0.0) {
                if (atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x230)) * -57.0 >= 90.0) {
                    *(int *)local_10 = 0;
                    local_6 = 0x40568000;
                }
                else {
                    *(double *)local_10 = atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x230)) * -57.0;
                }
                the_unread = local_6;
                *(int *)local_4 = *(int *)local_10;
            }
            else {
                *(int *)local_4 = 0;
                the_unread = 0;
            }
            chassis[page_choice_1][page_choice_2].rear_wing = (int)*(double *)local_4;
            draw_wing_angles(1, 1);
            break;
        }
        if ((active_control == 4 || active_control == 5) && (network_mode == 2 || (local_50 = ui_mode == 0xa ? panel_event == 4 : page_event == 4) != 0)) {
            send_wing_angles(page_choice_1, page_choice_2);
        }
    }
    else {
        if (active_control >= 4 && active_control <= 5) {
            LoadStringA(app_instance, 0x1a93, (int)title_buffer, 0xff);
            title_m = (int)title_buffer;
            LoadStringA(app_instance, 0x1a92, (int)text_buffer, 0xff);
            text_8 = (int)text_buffer;
            show_message(main_window, text_8, title_m, 0x10);
            active_control = 0x270f;
            restart_timers();
        }
    }
}
