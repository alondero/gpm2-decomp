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
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e980(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int show_page(unsigned int param_1);
unsigned int FUN_004a1b80(int param_1, int param_2);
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
        unsigned int local_10;
        unsigned int result;
        int local_8;
    } s;

    s.local_10 = 0;
    control_pictures = page_button_pictures;
    FUN_00518b90();
    DAT_00715080 = 0;
    track_points = track_path * 2;
    LoadStringA(app_instance, 0x1c09, &text_buffer, 0xff);
    s.text1 = (int)&text_buffer;
    if (MessageBoxA(main_window, s.text1, &DAT_00718a4c, 4) == 6) {
        for (; (int)s.local_10 < 0x1a; s.local_10 = s.local_10 + 1) {
            cars[s.local_10].track_position = track_points - ((int)s.local_10 * 0xc + 2);
            cars[s.local_10].x =
                (&track_path)[cars[s.local_10].track_position] - 4;
            cars[s.local_10].y =
                *(short *)(&DAT_00678a02 + cars[s.local_10].track_position * 2) - 0xd;
            cars[s.local_10].heading = 4;
            if ((s.local_10 & 1) != 0) {
                cars[s.local_10].lane_offset = 4;
                cars[s.local_10].lane_target = 4;
            }
            else {
                cars[s.local_10].lane_offset = 0xfffc;
                cars[s.local_10].lane_target = 0xfffc;
            }
            s.result = FUN_004a1b80(s.local_10, (int)cars[s.local_10].lane_target);
            cars[s.local_10].x = ((unsigned short *)&s.result)[0];
            cars[s.local_10].y = ((unsigned short *)&s.result)[1];
        }
    }
    else {
        s.local_8 = 0;
        for (; (int)s.local_10 < (int)car_count; s.local_10 = s.local_10 + 1) {
            cars[s.local_10].track_position =
                *(unsigned short *)(&grid_slots + s.local_8 * 2);
            s.local_8 = s.local_8 + 1;
            cars[s.local_10].x =
                *(unsigned short *)(&grid_slots + s.local_8 * 2);
            s.local_8 = s.local_8 + 1;
            cars[s.local_10].y =
                *(unsigned short *)(&grid_slots + s.local_8 * 2);
            s.local_8 = s.local_8 + 1;
            cars[s.local_10].heading =
                *(unsigned short *)(&grid_slots + s.local_8 * 2);
            s.local_8 = s.local_8 + 1;
            cars[s.local_10].lane_target =
                *(unsigned short *)(&grid_slots + s.local_8 * 2);
            s.local_8 = s.local_8 + 1;
            cars[s.local_10].lane_offset =
                cars[s.local_10].lane_target;
        }
        s.local_8 = 0x82;
        for (; (int)s.local_10 < 3; s.local_10 = s.local_10 + 1) {
            cars[s.local_10].track_position =
                *(unsigned short *)(&grid_slots + s.local_8 * 2);
            s.local_8 = s.local_8 + 1;
            cars[s.local_10].x =
                *(unsigned short *)(&grid_slots + s.local_8 * 2);
            s.local_8 = s.local_8 + 1;
            cars[s.local_10].y =
                *(unsigned short *)(&grid_slots + s.local_8 * 2);
            s.local_8 = s.local_8 + 1;
            cars[s.local_10].heading =
                *(unsigned short *)(&grid_slots + s.local_8 * 2);
            s.local_8 = s.local_8 + 1;
            cars[s.local_10].lane_target =
                *(unsigned short *)(&grid_slots + s.local_8 * 2);
            s.local_8 = s.local_8 + 1;
            cars[s.local_10].lane_offset =
                cars[s.local_10].lane_target;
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
