// MATCH: exact
// Oracle function at virtual address 0x004a2ce0.

#include "control.h"
#include "car.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern char grid_slots[];
extern short car_count;
extern short track_points;
extern char track_path[];
extern short focus_car;
extern char track_path_y[];
extern int mouse_x;
extern int mouse_y;
extern char ui_mode;
extern int panel_control;
extern int active_control;
extern int show_page();
extern int start_session();
extern int point_beside_car();
extern int save_or_load_grid();

void grid_editor_page_action(void)
{
    int control_value;
    int track_position_5;
    int unread_h;
    int car_2;
    char place_7[4];
    int unread_8;
    int local_c_g;
    int flag_a;
    int count;

    flag_a = 0;
    *(int *)place_7 = point_beside_car(focus_car, cars[focus_car].lane_offset);
    local_c_g = *(short *)place_7;
    unread_8 = *(short *)((place_7 + 2));
    if (ui_mode == 0xa) {
        control_value = panel_controls[panel_control].value;
    }
    else {
        control_value = page_controls[active_control].value;
    }
    switch (control_value) {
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
        for (car_2 = 0; car_2 < 3; car_2++) {
            *(short *)(grid_slots + count * 2) = cars[car_2].track_position;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car_2].x;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car_2].y;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car_2].heading;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car_2].lane_offset;
            count++;
        }
        count = 0;
        if (*(short *)(grid_slots + count * 2) != 0) {
            for (car_2 = 0; car_2 < 3; car_2++) {
                cars[car_2].track_position = *(short *)(grid_slots + count * 2);
                count++;
                cars[car_2].x = *(short *)(grid_slots + count * 2);
                count++;
                cars[car_2].y = *(short *)(grid_slots + count * 2);
                count++;
                cars[car_2].heading = *(short *)(grid_slots + count * 2);
                count++;
                cars[car_2].lane_offset = *(short *)(grid_slots + count * 2);
                count++;
            }
        }
        show_page(0);
        break;
    case 0xb:
        focus_car = 1;
        car_count = 3;
        count = 0;
        for (car_2 = 0; car_2 < 0x1a; car_2++) {
            *(short *)(grid_slots + count * 2) = cars[car_2].track_position;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car_2].x;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car_2].y;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car_2].heading;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car_2].lane_offset;
            count++;
        }
        count = 0x82;
        if (*(short *)(grid_slots + count * 2) != 0) {
            for (car_2 = 0; car_2 < 3; car_2++) {
                cars[car_2].track_position = *(short *)(grid_slots + count * 2);
                count++;
                cars[car_2].x = *(short *)(grid_slots + count * 2);
                count++;
                cars[car_2].y = *(short *)(grid_slots + count * 2);
                count++;
                cars[car_2].heading = *(short *)(grid_slots + count * 2);
                count++;
                cars[car_2].lane_offset = *(short *)(grid_slots + count * 2);
                count++;
            }
        }
        break;
    case 0xc:
        cars[focus_car].x = mouse_x - 4;
        cars[focus_car].y = mouse_y - 4;
        track_position_5 = 2;
        unread_h = 0x3e7;
        for (; track_points > track_position_5; track_position_5 += 2) {
            if (((short (*)[771])((int)&cars[0]))[focus_car][0] >= *(short *)(track_path + track_position_5 * 2) - 2 && *(short *)(track_path_y + track_position_5 * 2) - 2 <= cars[focus_car].y && ((short (*)[771])((int)&cars[0]))[focus_car][0] <= *(short *)(track_path + track_position_5 * 2) + 2 && cars[focus_car].y <= *(short *)(track_path_y + track_position_5 * 2) + 2) {
                cars[focus_car].track_position = track_position_5;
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
        for (car_2 = 0; car_2 < 3; car_2++) {
            *(short *)(grid_slots + count * 2) = cars[car_2].track_position;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car_2].x;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car_2].y;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car_2].heading;
            count++;
            *(short *)(grid_slots + count * 2) = cars[car_2].lane_offset;
            count++;
        }
        save_or_load_grid(4);
        break;
    }
    if (flag_a != 0) {
        cars[focus_car].x = *(short *)(track_path + cars[focus_car].track_position * 2);
        cars[focus_car].y = *(short *)(track_path_y + cars[focus_car].track_position * 2);
        *(int *)place_7 = point_beside_car(focus_car, cars[focus_car].lane_offset);
        cars[focus_car].x = *(short *)place_7;
        cars[focus_car].y = *(short *)((place_7 + 2));
    }
    show_page(0);
}
