// MATCH: exact
// Oracle function at virtual address 0x004a9420.

#include "result.h"
#include "control.h"
#include "car.h"
#include "team.h"

extern char weather_now;
extern unsigned char session_type;
extern char DAT_0067db30[];
extern char team_names[];
extern char DAT_006b1cb2[];
extern short qualifying_count;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int icon_bar_pictures;
extern char DAT_00718c50[];
extern char DAT_00718c60[];
extern char DAT_00718c70[];
extern char DAT_00718c74[];
extern int draw_text();
extern int text_width();
extern int driver_name();
extern int draw_picture();
extern int FUN_004a9060();
extern int draw_qualifying_times_page();
extern int slowest_allowed_time();
extern int time_is_longer();
extern int car_is_running();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcpy();
struct block_26 { char bytes[26]; };

void draw_session_times_page(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int format;
        int format_2;
        int local_234;
        int local_230;
        int local_22c;
        char result[28];
        int grid_slot;
        int y;
        int x;
        char local_200[8];
        short other_minutes;
        short other_seconds;
        short other_fraction;
        char pad_1[22];
        char local_1dc[208];
        int local_10c;
        char text_2[252];
        int car;
        int count;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.grid_slot = 0;
    _f.local_10c = (int)_f.local_1dc;
    _f.local_4 = 1;
    FUN_004a9060();
    if (qualifying_count != 0) {
        *(struct block_26 *)_f.local_200 = *(struct block_26 *)(slowest_allowed_time((int)_f.result));
    }
    page_controls[1].value = 0;
    draw_qualifying_times_page();
    for (_f.grid_slot = 0; _f.grid_slot < 0x1a; _f.grid_slot++) {
        for (_f.car = 0; _f.car < 0x27; _f.car++) {
            *(int *)(DAT_0067db30 + _f.car * 4) = 0;
        }
    }
    _f.count = 0;
    for (_f.grid_slot = 0; _f.grid_slot < 0x1a; _f.grid_slot++) {
        if (_f.count >= 0xd) {
            _f.x = 0x144;
        }
        else {
            _f.x = 7;
        }
        if (_f.count >= 0xd) {
            _f.local_22c = _f.count - 0xd << 4;
        }
        else {
            _f.local_22c = _f.count << 4;
        }
        _f.y = _f.local_22c + 0x98;
        for (_f.car = 0; _f.car < 0x27; _f.car++) {
            if (cars[_f.car].grid_slot == _f.grid_slot && *(int *)(DAT_0067db30 + _f.car * 4) == 0) {
                if (cars[_f.car].status == 2 || cars[_f.car].status == 0x16) {
                    _f.local_230 = 1;
                }
                else {
                    _f.local_230 = 0;
                }
                if (_f.local_230 != 0) {
                    *(int *)(DAT_0067db30 + _f.car * 4) = 1;
                    break;
                }
            }
        }
        if (_f.car >= 0x27) {
            for (_f.car = 0; _f.car < 0x27; _f.car++) {
                if (*(int *)(DAT_0067db30 + _f.car * 4) == 0 && car_is_running(_f.car) != 0 && cars[_f.car].status < 8) {
                    *(int *)(DAT_0067db30 + _f.car * 4) = 1;
                    break;
                }
            }
        }
        if (_f.car < 0x27) {
            if (_f.count >= 0xd) {
                _f.x = 0x144;
            }
            else {
                _f.x = 7;
            }
            if (_f.count >= 0xd) {
                _f.local_234 = _f.count - 0xd << 4;
            }
            else {
                _f.local_234 = _f.count << 4;
            }
            _f.y = _f.local_234 + 0x98;
            text_colour = 0xb;
            if (cars[_f.car].qualifying_minutes != 0x270f) {
                if (time_is_longer(0, qualifying_times[_f.grid_slot].minutes, qualifying_times[_f.grid_slot].seconds, qualifying_times[_f.grid_slot].fraction, 0, _f.other_minutes, _f.other_seconds, _f.other_fraction) != 0) {
                    *(short *)(DAT_006b1cb2 + _f.grid_slot * 0x1a) = 2;
                    text_colour = 0x64;
                }
                else {
                    *(short *)(DAT_006b1cb2 + _f.grid_slot * 0x1a) = 1;
                }
            }
            if (text_colour == 0xb) {
                if (teams[cars[_f.car].team].control == 1) {
                    text_colour = 0xdc;
                }
                else {
                    text_colour = 0xb;
                }
            }
            if (cars[_f.car].qualifying_minutes != 0x270f) {
                sprintf((int)_f.text_2, "%.2d.", _f.grid_slot + 1);
            }
            else {
                strcpy((int)_f.text_2, (int)DAT_00718c50);
            }
            draw_text((int)_f.text_2, _f.x, _f.y, 0);
            draw_text(driver_name(cars[_f.car].driver), _f.x + 0x16, _f.y, 0);
            draw_text((int)(team_names + teams[cars[_f.car].team].name * 0x14), _f.x + 0x8a, _f.y, 0);
            if (cars[_f.car].qualifying_minutes == 0x270f) {
                if (cars[_f.car].best_lap_is_new == 1) {
                    LoadStringA(app_instance, 0x1c87, (int)text_buffer, 0xff);
                    _f.format_2 = (int)text_buffer;
                    sprintf((int)_f.text_2, _f.format_2);
                }
                else {
                    strcpy((int)_f.text_2, "--------");
                }
            }
            else {
                sprintf((int)_f.text_2, (int)DAT_00718c60, qualifying_times[_f.grid_slot].minutes, qualifying_times[_f.grid_slot].seconds, qualifying_times[_f.grid_slot].fraction);
                if (text_colour == 0x64) {
                    page_controls[1].value = 1;
                }
            }
            draw_text((int)_f.text_2, _f.x + 0xe0, _f.y, 0);
            if (session_type == 5) {
                if (cars[_f.car].qualifying_minutes != 0x270f) {
                    if (cars[_f.car].best_lap_number < 1 || cars[_f.car].best_lap_number > 0xb) {
                        cars[_f.car].best_lap_number = rand() * 2 / 0x7fff + 3;
                    }
                    sprintf((int)_f.text_2, (int)DAT_00718c70, cars[_f.car].best_lap_number);
                    *(char *)(_f.local_10c + 2) = cars[_f.car].best_lap_number;
                }
                else {
                    sprintf((int)_f.text_2, (int)DAT_00718c74);
                }
                draw_text((int)_f.text_2, _f.x + 0x128 - text_width((int)_f.text_2, 0), _f.y, 0);
            }
            _f.count++;
            _f.local_10c += 8;
            _f.local_4++;
        }
    }
    if (qualifying_count != 0) {
        LoadStringA(app_instance, 0x2670, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format, _f.other_minutes, _f.other_seconds, _f.other_fraction);
        text_colour = 0xdc;
        draw_text((int)_f.text_2, 8, 0x178, 0);
    }
    text_colour = 0xdc;
    draw_picture(weather_now + 0x4e, 0x140, 0x176, 0x14, 0x14, icon_bar_pictures);
    LoadStringA(app_instance, weather_now + 0x267b, (int)text_buffer, 0xff);
    _f.text = (int)text_buffer;
    draw_text(_f.text, 0x159, 0x178, 0);
}
