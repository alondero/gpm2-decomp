// MATCH: exact
// Oracle function at virtual address 0x00514fd0.

#include "control.h"
#include "car.h"

extern int tyre_set_before_stop;
extern int pit_repair_time;
extern int pit_stop_choice;
extern int network_player;
extern int network_mode;
extern int setup_is_for_testing;
extern char DAT_0058abc0[];
extern int DAT_00638ba8;
extern short focus_car;
extern short page_context;
extern unsigned char session_type;
extern int pit_repair_changed;
extern char session_started;
extern char page_text[];
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int scratch_buffer;
extern int active_control;
extern int show_drop_down_panel();
extern int show_message();
extern int show_message_box();
extern int draw_control();
extern int shade_control();
extern int enable_control();
extern int stop_page_key_timers();
extern int load_internals_page();
extern int load_externals_page();
extern int load_driver_aids_page();
extern int load_car_setup_page();
extern int team_car();
extern int send_packet();
extern int next_running_seat_after();
extern int open_pit_stops_page();
extern int draw_laps_to_stop();
extern int draw_driver_comments();
extern int draw_empty_pit_laps();
extern int draw_tyre_sets();
extern int leave_pit_stops_page();
extern int sort_pit_laps();
extern int pit_tyres_chosen();
extern int reset_tyre_pressure();
extern int show_pit_repair_panel();
extern int show_driver_orders_panel();
extern int add_system_menu();
extern int raise_stop_counter();
extern int pit_stop_time();
extern int record_pit_time();
extern int pit_time_to_ticks();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int memcpy();
extern int sprintf();
extern int strcat();
extern int strcpy();

