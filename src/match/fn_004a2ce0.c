// MATCH: exact
// Oracle function at virtual address 0x004a2ce0.

#include "place.h"
#include "control.h"
#include "car.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern short track_points;
extern int show_page();
extern short focus_car;
extern int start_session();
extern int panel_control;
extern char ui_mode;
extern int mouse_y;
extern char track_path_y[];
extern int active_control;
extern char track_path[];
extern short car_count;
extern char grid_slots[];
extern int mouse_x;
extern struct map_point point_beside_car();
extern int save_or_load_grid();

void grid_editor_page_action(void)
{
    int flag_a;
    int unread_9;
    int car;
    int track_position_2;
    int unread;
    struct map_point place;
    int count;
    int place_x;

    flag_a = 0;
    place = point_beside_car(focus_car, cars[focus_car].lane_offset);
    place_x = place.x;
    unread_9 = place.y;
    switch (chosen_value()) {
    case 3:
        start_session(4);
        break;
    case 4:
        if (focus_car > 0) {
            focus_car = focus_car - 1;
        }
        else {
            focus_car = car_count - 1;
        }
        break;
    case 5:
        if (car_count - 1 <= focus_car) {
            focus_car = 0;
        }
        else {
            focus_car = focus_car + 1;
        }
        break;
    case 6:
        if (cars[focus_car].heading > 0) {
            cars[focus_car].heading = cars[focus_car].heading - 1;
        }
        else {
            cars[focus_car].heading = 0xf;
        }
        break;
    case 7:
        if (cars[focus_car].heading >= 0xf) {
            cars[focus_car].heading = 0;
        }
        else {
            cars[focus_car].heading = cars[focus_car].heading + 1;
        }
        break;
    case 0xa:
        car_count = 0x1a;
        count = 0x82;
        for (car = 0; car < 3; car++) {
            *(short *)(grid_slots + count * 2) = cars[car].track_position;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car].x;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car].y;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car].heading;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car].lane_offset;
            count++;
        }
        count = 0;
        if (*(short *)(grid_slots + count * 2) != 0) {
            for (car = 0; car < 3; car++) {
                cars[car].track_position = *(short *)(grid_slots + count * 2);
                count++;
                cars[car].x = *(short *)(grid_slots + count * 2);
                count++;
                cars[car].y = *(short *)(grid_slots + count * 2);
                count++;
                cars[car].heading = *(short *)(grid_slots + count * 2);
                count++;
                cars[car].lane_offset = *(short *)(grid_slots + count * 2);
                count++;
            }
        }
        show_page(0);
        break;
    case 0xb:
        focus_car = 1;
        car_count = 3;
        count = 0;
        for (car = 0; car < 0x1a; car++) {
            *(short *)(grid_slots + count * 2) = cars[car].track_position;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car].x;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car].y;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car].heading;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car].lane_offset;
            count++;
        }
        count = 0x82;
        if (*(short *)(grid_slots + count * 2) != 0) {
            for (car = 0; car < 3; car++) {
                cars[car].track_position = *(short *)(grid_slots + count * 2);
                count++;
                cars[car].x = *(short *)(grid_slots + count * 2);
                count++;
                cars[car].y = *(short *)(grid_slots + count * 2);
                count++;
                cars[car].heading = *(short *)(grid_slots + count * 2);
                count++;
                cars[car].lane_offset = *(short *)(grid_slots + count * 2);
                count++;
            }
        }
        break;
    case 0xc:
        cars[focus_car].x = mouse_x - 4;
        cars[focus_car].y = mouse_y - 4;
        track_position_2 = 2;
        unread = 0x3e7;
        for (; track_points > track_position_2; track_position_2 += 2) {
            if (*(short *)(track_path + track_position_2 * 2) - 2 <= cars[focus_car].x && cars[focus_car].y >= *(short *)(track_path_y + track_position_2 * 2) - 2 && cars[focus_car].x <= *(short *)(track_path + track_position_2 * 2) + 2 && *(short *)(track_path_y + track_position_2 * 2) + 2 >= cars[focus_car].y) {
                cars[focus_car].track_position = track_position_2;
                flag_a = 1;
                break;
            }
        }
        if (flag_a == 0) {
            show_page(0);
            return;
        }
        break;
    case 0xf:
        cars[focus_car].lane_offset--;
        flag_a = 1;
        break;
    case 0x10:
        cars[focus_car].lane_offset++;
        flag_a = 1;
        break;
    case 0x19:
        cars[focus_car].track_position = cars[focus_car].track_position - 4;
    case 0x1a:
        cars[focus_car].track_position = cars[focus_car].track_position + 2;
        cars[focus_car].x = *(short *)(track_path + cars[focus_car].track_position * 2);
        cars[focus_car].y = *(short *)(track_path_y + cars[focus_car].track_position * 2);
        flag_a = 1;
        break;
    case 8:
        save_or_load_grid(1);
        break;
    case 9:
        save_or_load_grid(2);
        break;
    case 0x12:
        save_or_load_grid(3);
        break;
    case 0x13:
        count = 0x82;
        for (car = 0; car < 3; car++) {
            *(short *)(grid_slots + count * 2) = cars[car].track_position;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car].x;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car].y;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car].heading;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car].lane_offset;
            count++;
        }
        save_or_load_grid(4);
        break;
    }
    if (flag_a != 0) {
        cars[focus_car].x = *(short *)(track_path + cars[focus_car].track_position * 2);
        cars[focus_car].y = *(short *)(track_path_y + cars[focus_car].track_position * 2);
        place = point_beside_car(focus_car, cars[focus_car].lane_offset);
        cars[focus_car].x = place.x;
        cars[focus_car].y = place.y;
    }
    show_page(0);
}
