// MATCH: exact
// Oracle function at virtual address 0x004a2340.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "car.h"

extern int unused_0;
extern char grid_slots;
extern short car_count;
extern short track_points;
extern short track_path;
extern char track_path_y;
extern char text_buffer;
extern int control_pictures;
extern int page_button_pictures;
extern int main_window;
extern int app_instance;
extern char page_background;
extern char DAT_00718a4c;
extern char DAT_00718a50;
extern char DAT_00718a54;
extern char DAT_00718a58;
extern char DAT_00718a5c;
extern char DAT_00718a60;
extern char DAT_00718a64;
extern char DAT_00718a68;
extern char DAT_00718a6c;
extern char DAT_00718a70;
int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_press_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
unsigned int point_beside_car(int car, int offset);
int draw_grid_editor_page(void);
int grid_editor_page_action(void);
int load_race_pictures(void);

void show_grid_editor_page(void)
{
    int this_count;
    int the_text1;
    int the_text3;
    int the_text5;
    int the_text4;
    unsigned int car_3;
    int the_text7;
    unsigned int result_2;
    int the_text2;
    int the_text6;

    car_3 = 0;
    control_pictures = page_button_pictures;
    load_race_pictures();
    page_background = 0;
    track_points = track_path * 2;
    LoadStringA(app_instance, 0x1c09, &text_buffer, 0xff);
    the_text1 = (int)&text_buffer;
    if (MessageBoxA(main_window, the_text1, &DAT_00718a4c, 4) == 6) {
        for (; (int)car_3 < 0x1a; car_3 = car_3 + 1) {
            cars[car_3].track_position = track_points - ((int)car_3 * 0xc + 2);
            cars[car_3].x =
                (&track_path)[cars[car_3].track_position] - 4;
            cars[car_3].y =
                *(short *)(&track_path_y + cars[car_3].track_position * 2) - 0xd;
            cars[car_3].heading = 4;
            if ((car_3 & 1) != 0) {
                cars[car_3].lane_offset = 4;
                cars[car_3].lane_target = 4;
            }
            else {
                cars[car_3].lane_offset = 0xfffc;
                cars[car_3].lane_target = 0xfffc;
            }
            result_2 = point_beside_car(car_3, (int)cars[car_3].lane_target);
            cars[car_3].x = ((unsigned short *)&result_2)[0];
            cars[car_3].y = ((unsigned short *)&result_2)[1];
        }
    }
    else {
        this_count = 0;
        for (; (int)car_3 < (int)car_count; car_3 = car_3 + 1) {
            cars[car_3].track_position =
                *(unsigned short *)(&grid_slots + this_count * 2);
            this_count = this_count + 1;
            cars[car_3].x =
                *(unsigned short *)(&grid_slots + this_count * 2);
            this_count = this_count + 1;
            cars[car_3].y =
                *(unsigned short *)(&grid_slots + this_count * 2);
            this_count = this_count + 1;
            cars[car_3].heading =
                *(unsigned short *)(&grid_slots + this_count * 2);
            this_count = this_count + 1;
            cars[car_3].lane_target =
                *(unsigned short *)(&grid_slots + this_count * 2);
            this_count = this_count + 1;
            cars[car_3].lane_offset =
                cars[car_3].lane_target;
        }
        this_count = 0x82;
        for (; (int)car_3 < 3; car_3 = car_3 + 1) {
            cars[car_3].track_position =
                *(unsigned short *)(&grid_slots + this_count * 2);
            this_count = this_count + 1;
            cars[car_3].x =
                *(unsigned short *)(&grid_slots + this_count * 2);
            this_count = this_count + 1;
            cars[car_3].y =
                *(unsigned short *)(&grid_slots + this_count * 2);
            this_count = this_count + 1;
            cars[car_3].heading =
                *(unsigned short *)(&grid_slots + this_count * 2);
            this_count = this_count + 1;
            cars[car_3].lane_target =
                *(unsigned short *)(&grid_slots + this_count * 2);
            this_count = this_count + 1;
            cars[car_3].lane_offset =
                cars[car_3].lane_target;
        }
    }
    car_count = 0x27;
    open_page(draw_grid_editor_page, grid_editor_page_action, no_key_action);
    add_control(3, &DAT_00718a50, 0x1ce, 0x18e, 0, 0x70, 0, 5, 0);
    add_control(4, &DAT_00718a54, 400, 0x5a, 2, 0x4025, 3, 0, 0x10);
    add_control(5, &DAT_00718a58, 0x1ae, 0x5a, 2, 0x4027, 3, 0, 8);
    add_control(6, &DAT_00718a5c, 500, 0x5a, 2, 0x4026, 3, 0, 0x10);
    add_control(7, &DAT_00718a60, 0x212, 0x5a, 2, 0x4028, 3, 0, 8);
    LoadStringA(app_instance, 0x1174, &text_buffer, 0xff);
    the_text2 = (int)&text_buffer;
    add_control(8, the_text2, 0xdc, 0x36, 2, 0x6c, 1, 0, 0);
    LoadStringA(app_instance, 0x1175, &text_buffer, 0xff);
    the_text3 = (int)&text_buffer;
    add_control(9, the_text3, 0x122, 0x36, 2, 0x73, 1, 0, 0);
    LoadStringA(app_instance, 0x1174, &text_buffer, 0xff);
    the_text4 = (int)&text_buffer;
    add_control(0x12, the_text4, 0xdc, 0xe, 2, 0x6c, 1, 0, 0);
    LoadStringA(app_instance, 0x1175, &text_buffer, 0xff);
    the_text5 = (int)&text_buffer;
    add_control(0x13, the_text5, 0x122, 0xe, 2, 0x73, 1, 0, 0);
    LoadStringA(app_instance, 0x1c0a, &text_buffer, 0xff);
    the_text6 = (int)&text_buffer;
    add_control(10, the_text6, 0x3c, 0x37, 2, 0x72, 3, 0, 0);
    LoadStringA(app_instance, 0x1c0b, &text_buffer, 0xff);
    the_text7 = (int)&text_buffer;
    add_control(0xb, the_text7, 0x168, 0xf, 2, 0x70, 3, 0, 0);
    add_press_hotspot(999, 0, 0, 6, 4);
    add_control(0xf, &DAT_00718a64, 500, 0x3c, 2, 0x2d, 3, 0, 0x10);
    add_control(0x10, &DAT_00718a68, 0x212, 0x3c, 2, 0x3d, 3, 0, 8);
    add_control(0x19, &DAT_00718a6c, 400, 0x3c, 2, 0x71, 3, 0, 0x10);
    add_control(0x1a, &DAT_00718a70, 0x1ae, 0x3c, 2, 0x77, 3, 0, 8);
    add_press_hotspot(0xc, 0, 0, 0x280, 0x1e0);
    show_page(0);
}
