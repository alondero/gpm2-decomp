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
extern int DAT_006dacd0;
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
extern int FUN_004ed300();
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
        int local_228;
        int local_224;
        int local_220;
        int local_21c;
        int local_218;
        int local_214;
        int local_210;
        char local_20c[300];
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        char local_cc[200];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_dc = -1;
    _f.local_d0 = -1;
    _f.local_4 = 0;
    do {
        _f.local_4 = 0;
        DAT_006510d0 = *(char *)(DAT_0066dea0 + (DAT_00647488 << 4));
        _f.local_e0 = *(int *)(DAT_0066dea4 + (DAT_00647488 << 4));
        _f.local_d8 = *(int *)(DAT_0066dea8 + (DAT_00647488 << 4));
        for (_f.local_d4 = 0; (DAT_00647488 + 0) > _f.local_d4; _f.local_d4++) {
            if (*(int *)(DAT_0066dea0 + (_f.local_d4 << 4)) == DAT_006510d0 && *(int *)(DAT_0066dea4 + (_f.local_d4 << 4)) == _f.local_e0 && *(int *)(DAT_0066dea8 + (_f.local_d4 << 4)) == _f.local_d8) {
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
    if (_f.local_d8 != -1) {
        _f.local_d0 = cars[_f.local_d8].team;
    }
    if (_f.local_e0 != -1) {
        _f.local_dc = cars[_f.local_e0].team;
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
        sprintf((int)_f.local_cc, "flis\\%c%cpal.fli", teams[_f.local_dc].livery + 0x41, teams[_f.local_d0].livery + 0x41);
        break;
    case 0xa:
        sprintf((int)_f.local_cc, (int)DAT_0071bfec, teams[_f.local_dc].livery + 0x41, teams[_f.local_d0].livery + 0x41);
        break;
    case 7:
        sprintf((int)_f.local_cc, "flis\\pits%cpal.fli", teams[_f.local_dc].livery + 0x41);
        break;
    case 8:
        sprintf((int)_f.local_cc, "flis\\tens%cpal.fli", teams[_f.local_dc].livery + 0x41);
        break;
    case 9:
        sprintf((int)_f.local_cc, "flis\\cheq%cpal.fli", teams[_f.local_dc].livery + 0x41);
        break;
    case 2:
        sprintf((int)_f.local_cc, "flis\\spin%cpal.fli", teams[_f.local_dc].livery + 0x41);
        break;
    case 4:
        sprintf((int)_f.local_cc, "flis\\engb%cpal.fli", teams[_f.local_dc].livery + 0x41);
        break;
    case 6:
        sprintf((int)_f.local_cc, "flis\\crsh%cpal.fli", teams[_f.local_dc].livery + 0x41);
        break;
    case 5:
        sprintf((int)_f.local_cc, "flis\\tyre%cpal.fli", teams[_f.local_dc].livery + 0x41);
        break;
    }
    if (strcmp((int)_f.local_cc, (int)DAT_0054df40) == 0) {
        return 0;
    }
    if (FUN_004ed300((int)_f.local_cc, (int)DAT_0071c08c, 0xa, 0x9b, 0x53, 0, (int)DAT_005181a0) == 0) {
        return 0;
    }
    else {
        strcpy((int)DAT_0054df40, (int)_f.local_cc);
        switch (DAT_006510d0) {
        case 6:
            LoadStringA(app_instance, 0x2420, (int)text_buffer, 0xff);
            _f.local_210 = (int)text_buffer;
            sprintf((int)_f.local_20c, _f.local_210, driver_name(cars[_f.local_e0].driver), driver_name(cars[_f.local_d8].driver));
            break;
        case 1:
            LoadStringA(app_instance, 0x241e, (int)text_buffer, 0xff);
            _f.local_214 = (int)text_buffer;
            sprintf((int)_f.local_20c, _f.local_214, driver_name(cars[_f.local_d8].driver));
            break;
        case 0xa:
            LoadStringA(app_instance, 0x2424, (int)text_buffer, 0xff);
            _f.local_218 = (int)text_buffer;
            sprintf((int)_f.local_20c, _f.local_218, driver_name(cars[_f.local_e0].driver));
            break;
        case 7:
            LoadStringA(app_instance, 0x2421, (int)text_buffer, 0xff);
            _f.local_21c = (int)text_buffer;
            sprintf((int)_f.local_20c, _f.local_21c, driver_name(cars[_f.local_e0].driver));
            break;
        case 8:
            LoadStringA(app_instance, 0x2422, (int)text_buffer, 0xff);
            _f.local_220 = (int)text_buffer;
            sprintf((int)_f.local_20c, _f.local_220, driver_name(cars[_f.local_e0].driver));
            break;
        case 9:
            LoadStringA(app_instance, 0x2423, (int)text_buffer, 0xff);
            _f.local_224 = (int)text_buffer;
            sprintf((int)_f.local_20c, _f.local_224, driver_name(cars[_f.local_e0].driver));
            break;
        default:
            LoadStringA(app_instance, 0x241f, (int)text_buffer, 0xff);
            _f.local_228 = (int)text_buffer;
            sprintf((int)_f.local_20c, _f.local_228, driver_name(cars[_f.local_e0].driver));
            break;
        }
        text_colour = 0xb;
        fill_area(0x9e, 0x15e, 0x13b, 0x10, 0xe);
        draw_centred_text((int)_f.local_20c, 0x140, 0x160, 0);
        WinGBitBlt(DAT_006dacd0, 0x7d, 0x15e, 0x17f, 0x14, memory_dc, 0x7d, 0x15e);
        switch (DAT_006510d0) {
        case 6:
            play_commentary(0x3c, 1, 1, (char)drivers[cars[_f.local_e0].driver].id, (char)drivers[cars[_f.local_d8].driver].id, 0, 0);
            break;
        case 1:
            play_commentary(0x37, 1, 1, (char)drivers[cars[_f.local_d8].driver].id, 0, 0, 0);
            break;
        case 0xa:
            play_commentary(0x38, 1, 1, (char)drivers[cars[_f.local_e0].driver].id, 0, 0, 0);
            break;
        case 7:
            play_commentary(0x34, 1, 1, (char)drivers[cars[_f.local_e0].driver].id, teams[cars[_f.local_e0].team].name, 0, 0);
            break;
        case 8:
            play_commentary(0x35, 1, 1, (char)drivers[cars[_f.local_e0].driver].id, teams[cars[_f.local_e0].team].name, 0, 0);
            break;
        case 9:
            play_commentary(0x36, 1, 1, (char)drivers[cars[_f.local_e0].driver].id, 0, 0, 0);
            break;
        case 4:
            play_commentary(0x3a, 1, 1, (char)drivers[cars[_f.local_e0].driver].id, 0, 0, 0);
            break;
        case 5:
            play_commentary(0x3b, 1, 1, (char)drivers[cars[_f.local_e0].driver].id, 0, 0, 0);
            break;
        default:
            play_commentary(0x39, 1, 1, (char)drivers[cars[_f.local_e0].driver].id, 0, 0, 0);
            break;
        }
    }
    DAT_00647488++;
    return 1;
}