void pit_stops_page_action(void)
{
    int text_7;
    int title_k;
    int text_6;
    int title_j;
    int text_5;
    int title_9;
    int text_4;
    int title_h;
    int text_3;
    int title_8;
    int text_b;
    int title_g;
    int text_2;
    int title_7;
    int the_text;
    int title;
    int this_title;
    int text_a;
    int this_format;
    int text;
    int the_title;
    int this_text;
    int title_a;
    struct {
        int control;
        int local_f0;
        int local_ec;
        int lap;
        int stop_counter;
        int stop_time;
    } packet_3;
    int car_5;
    int local_d8;
    char text_12[200];
    int local_9;
    struct {
        char local_8[2];
        short local_6;
    } record_8;
    int local_8;

    local_8 = 0;
    switch (active_control) {
    case 0:
        return;
    case 1:
        cars[page_choice_3].fuel_to_add = atoi((int)(page_text + 0x96)) - cars[page_choice_3].fuel_laps;
        car_5 = team_car(0, player_team);
        if (cars[car_5].tyres[cars[car_5].tyre_set].compound == 0) {
            LoadStringA(app_instance, 0x1cb6, (int)title_buffer, 0xff);
            title_a = (int)title_buffer;
            LoadStringA(app_instance, 0x92e, (int)text_buffer, 0xff);
            this_text = (int)text_buffer;
            show_message(main_window, this_text, title_a, 0);
            return;
        }
        car_5 = team_car(1, player_team);
        if (cars[car_5].tyres[cars[car_5].tyre_set].compound == 0) {
            LoadStringA(app_instance, 0x1cb6, (int)title_buffer, 0xff);
            the_title = (int)title_buffer;
            LoadStringA(app_instance, 0x92e, (int)text_buffer, 0xff);
            text = (int)text_buffer;
            show_message(main_window, text, the_title, 0);
            return;
        }
        *(int *)record_8.local_8 = pit_stop_time(cars[page_choice_3].driver, cars[page_choice_3].tyre_set - tyre_set_before_stop == 0 ? 0 : 1, cars[page_choice_3].fuel_to_add);
        cars[page_choice_3].stop_time = *(short *)record_8.local_8;
        if (pit_repair_changed != 0) {
            cars[page_choice_3].stop_time = (unsigned short)cars[page_choice_3].stop_time + (pit_repair_time * 0x64 & 0xffff);
        }
        cars[page_choice_3].fuel_laps = cars[page_choice_3].fuel_laps + cars[page_choice_3].fuel_to_add;
        cars[page_choice_3].fuel_to_add = 0;
        sort_pit_laps(page_choice_1);
    case 0x16:
        if (active_control == 0x16) {
            memcpy((int)&cars[page_choice_3], scratch_buffer + 0x7bc0, 0x606);
        }
        LoadStringA(app_instance, 0x1cb7, (int)text_buffer, 0xff);
        this_format = (int)text_buffer;
        sprintf((int)text_12, this_format, (unsigned short)cars[page_choice_3].stop_time / 0x3e8, (unsigned short)cars[page_choice_3].stop_time % 0x3e8 / 0x64);
        if (active_control == 1 && session_started != 0 && session_type == 5) {
            if (record_8.local_6 != 0) {
                strcat((int)text_12, "\n");
                LoadStringA(app_instance, record_8.local_6 + 0x92f, (int)text_buffer, 0xff);
                text_a = (int)text_buffer;
                strcat((int)text_12, text_a);
            }
            if (active_control == 1) {
                record_pit_time(page_choice_3, *(short *)record_8.local_8);
            }
            LoadStringA(app_instance, 0x1cb8, (int)text_buffer, 0xff);
            this_title = (int)text_buffer;
            show_message_box(main_window, (int)text_12, this_title, 0);
        }
        else {
            cars[page_choice_3].stop_time = 0;
        }
        cars[page_choice_3].stop_counter = pit_time_to_ticks((unsigned short)cars[page_choice_3].stop_time);
        cars[page_choice_3].stop_time = 0;
        raise_stop_counter(page_choice_3);
        if (network_mode != 0 && session_type == 5 && network_player != 0) {
            packet_3.control = active_control;
            packet_3.local_f0 = page_choice_3;
            packet_3.local_ec = *(short *)record_8.local_8;
            packet_3.lap = cars[page_choice_3].lap;
            packet_3.stop_counter = cars[page_choice_3].stop_counter;
            packet_3.stop_time = (unsigned short)cars[page_choice_3].stop_time;
            send_packet(0x74, 0, 0xfc, 0, (int)&packet_3.control, 0x18);
        }
        if (network_mode != 0) {
            add_system_menu();
        }
        leave_pit_stops_page();
        return;
    case 2:
        cars[page_choice_3].fuel_laps = atoi((int)(page_text + 0x96));
        cars[page_choice_3].fuel_to_add = 0;
        sort_pit_laps(page_choice_1);
        open_pit_stops_page(page_choice_1, next_running_seat_after(page_choice_1, page_choice_2), page_choice_2 == 0 ? 1 : 0);
        return;
    case 3:
    case 4:
    case 5:
        if (cars[page_choice_3].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            title = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            the_text = (int)text_buffer;
            show_message(main_window, the_text, title, 0);
        }
        else {
            local_9 = atoi((int)(page_text + 0x96));
            if (active_control == 4) {
                local_9++;
            }
            else {
                if (active_control == 5) {
                    if (session_type != 5 || session_started == 0 || cars[page_choice_3].fuel_laps < local_9) {
                        if (session_type == 5 || local_9 != 0) {
                            local_9--;
                        }
                    }
                    else {
                        draw_control(active_control, 0);
                        stop_page_key_timers();
                        active_control = 0x270f;
                        LoadStringA(app_instance, 0x1cb8, (int)title_buffer, 0xff);
                        title_7 = (int)title_buffer;
                        LoadStringA(app_instance, 0x277d, (int)text_buffer, 0xff);
                        text_2 = (int)text_buffer;
                        show_message(main_window, text_2, title_7, 0);
                    }
                }
                else {
                    if (session_type == 5 && session_started != 0 && cars[page_choice_3].fuel_laps > local_9) {
                        LoadStringA(app_instance, 0x1cb8, (int)title_buffer, 0xff);
                        title_g = (int)title_buffer;
                        LoadStringA(app_instance, 0x277d, (int)text_buffer, 0xff);
                        text_b = (int)text_buffer;
                        show_message(main_window, text_b, title_g, 0);
                        local_9 = cars[page_choice_3].fuel_laps;
                        sprintf((int)(page_text + active_control * 0x32), "%d", local_9);
                        strcpy((int)(DAT_0058abc0 + active_control * 0x32 + 0x300e), (int)(page_text + active_control * 0x32));
                        draw_control(active_control, 0);
                    }
                }
            }
            local_9 = cars[page_choice_3].fuel_capacity < local_9 ? cars[page_choice_3].fuel_capacity : local_9;
            sprintf((int)(page_text + 0x96), "%d", local_9);
            draw_control(3, 0);
        }
        return;
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xa:
    case 0xb:
    case 0xc:
    case 0xd:
        if (cars[page_choice_3].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            title_8 = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            text_3 = (int)text_buffer;
            show_message(main_window, text_3, title_8, 0);
        }
        else {
            if (active_control == 0xd) {
                cars[page_choice_3].tyres[7].compound = 6;
                cars[page_choice_3].tyres[7].laps = 0;
                cars[page_choice_3].tyres[7].condition = 0x64;
                reset_tyre_pressure(page_choice_3);
            }
            if ((cars[page_choice_3].tyres[active_control - 6].compound == 0 || (char)cars[page_choice_3].tyres[active_control - 6].condition == 0x64) && active_control != 0xd) {
                pit_stop_choice = active_control - 6;
                pit_tyres_chosen(2, 0xe);
                goto LAB_00515cd1;
                pit_stop_choice = active_control - 6;
                car_5 = page_controls[active_control].right;
                page_controls[active_control].right = 0x104;
                show_drop_down_panel(active_control, 0xe, (int)pit_tyres_chosen);
                page_controls[active_control].right = car_5;
            LAB_00515cd1:
                ;
            }
            else {
                cars[page_choice_3].tyre_set = active_control - 6;
                reset_tyre_pressure(page_choice_3);
                draw_tyre_sets(1);
                draw_driver_comments(1);
            }
        }
        return;
    case 0x17:
        show_pit_repair_panel();
        return;
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
        if (cars[page_choice_3].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            title_h = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            text_4 = (int)text_buffer;
            show_message(main_window, text_4, title_h, 0);
        }
        else {
            page_context = 5;
            player_team = page_choice_1;
            cars[page_choice_3].fuel_laps = atoi((int)(page_text + 0x96));
            cars[page_choice_3].fuel_to_add = 0;
            sort_pit_laps(page_choice_1);
            switch (active_control) {
            case 0x18:
                load_internals_page();
                break;
            case 0x19:
                load_externals_page();
                break;
            case 0x1b:
                setup_is_for_testing = 0;
                load_car_setup_page();
                break;
            case 0x1a:
                load_driver_aids_page();
                break;
            }
        }
        return;
    case 0x1c:
        if (cars[page_choice_3].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            title_9 = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            text_5 = (int)text_buffer;
            show_message(main_window, text_5, title_9, 0);
        }
        else {
            page_context = 5;
            focus_car = page_choice_3;
            show_driver_orders_panel();
        }
        return;
    default:
        if (cars[page_choice_3].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            title_j = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            text_6 = (int)text_buffer;
            show_message(main_window, text_6, title_j, 0);
        }
        else {
            if (active_control != -1) {
                if ((active_control & 1) != 0) {
                    *(char *)((active_control - 0xf >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e) = atoi((int)(page_text + active_control * 0x32));
                }
                else {
                    local_d8 = (active_control - 0xe >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e;
                    if (*(unsigned char *)(local_d8) == 0xff) {
                        if (active_control < 0x10 || *(unsigned char *)((active_control - 0x10 >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e) != 0xff) {
                            *(char *)(local_d8) = (active_control - 0xe >> 1) * 0xa + 0xa;
                            if (*(unsigned char *)((active_control - 0x10 >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e) > *(unsigned char *)(local_d8)) {
                                *(char *)(local_d8) = *(unsigned char *)((active_control - 0x10 >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e) + 1;
                            }
                            sprintf((int)(page_text + (active_control + 1) * 0x32), "%d", *(unsigned char *)(local_d8));
                            page_controls[active_control].pressed_picture = 0xc;
                            page_controls[active_control].picture = 0xd;
                            draw_control(active_control, 0);
                        }
                        else {
                            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                            title_k = (int)title_buffer;
                            LoadStringA(app_instance, 0x25ed, (int)text_buffer, 0xff);
                            text_7 = (int)text_buffer;
                            show_message(main_window, text_7, title_k, 0);
                        }
                    }
                    else {
                        if (active_control > 0x12 || *(unsigned char *)((active_control - 0xc >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e) == 0xff) {
                            *(char *)(local_d8) = 0xff;
                            page_controls[active_control].pressed_picture = 0xa;
                            page_controls[active_control].picture = 0xb;
                            draw_control(active_control, 0);
                        }
                    }
                }
            }
            sort_pit_laps(page_choice_1);
            for (car_5 = 0; car_5 < 4; car_5++) {
                sprintf((int)(page_text + ((car_5 * 2 + 0xf) * 5) * 0xa), "%d", cars[page_choice_3].pit_lap[car_5]);
                if (cars[page_choice_3].pit_lap[car_5] == 0xff) {
                    shade_control(car_5 * 2 + 0xf, 0);
                }
                else {
                    enable_control(car_5 * 2 + 0xf, 0);
                }
            }
            draw_empty_pit_laps(1);
            draw_laps_to_stop(1);
            return;
        }
    }
}
