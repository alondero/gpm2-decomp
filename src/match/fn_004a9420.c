// MATCH: exact
// Oracle function at virtual address 0x004a9420.

#include "control.h"
#include "car.h"
#include "team.h"

extern char weather_now;
extern unsigned char session_type;
extern char DAT_0067db30[];
extern char team_names[];
extern char DAT_006b1ca8[];
extern char DAT_006b1caa[];
extern char DAT_006b1cac[];
extern char DAT_006b1cb2[];
extern short DAT_006b1fac;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int DAT_006f7350;
extern char DAT_00718c50[];
extern char DAT_00718c60[];
extern char DAT_00718c70[];
extern char DAT_00718c74[];
extern int draw_text();
extern int text_width();
extern int driver_name();
extern int draw_picture();
extern int FUN_004a9060();
extern int FUN_004a9d50();
extern int FUN_004aad90();
extern int FUN_004c32f0();
extern int car_is_running();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcpy();
struct block_26 { char bytes[26]; };

void FUN_004a9420(void)
{
#pragma pack(push, 1)
    struct {
        int local_240;
        int local_23c;
        int local_238;
        int local_234;
        int local_230;
        int local_22c;
        char local_228[28];
        int local_20c;
        int local_208;
        int local_204;
        char local_200[8];
        short local_1f8;
        short local_1f6;
        short local_1f4;
        char pad_1[22];
        char local_1dc[208];
        int local_10c;
        char local_108[252];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_20c = 0;
    _f.local_10c = (int)_f.local_1dc;
    _f.local_4 = 1;
    FUN_004a9060();
    if (DAT_006b1fac != 0) {
        *(struct block_26 *)_f.local_200 = *(struct block_26 *)(FUN_004aad90((int)_f.local_228));
    }
    page_controls[1].value = 0;
    FUN_004a9d50();
    for (_f.local_20c = 0; _f.local_20c < 0x1a; _f.local_20c++) {
        for (_f.local_c = 0; _f.local_c < 0x27; _f.local_c++) {
            *(int *)(DAT_0067db30 + _f.local_c * 4) = 0;
        }
    }
    _f.local_8 = 0;
    for (_f.local_20c = 0; _f.local_20c < 0x1a; _f.local_20c++) {
        if (_f.local_8 >= 0xd) {
            _f.local_204 = 0x144;
        }
        else {
            _f.local_204 = 7;
        }
        if (_f.local_8 >= 0xd) {
            _f.local_22c = _f.local_8 - 0xd << 4;
        }
        else {
            _f.local_22c = _f.local_8 << 4;
        }
        _f.local_208 = _f.local_22c + 0x98;
        for (_f.local_c = 0; _f.local_c < 0x27; _f.local_c++) {
            if (cars[_f.local_c].grid_slot == _f.local_20c && *(int *)(DAT_0067db30 + _f.local_c * 4) == 0) {
                if (cars[_f.local_c].status == 2 || cars[_f.local_c].status == 0x16) {
                    _f.local_230 = 1;
                }
                else {
                    _f.local_230 = 0;
                }
                if (_f.local_230 != 0) {
                    *(int *)(DAT_0067db30 + _f.local_c * 4) = 1;
                    break;
                }
            }
        }
        if (_f.local_c >= 0x27) {
            for (_f.local_c = 0; _f.local_c < 0x27; _f.local_c++) {
                if (*(int *)(DAT_0067db30 + _f.local_c * 4) == 0 && car_is_running(_f.local_c) != 0 && cars[_f.local_c].status < 8) {
                    *(int *)(DAT_0067db30 + _f.local_c * 4) = 1;
                    break;
                }
            }
        }
        if (_f.local_c < 0x27) {
            if (_f.local_8 >= 0xd) {
                _f.local_204 = 0x144;
            }
            else {
                _f.local_204 = 7;
            }
            if (_f.local_8 >= 0xd) {
                _f.local_234 = _f.local_8 - 0xd << 4;
            }
            else {
                _f.local_234 = _f.local_8 << 4;
            }
            _f.local_208 = _f.local_234 + 0x98;
            text_colour = 0xb;
            if (cars[_f.local_c].qualifying_minutes != 0x270f) {
                if (FUN_004c32f0(0, *(short *)(DAT_006b1ca8 + _f.local_20c * 0x1a), *(short *)(DAT_006b1caa + _f.local_20c * 0x1a), *(short *)(DAT_006b1cac + _f.local_20c * 0x1a), 0, _f.local_1f8, _f.local_1f6, _f.local_1f4) != 0) {
                    *(short *)(DAT_006b1cb2 + _f.local_20c * 0x1a) = 2;
                    text_colour = 0x64;
                }
                else {
                    *(short *)(DAT_006b1cb2 + _f.local_20c * 0x1a) = 1;
                }
            }
            if (text_colour == 0xb) {
                if (teams[cars[_f.local_c].team].control == 1) {
                    text_colour = 0xdc;
                }
                else {
                    text_colour = 0xb;
                }
            }
            if (cars[_f.local_c].qualifying_minutes != 0x270f) {
                sprintf((int)_f.local_108, "%.2d.", _f.local_20c + 1);
            }
            else {
                strcpy((int)_f.local_108, (int)DAT_00718c50);
            }
            draw_text((int)_f.local_108, _f.local_204, _f.local_208, 0);
            draw_text(driver_name(cars[_f.local_c].driver), _f.local_204 + 0x16, _f.local_208, 0);
            draw_text((int)(team_names + teams[cars[_f.local_c].team].name * 0x14), _f.local_204 + 0x8a, _f.local_208, 0);
            if (cars[_f.local_c].qualifying_minutes == 0x270f) {
                if (cars[_f.local_c].field_504 == 1) {
                    LoadStringA(app_instance, 0x1c87, (int)text_buffer, 0xff);
                    _f.local_238 = (int)text_buffer;
                    sprintf((int)_f.local_108, _f.local_238);
                }
                else {
                    strcpy((int)_f.local_108, "--------");
                }
            }
            else {
                sprintf((int)_f.local_108, (int)DAT_00718c60, *(short *)(DAT_006b1ca8 + _f.local_20c * 0x1a), *(short *)(DAT_006b1caa + _f.local_20c * 0x1a), *(short *)(DAT_006b1cac + _f.local_20c * 0x1a));
                if (text_colour == 0x64) {
                    page_controls[1].value = 1;
                }
            }
            draw_text((int)_f.local_108, _f.local_204 + 0xe0, _f.local_208, 0);
            if (session_type == 5) {
                if (cars[_f.local_c].qualifying_minutes != 0x270f) {
                    if (cars[_f.local_c].field_505 < 1 || cars[_f.local_c].field_505 > 0xb) {
                        cars[_f.local_c].field_505 = rand() * 2 / 0x7fff + 3;
                    }
                    sprintf((int)_f.local_108, (int)DAT_00718c70, cars[_f.local_c].field_505);
                    *(char *)(_f.local_10c + 2) = cars[_f.local_c].field_505;
                }
                else {
                    sprintf((int)_f.local_108, (int)DAT_00718c74);
                }
                draw_text((int)_f.local_108, _f.local_204 + 0x128 - text_width((int)_f.local_108, 0), _f.local_208, 0);
            }
            _f.local_8++;
            _f.local_10c += 8;
            _f.local_4++;
        }
    }
    if (DAT_006b1fac != 0) {
        LoadStringA(app_instance, 0x2670, (int)text_buffer, 0xff);
        _f.local_23c = (int)text_buffer;
        sprintf((int)_f.local_108, _f.local_23c, _f.local_1f8, _f.local_1f6, _f.local_1f4);
        text_colour = 0xdc;
        draw_text((int)_f.local_108, 8, 0x178, 0);
    }
    text_colour = 0xdc;
    draw_picture(weather_now + 0x4e, 0x140, 0x176, 0x14, 0x14, DAT_006f7350);
    LoadStringA(app_instance, weather_now + 0x267b, (int)text_buffer, 0xff);
    _f.local_240 = (int)text_buffer;
    draw_text(_f.local_240, 0x159, 0x178, 0);
}
