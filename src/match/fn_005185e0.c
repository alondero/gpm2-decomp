// MATCH: exact
// Oracle function at virtual address 0x005185e0.

#include "result.h"
#include "car.h"

extern short DAT_00651b78;
extern char DAT_0066d110[];
extern short car_count;
extern short DAT_0066d26c;
extern short DAT_0066d408;
extern unsigned char session_type;
extern int page_choice_1;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int load_backdrop();
extern int FUN_0050b630();
extern int car_number();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_pit_board_panel(void)
{
#pragma pack(push, 1)
    struct {
        int format;
        int format_2;
        int format_3;
        int format_4;
        int format_5;
        int format_6;
        int format_7;
        int car;
        int other_car;
        int minutes;
        int y;
        int car_3;
        int x;
        int local_d8;
        int fraction;
        int position;
        char text[200];
        int seconds;
    } _f;
#pragma pack(pop)

    _f.x = 0x80;
    _f.y = 0x15a;
    _f.local_d8 = 0x15a;
    _f.other_car = 0;
    _f.car = -1;
    _f.car_3 = -1;
    DAT_00651b78 = last_lap_times[page_choice_1].minutes;
    DAT_0066d26c = last_lap_times[page_choice_1].seconds;
    DAT_0066d408 = last_lap_times[page_choice_1].fraction;
    load_backdrop("pitboard.pcx", 0x34);
    text_colour = 0xb;
    FUN_0050b630((int)DAT_0066d110, _f.x, _f.y);
    LoadStringA(app_instance, 0x23bd, (int)text_buffer, 0xff);
    _f.format_7 = (int)text_buffer;
    sprintf((int)_f.text, _f.format_7, car_number(page_choice_1));
    _f.y += 0x19;
    FUN_0050b630((int)_f.text, _f.x, _f.y);
    if (session_type == 5) {
        _f.position = cars[page_choice_1].position + 1;
        LoadStringA(app_instance, 0x23be, (int)text_buffer, 0xff);
        _f.format_6 = (int)text_buffer;
        sprintf((int)_f.text, _f.format_6, _f.position);
        _f.y += 0x1b;
        FUN_0050b630((int)_f.text, _f.x, _f.y);
    }
    else {
        _f.y += 0x1b;
    }
    _f.minutes = last_lap_times[page_choice_1].minutes;
    _f.seconds = last_lap_times[page_choice_1].seconds;
    _f.fraction = last_lap_times[page_choice_1].fraction;
    LoadStringA(app_instance, 0x23bf, (int)text_buffer, 0xff);
    _f.format_5 = (int)text_buffer;
    sprintf((int)_f.text, _f.format_5, _f.minutes, _f.seconds, _f.fraction);
    _f.y += 0x1a;
    FUN_0050b630((int)_f.text, _f.x, _f.y);
    _f.position = cars[page_choice_1].position;
    for (_f.other_car = 0; (car_count + 0) > _f.other_car; _f.other_car++) {
        if (cars[_f.other_car].position == _f.position - 1) {
            _f.car = _f.other_car;
        }
        else {
            if (cars[_f.other_car].position == _f.position + 1) {
                _f.car_3 = _f.other_car;
            }
        }
    }
    _f.x = 0xd8;
    _f.y = 0x158;
    if (_f.car != -1 && session_type == 5) {
        LoadStringA(app_instance, 0x23c0, (int)text_buffer, 0xff);
        _f.format_4 = (int)text_buffer;
        sprintf((int)_f.text, _f.format_4, car_number(_f.car));
    }
    else {
        LoadStringA(app_instance, 0x23c2, (int)text_buffer, 0xff);
        _f.format_3 = (int)text_buffer;
        sprintf((int)_f.text, _f.format_3);
    }
    _f.y += 0x1b;
    FUN_0050b630((int)_f.text, _f.x, _f.y);
    if (_f.car_3 != -1 && session_type == 5) {
        LoadStringA(app_instance, 0x23c1, (int)text_buffer, 0xff);
        _f.format_2 = (int)text_buffer;
        sprintf((int)_f.text, _f.format_2, car_number(_f.car_3));
    }
    else {
        LoadStringA(app_instance, 0x23c3, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.text, _f.format);
    }
    _f.y += 0x1b;
    FUN_0050b630((int)_f.text, _f.x, _f.y);
}
