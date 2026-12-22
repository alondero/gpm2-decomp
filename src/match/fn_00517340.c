// MATCH: exact
// Oracle function at virtual address 0x00517340.

#include "car.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern char DAT_005181a0[];
extern char DAT_0054df40[];
extern int DAT_00647488;
extern unsigned char DAT_006510d0;
extern char DAT_0066dea0[];
extern char DAT_0066dea4[];
extern char DAT_0066dea8[];
extern int window_dc;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int memory_dc;
extern char DAT_0071bfec[];
extern char DAT_0071c08c[];
extern int draw_centred_text();
extern int driver_name();
extern int fill_area();
extern int play_commentary();
extern int play_movie();
extern int FUN_00520e50();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
extern int sprintf();
extern int strcmp();
extern int strcpy();

int FUN_00517340(void)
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
        char text[300];
        int car;
        int team;
        int other_car;
        int i;
        int other_team;
        char text_2[200];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.team = -1;
    _f.other_team = -1;
    _f.local_4 = 0;
    do {
        _f.local_4 = 0;
        DAT_006510d0 = *(char *)(DAT_0066dea0 + (DAT_00647488 << 4));
        _f.car = *(int *)(DAT_0066dea4 + (DAT_00647488 << 4));
        _f.other_car = *(int *)(DAT_0066dea8 + (DAT_00647488 << 4));
        for (_f.i = 0; (DAT_00647488 + 0) > _f.i; _f.i++) {
            if (*(int *)(DAT_0066dea0 + (_f.i << 4)) == DAT_006510d0 && *(int *)(DAT_0066dea4 + (_f.i << 4)) == _f.car && *(int *)(DAT_0066dea8 + (_f.i << 4)) == _f.other_car) {
                _f.local_4 = 1;
            }
        }
        if (_f.local_4 != 0) {
            DAT_00647488++;
            if (FUN_00520e50() <= DAT_00647488) {
                return 0;
            }
        }
    } while (_f.local_4 == 1);
    if (_f.other_car != -1) {
        _f.other_team = cars[_f.other_car].team;
    }
    if (_f.car != -1) {
        _f.team = cars[_f.car].team;
    }
    if (FUN_00520e50() <= DAT_00647488) {
        return 0;
    }
    if (DAT_006510d0 == 3) {
        DAT_006510d0 = 1;
    }
    switch (DAT_006510d0) {
    case 1:
    case 3:
        sprintf((int)_f.text_2, "flis\\%c%cpal.fli", teams[_f.team].livery + 0x41, teams[_f.other_team].livery + 0x41);
        break;
    case 0xa:
        sprintf((int)_f.text_2, (int)DAT_0071bfec, teams[_f.team].livery + 0x41, teams[_f.other_team].livery + 0x41);
        break;
    case 7:
        sprintf((int)_f.text_2, "flis\\pits%cpal.fli", teams[_f.team].livery + 0x41);
        break;
    case 8:
        sprintf((int)_f.text_2, "flis\\tens%cpal.fli", teams[_f.team].livery + 0x41);
        break;
    case 9:
        sprintf((int)_f.text_2, "flis\\cheq%cpal.fli", teams[_f.team].livery + 0x41);
        break;
    case 2:
        sprintf((int)_f.text_2, "flis\\spin%cpal.fli", teams[_f.team].livery + 0x41);
        break;
    case 4:
        sprintf((int)_f.text_2, "flis\\engb%cpal.fli", teams[_f.team].livery + 0x41);
        break;
    case 6:
        sprintf((int)_f.text_2, "flis\\crsh%cpal.fli", teams[_f.team].livery + 0x41);
        break;
    case 5:
        sprintf((int)_f.text_2, "flis\\tyre%cpal.fli", teams[_f.team].livery + 0x41);
        break;
    }
    if (strcmp((int)_f.text_2, (int)DAT_0054df40) == 0) {
        return 0;
    }
    if (play_movie((int)_f.text_2, (int)DAT_0071c08c, 0xa, 0x9b, 0x53, 0, (int)DAT_005181a0) == 0) {
        return 0;
    }
    else {
        strcpy((int)DAT_0054df40, (int)_f.text_2);
        switch (DAT_006510d0) {
        case 6:
            LoadStringA(app_instance, 0x2420, (int)text_buffer, 0xff);
            _f.format_7 = (int)text_buffer;
            sprintf((int)_f.text, _f.format_7, driver_name(cars[_f.car].driver), driver_name(cars[_f.other_car].driver));
            break;
        case 1:
            LoadStringA(app_instance, 0x241e, (int)text_buffer, 0xff);
            _f.format_6 = (int)text_buffer;
            sprintf((int)_f.text, _f.format_6, driver_name(cars[_f.other_car].driver));
            break;
        case 0xa:
            LoadStringA(app_instance, 0x2424, (int)text_buffer, 0xff);
            _f.format_5 = (int)text_buffer;
            sprintf((int)_f.text, _f.format_5, driver_name(cars[_f.car].driver));
            break;
        case 7:
            LoadStringA(app_instance, 0x2421, (int)text_buffer, 0xff);
            _f.format_4 = (int)text_buffer;
            sprintf((int)_f.text, _f.format_4, driver_name(cars[_f.car].driver));
            break;
        case 8:
            LoadStringA(app_instance, 0x2422, (int)text_buffer, 0xff);
            _f.format_3 = (int)text_buffer;
            sprintf((int)_f.text, _f.format_3, driver_name(cars[_f.car].driver));
            break;
        case 9:
            LoadStringA(app_instance, 0x2423, (int)text_buffer, 0xff);
            _f.format_2 = (int)text_buffer;
            sprintf((int)_f.text, _f.format_2, driver_name(cars[_f.car].driver));
            break;
        default:
            LoadStringA(app_instance, 0x241f, (int)text_buffer, 0xff);
            _f.format = (int)text_buffer;
            sprintf((int)_f.text, _f.format, driver_name(cars[_f.car].driver));
            break;
        }
        text_colour = 0xb;
        fill_area(0x9e, 0x15e, 0x13b, 0x10, 0xe);
        draw_centred_text((int)_f.text, 0x140, 0x160, 0);
        WinGBitBlt(window_dc, 0x7d, 0x15e, 0x17f, 0x14, memory_dc, 0x7d, 0x15e);
        switch (DAT_006510d0) {
        case 6:
            play_commentary(0x3c, 1, 1, (char)drivers[cars[_f.car].driver].id, (char)drivers[cars[_f.other_car].driver].id, 0, 0);
            break;
        case 1:
            play_commentary(0x37, 1, 1, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
            break;
        case 0xa:
            play_commentary(0x38, 1, 1, (char)drivers[cars[_f.car].driver].id, 0, 0, 0);
            break;
        case 7:
            play_commentary(0x34, 1, 1, (char)drivers[cars[_f.car].driver].id, teams[cars[_f.car].team].name, 0, 0);
            break;
        case 8:
            play_commentary(0x35, 1, 1, (char)drivers[cars[_f.car].driver].id, teams[cars[_f.car].team].name, 0, 0);
            break;
        case 9:
            play_commentary(0x36, 1, 1, (char)drivers[cars[_f.car].driver].id, 0, 0, 0);
            break;
        case 4:
            play_commentary(0x3a, 1, 1, (char)drivers[cars[_f.car].driver].id, 0, 0, 0);
            break;
        case 5:
            play_commentary(0x3b, 1, 1, (char)drivers[cars[_f.car].driver].id, 0, 0, 0);
            break;
        default:
            play_commentary(0x39, 1, 1, (char)drivers[cars[_f.car].driver].id, 0, 0, 0);
            break;
        }
    }
    DAT_00647488++;
    return 1;
}
