// MATCH: exact
// Oracle function at virtual address 0x0052e910.

#include "window.h"
#include "car.h"
#include "team.h"

extern char draw_two_cars_page[];
extern char DAT_0052f3b0[];
extern char DAT_0054df40[];
extern unsigned short DAT_0066d3bc;
extern short two_cars_view_on;
extern int DAT_0067da28;
extern short DAT_0067da2c;
extern char DAT_0067da2e[];
extern char DAT_0067da30[];
extern char DAT_0067da32[];
extern int DAT_00695f00;
extern char team_names[];
extern char text_buffer[];
extern char text_colour;
extern char ui_mode;
extern int app_instance;
extern int scratch_buffer;
extern char DAT_0071c670[];
extern char DAT_0071c6d8[];
extern char DAT_0071c6fc[];
extern char DAT_0071c730[];
extern char DAT_0071c740[];
extern int load_file_block(int, int, int, char);
extern int draw_text();
extern int driver_name();
extern int draw_picture();
extern int FUN_0040fac0();
extern int load_page_picture();
extern int load_helmet();
extern int show_area();
extern int stop_race_clock();
extern int FUN_004ed300();
extern int draw_weather_report_panel();
extern int FUN_0052f3b0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcmp();
extern int strcpy();

void FUN_0052e910(void)
{
#pragma pack(push, 1)
    struct {
        int local_b0;
        int local_ac;
        int local_a8;
        int local_a4;
        int local_a0;
        int local_9c;
        int local_98;
        int local_94;
        int local_90;
        int local_8c;
        int local_88;
        int local_84;
        int local_80;
        int local_7c;
        char local_78[20];
        char local_64;
        char pad_1[99];
    } _f;
#pragma pack(pop)

    if (two_cars_view_on == 0) {
    }
    else {
        if (DAT_0067da2c != 0) {
            DAT_0067da2c--;
            if (ui_mode != 0xb) {
                return;
            }
            if (DAT_00695f00 != (int)draw_two_cars_page && windows[0].page_draw != (int)draw_two_cars_page) {
                return;
            }
            _f.local_7c = *(short *)(DAT_0067da2e + DAT_0067da2c * 0xa);
            _f.local_84 = *(short *)(DAT_0067da30 + DAT_0067da2c * 0xa);
            _f.local_80 = *(short *)(DAT_0067da32 + DAT_0067da2c * 0xa);
            switch (_f.local_7c) {
            case 0xb:
                draw_weather_report_panel();
                break;
            case 0xe:
                stop_race_clock();
                FUN_0040fac0(1);
                sprintf((int)&_f.local_64, "flis\\%d%c.fli", _f.local_84, (char)(_f.local_80 + 0x61));
                if (strcmp((int)&_f.local_64, (int)DAT_0054df40) == 0) {
                    return;
                }
                if (FUN_004ed300((int)&_f.local_64, (int)DAT_0071c670, 0xa, 0x114, 0x24, 0, (int)DAT_0052f3b0) == 0) {
                    FUN_0052f3b0();
                }
                else {
                    strcpy((int)DAT_0054df40, (int)&_f.local_64);
                    return;
                }
                break;
            default:
                _f.local_64 = 0;
                sprintf((int)_f.local_78, "tvs\\tyre%c.pcx", teams[cars[_f.local_84].team].livery + 0x41);
                switch (_f.local_7c) {
                case 1:
                case 2:
                    LoadStringA(app_instance, 0x3ad3, (int)text_buffer, 0xff);
                    _f.local_88 = (int)text_buffer;
                    strcpy((int)&_f.local_64, _f.local_88);
                    if (_f.local_84 > 2 && cars[_f.local_84].position != 0) {
                    }
                    sprintf((int)_f.local_78, "tvs\\end%c.pcx", teams[cars[_f.local_84].team].livery + 0x41);
                    break;
                case 3:
                    sprintf((int)_f.local_78, "tvs\\over%c.pcx", teams[cars[_f.local_84].team].livery + 0x41);
                    LoadStringA(app_instance, 0x3ad4, (int)text_buffer, 0xff);
                    _f.local_8c = (int)text_buffer;
                    strcpy((int)&_f.local_64, _f.local_8c);
                    break;
                case 4:
                    LoadStringA(app_instance, 0x3ad5, (int)text_buffer, 0xff);
                    _f.local_90 = (int)text_buffer;
                    strcpy((int)&_f.local_64, _f.local_90);
                    sprintf((int)_f.local_78, "tvs\\pits%c.pcx", teams[cars[_f.local_84].team].livery + 0x41);
                    break;
                case 5:
                    LoadStringA(app_instance, 0x3ad6, (int)text_buffer, 0xff);
                    _f.local_94 = (int)text_buffer;
                    strcpy((int)&_f.local_64, _f.local_94);
                    if (rand() * 2 / 0x7fff == 0) {
                        sprintf((int)_f.local_78, "tvs\\spin%c.pcx", teams[cars[_f.local_84].team].livery + 0x41);
                    }
                    else {
                        sprintf((int)_f.local_78, "tvs\\engb%c.pcx", teams[cars[_f.local_84].team].livery + 0x41);
                    }
                    break;
                case 6:
                    LoadStringA(app_instance, 0x3ad7, (int)text_buffer, 0xff);
                    _f.local_98 = (int)text_buffer;
                    strcpy((int)&_f.local_64, _f.local_98);
                    sprintf((int)_f.local_78, (int)DAT_0071c6d8, teams[cars[_f.local_84].team].livery + 0x41);
                    break;
                case 8:
                    LoadStringA(app_instance, 0x3ad8, (int)text_buffer, 0xff);
                    _f.local_9c = (int)text_buffer;
                    strcpy((int)&_f.local_64, _f.local_9c);
                    sprintf((int)_f.local_78, "tvs\\record_%c.pcx", teams[cars[_f.local_84].team].livery + 0x41);
                    break;
                case 0x11:
                    LoadStringA(app_instance, 0x3b04, (int)text_buffer, 0xff);
                    _f.local_a0 = (int)text_buffer;
                    strcpy((int)&_f.local_64, _f.local_a0);
                    sprintf((int)_f.local_78, (int)DAT_0071c6fc, teams[cars[_f.local_84].team].livery + 0x41);
                    break;
                case 0x10:
                    sprintf((int)_f.local_78, "tvs\\tens%c.pcx", teams[cars[_f.local_84].team].livery + 0x41);
                case 7:
                case 9:
                case 0xa:
                    LoadStringA(app_instance, 0x3ad9, (int)text_buffer, 0xff);
                    _f.local_a4 = (int)text_buffer;
                    strcpy((int)&_f.local_64, _f.local_a4);
                    break;
                case 0xc:
                    LoadStringA(app_instance, 0x3adb, (int)text_buffer, 0xff);
                    _f.local_a8 = (int)text_buffer;
                    strcpy((int)&_f.local_64, _f.local_a8);
                    sprintf((int)_f.local_78, "tvs\\stall%c.pcx", teams[cars[_f.local_84].team].livery + 0x41);
                    break;
                case 0xf:
                    if (_f.local_80 != 0) {
                        LoadStringA(app_instance, 0x3b36, (int)text_buffer, 0xff);
                        _f.local_ac = (int)text_buffer;
                        strcpy((int)&_f.local_64, _f.local_ac);
                    }
                    else {
                        LoadStringA(app_instance, 0x3b37, (int)text_buffer, 0xff);
                        _f.local_b0 = (int)text_buffer;
                        strcpy((int)&_f.local_64, _f.local_b0);
                    }
                    sprintf((int)_f.local_78, (int)DAT_0071c730, teams[cars[_f.local_84].team].livery + 0x41);
                    break;
                }
                load_page_picture((int)_f.local_78, 0x115, 0x25, 0x140, 0xc8, 0x14);
                text_colour = 0xb;
                draw_text((int)&_f.local_64, 0x19b, 0xb9, 0);
                draw_text((int)(team_names + teams[cars[_f.local_84].team].name * 0x14), 0x119, 0xce, 9);
                draw_text(driver_name(cars[_f.local_84].driver), 0x19b, 0xa9, 0);
                load_helmet(cars[_f.local_84].driver);
                draw_picture(0, 0x213, 0xa6, 0x40, 0x40, scratch_buffer);
                load_file_block((int)DAT_0071c740, scratch_buffer, 0xf00, teams[cars[_f.local_84].team].livery);
                draw_picture(0, 0x119, 0xab, 0x80, 0x1e, scratch_buffer);
                break;
            }
            DAT_0067da28 = DAT_0066d3bc + 0xc8;
            if (DAT_0067da2c == 0) {
                DAT_0067da2c = 1;
            }
        }
        else {
            load_page_picture("tvtestno.pcx", 0x115, 0x25, 0x140, 0xc8, 0x14);
        }
        show_area(0x115, 0x25, 0x140, 0xc8);
    }
}
