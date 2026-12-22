// MATCH: exact
// Oracle function at virtual address 0x004a2340.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "car.h"

extern int unused_0;
extern int DAT_00638ba8;
extern char grid_slots;
extern short car_count;
extern short track_points;
extern short track_path;
extern char DAT_00678a02;
extern char text_buffer;
extern int control_pictures;
extern int page_button_pictures;
extern int main_window;
extern int app_instance;
extern char DAT_00715080;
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
int FUN_0044e980(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
unsigned int FUN_004a1b80(int car, int offset);
int draw_grid_editor_page(void);
int grid_editor_page_action(void);
int FUN_00518b90(void);

void show_grid_editor_page(void)
{
    struct {
        int text7;
        int text6;
        int text5;
        int text4;
        int text3;
        int text2;
        int text1;
        unsigned int car;
        unsigned int result;
        int count;
    } s;

    s.car = 0;
    control_pictures = page_button_pictures;
    FUN_00518b90();
    DAT_00715080 = 0;
    track_points = track_path * 2;
    LoadStringA(app_instance, 0x1c09, &text_buffer, 0xff);
    s.text1 = (int)&text_buffer;
    if (MessageBoxA(main_window, s.text1, &DAT_00718a4c, 4) == 6) {
        for (; (int)s.car < 0x1a; s.car = s.car + 1) {
            cars[s.car].track_position = track_points - ((int)s.car * 0xc + 2);
            cars[s.car].x =
                (&track_path)[cars[s.car].track_position] - 4;
            cars[s.car].y =
                *(short *)(&DAT_00678a02 + cars[s.car].track_position * 2) - 0xd;
            cars[s.car].heading = 4;
            if ((s.car & 1) != 0) {
                cars[s.car].lane_offset = 4;
                cars[s.car].lane_target = 4;
            }
            else {
                cars[s.car].lane_offset = 0xfffc;
                cars[s.car].lane_target = 0xfffc;
            }
            s.result = FUN_004a1b80(s.car, (int)cars[s.car].lane_target);
            cars[s.car].x = ((unsigned short *)&s.result)[0];
            cars[s.car].y = ((unsigned short *)&s.result)[1];
        }
    }
    else {
        s.count = 0;
        for (; (int)s.car < (int)car_count; s.car = s.car + 1) {
            cars[s.car].track_position =
                *(unsigned short *)(&grid_slots + s.count * 2);
            s.count = s.count + 1;
            cars[s.car].x =
                *(unsigned short *)(&grid_slots + s.count * 2);
            s.count = s.count + 1;
            cars[s.car].y =
                *(unsigned short *)(&grid_slots + s.count * 2);
            s.count = s.count + 1;
            cars[s.car].heading =
                *(unsigned short *)(&grid_slots + s.count * 2);
            s.count = s.count + 1;
            cars[s.car].lane_target =
                *(unsigned short *)(&grid_slots + s.count * 2);
            s.count = s.count + 1;
            cars[s.car].lane_offset =
                cars[s.car].lane_target;
        }
        s.count = 0x82;
        for (; (int)s.car < 3; s.car = s.car + 1) {
            cars[s.car].track_position =
                *(unsigned short *)(&grid_slots + s.count * 2);
            s.count = s.count + 1;
            cars[s.car].x =
                *(unsigned short *)(&grid_slots + s.count * 2);
            s.count = s.count + 1;
            cars[s.car].y =
                *(unsigned short *)(&grid_slots + s.count * 2);
            s.count = s.count + 1;
            cars[s.car].heading =
                *(unsigned short *)(&grid_slots + s.count * 2);
            s.count = s.count + 1;
            cars[s.car].lane_target =
                *(unsigned short *)(&grid_slots + s.count * 2);
            s.count = s.count + 1;
            cars[s.car].lane_offset =
                cars[s.car].lane_target;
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
    s.text2 = (int)&text_buffer;
    add_control(8, s.text2, 0xdc, 0x36, 2, 0x6c, 1, 0, 0);
    LoadStringA(app_instance, 0x1175, &text_buffer, 0xff);
    s.text3 = (int)&text_buffer;
    add_control(9, s.text3, 0x122, 0x36, 2, 0x73, 1, 0, 0);
    LoadStringA(app_instance, 0x1174, &text_buffer, 0xff);
    s.text4 = (int)&text_buffer;
    add_control(0x12, s.text4, 0xdc, 0xe, 2, 0x6c, 1, 0, 0);
    LoadStringA(app_instance, 0x1175, &text_buffer, 0xff);
    s.text5 = (int)&text_buffer;
    add_control(0x13, s.text5, 0x122, 0xe, 2, 0x73, 1, 0, 0);
    LoadStringA(app_instance, 0x1c0a, &text_buffer, 0xff);
    s.text6 = (int)&text_buffer;
    add_control(10, s.text6, 0x3c, 0x37, 2, 0x72, 3, 0, 0);
    LoadStringA(app_instance, 0x1c0b, &text_buffer, 0xff);
    s.text7 = (int)&text_buffer;
    add_control(0xb, s.text7, 0x168, 0xf, 2, 0x70, 3, 0, 0);
    FUN_0044e980(999, 0, 0, 6, 4);
    add_control(0xf, &DAT_00718a64, 500, 0x3c, 2, 0x2d, 3, 0, 0x10);
    add_control(0x10, &DAT_00718a68, 0x212, 0x3c, 2, 0x3d, 3, 0, 8);
    add_control(0x19, &DAT_00718a6c, 400, 0x3c, 2, 0x71, 3, 0, 0x10);
    add_control(0x1a, &DAT_00718a70, 0x1ae, 0x3c, 2, 0x77, 3, 0, 8);
    FUN_0044e980(0xc, 0, 0, 0x280, 0x1e0);
    show_page(0);
}
