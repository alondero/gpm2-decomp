// MATCH: exact
// Oracle function at virtual address 0x00480d60.

#include "window.h"
#include "car.h"

extern char draw_race_page[];
extern short focus_car;
extern unsigned short view_follows_focus;
extern short view_car;
extern unsigned char race_speed;
extern unsigned char session_type;
extern int page_draw;
extern int pressed_key;
extern int current_window;
extern int update_race_panel();
extern int refresh_helicopter_title();
extern int draw_helicopter_view();
extern int send_packet();
extern int car_is_running();

void race_page_key(void)
{
    int car_2;
    int other_car_7;
    int this_car;
    struct {
        int this_data;
        int local_1;
        int local_18;
    } the_packet;
    struct {
        int data_2;
        int local_9;
        int local_13;
    } packet_2;

    if (page_draw == (int)draw_race_page && current_window == 0) {
        switch (pressed_key) {
        case 0x25:
            race_speed = race_speed - 8 > 8 ? race_speed - 8 : 8;
            update_race_panel(0x20, 1);
            packet_2.data_2 = 0;
            packet_2.local_9 = 0x6d;
            packet_2.local_13 = race_speed;
            send_packet(0x33, 0, 0xfe, 0, (int)&packet_2.data_2, 0xc);
            break;
        case 0x27:
            race_speed = race_speed + 8 < 0x38 ? race_speed + 8 : 0x38;
            update_race_panel(0x20, 1);
            the_packet.this_data = 0;
            the_packet.local_1 = 0x6d;
            the_packet.local_18 = race_speed;
            send_packet(0x33, 0, 0xfe, 0, (int)&the_packet.this_data, 0xc);
            break;
        }
    }
    else {
        if (windows[current_window].kind == 1) {
            switch (pressed_key) {
            case 0x27:
                if (view_follows_focus != 0) {
                    view_car = focus_car;
                }
                view_follows_focus = 0;
                other_car_7 = view_car;
                car_2 = other_car_7;
                do {
                    other_car_7++;
                    if (other_car_7 >= 0x27) {
                        other_car_7 = 0;
                    }
                    if (cars[other_car_7].status == session_type && car_is_running(other_car_7) != 0) {
                        goto LAB_00480f46;
                    }
                } while (other_car_7 != car_2);
            LAB_00480f46:
                ;
                view_car = other_car_7;
                refresh_helicopter_title();
                draw_helicopter_view();
                break;
            case 0x25:
                if (view_follows_focus != 0) {
                    view_car = focus_car;
                }
                view_follows_focus = 0;
                other_car_7 = view_car;
                car_2 = other_car_7;
                do {
                    this_car = other_car_7;
                    other_car_7--;
                    if (this_car <= 0) {
                        other_car_7 = 0x26;
                    }
                    if (cars[other_car_7].status == session_type && car_is_running(other_car_7) != 0) {
                        goto LAB_00481003;
                    }
                } while (other_car_7 != car_2);
            LAB_00481003:
                ;
                view_car = other_car_7;
                refresh_helicopter_title();
                draw_helicopter_view();
                break;
            }
            pressed_key = 0;
        }
    }
}
