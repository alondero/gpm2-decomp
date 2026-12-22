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
extern int play_movie();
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
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int text_8;
        int text_9;
        int text_10;
        int text_11;
        int car;
        int local_80;
        int local_7c;
        char name[20];
        char other_name;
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
            _f.car = *(short *)(DAT_0067da30 + DAT_0067da2c * 0xa);
            _f.local_80 = *(short *)(DAT_0067da32 + DAT_0067da2c * 0xa);
            switch (_f.local_7c) {
            case 0xb:
                draw_weather_report_panel();
                break;
            case 0xe:
                stop_race_clock();
                FUN_0040fac0(1);
                sprintf((int)&_f.other_name, "flis\\%d%c.fli", _f.car, (char)(_f.local_80 + 0x61));
                if (strcmp((int)&_f.other_name, (int)DAT_0054df40) == 0) {
                    return;
                }
                if (play_movie((int)&_f.other_name, (int)DAT_0071c670, 0xa, 0x114, 0x24, 0, (int)DAT_0052f3b0) == 0) {
                    FUN_0052f3b0();
                }
                else {
                    strcpy((int)DAT_0054df40, (int)&_f.other_name);
                    return;
                }
                break;
            default:
                _f.other_name = 0;
                sprintf((int)_f.name, "tvs\\tyre%c.pcx", teams[cars[_f.car].team].livery + 0x41);
                switch (_f.local_7c) {
                case 1:
                case 2:
                    LoadStringA(app_instance, 0x3ad3, (int)text_buffer, 0xff);
                    _f.text_11 = (int)text_buffer;
                    strcpy((int)&_f.other_name, _f.text_11);
                    if (_f.car > 2 && cars[_f.car].position != 0) {
                    }
                    sprintf((int)_f.name, "tvs\\end%c.pcx", teams[cars[_f.car].team].livery + 0x41);
                    break;
                case 3:
                    sprintf((int)_f.name, "tvs\\over%c.pcx", teams[cars[_f.car].team].livery + 0x41);
                    LoadStringA(app_instance, 0x3ad4, (int)text_buffer, 0xff);
                    _f.text_10 = (int)text_buffer;
                    strcpy((int)&_f.other_name, _f.text_10);
                    break;
                case 4:
                    LoadStringA(app_instance, 0x3ad5, (int)text_buffer, 0xff);
                    _f.text_9 = (int)text_buffer;
                    strcpy((int)&_f.other_name, _f.text_9);
                    sprintf((int)_f.name, "tvs\\pits%c.pcx", teams[cars[_f.car].team].livery + 0x41);
                    break;
                case 5:
                    LoadStringA(app_instance, 0x3ad6, (int)text_buffer, 0xff);
                    _f.text_8 = (int)text_buffer;
                    strcpy((int)&_f.other_name, _f.text_8);
                    if (rand() * 2 / 0x7fff == 0) {
                        sprintf((int)_f.name, "tvs\\spin%c.pcx", teams[cars[_f.car].team].livery + 0x41);
                    }
                    else {
                        sprintf((int)_f.name, "tvs\\engb%c.pcx", teams[cars[_f.car].team].livery + 0x41);
                    }
                    break;
                case 6:
                    LoadStringA(app_instance, 0x3ad7, (int)text_buffer, 0xff);
                    _f.text_7 = (int)text_buffer;
                    strcpy((int)&_f.other_name, _f.text_7);
                    sprintf((int)_f.name, (int)DAT_0071c6d8, teams[cars[_f.car].team].livery + 0x41);
                    break;
                case 8:
                    LoadStringA(app_instance, 0x3ad8, (int)text_buffer, 0xff);
                    _f.text_6 = (int)text_buffer;
                    strcpy((int)&_f.other_name, _f.text_6);
                    sprintf((int)_f.name, "tvs\\record_%c.pcx", teams[cars[_f.car].team].livery + 0x41);
                    break;
                case 0x11:
                    LoadStringA(app_instance, 0x3b04, (int)text_buffer, 0xff);
                    _f.text_5 = (int)text_buffer;
                    strcpy((int)&_f.other_name, _f.text_5);
                    sprintf((int)_f.name, (int)DAT_0071c6fc, teams[cars[_f.car].team].livery + 0x41);
                    break;
                case 0x10:
                    sprintf((int)_f.name, "tvs\\tens%c.pcx", teams[cars[_f.car].team].livery + 0x41);
                case 7:
                case 9:
                case 0xa:
                    LoadStringA(app_instance, 0x3ad9, (int)text_buffer, 0xff);
                    _f.text_4 = (int)text_buffer;
                    strcpy((int)&_f.other_name, _f.text_4);
                    break;
                case 0xc:
                    LoadStringA(app_instance, 0x3adb, (int)text_buffer, 0xff);
                    _f.text_3 = (int)text_buffer;
                    strcpy((int)&_f.other_name, _f.text_3);
                    sprintf((int)_f.name, "tvs\\stall%c.pcx", teams[cars[_f.car].team].livery + 0x41);
                    break;
                case 0xf:
                    if (_f.local_80 != 0) {
                        LoadStringA(app_instance, 0x3b36, (int)text_buffer, 0xff);
                        _f.text_2 = (int)text_buffer;
                        strcpy((int)&_f.other_name, _f.text_2);
                    }
                    else {
                        LoadStringA(app_instance, 0x3b37, (int)text_buffer, 0xff);
                        _f.text = (int)text_buffer;
                        strcpy((int)&_f.other_name, _f.text);
                    }
                    sprintf((int)_f.name, (int)DAT_0071c730, teams[cars[_f.car].team].livery + 0x41);
                    break;
                }
                load_page_picture((int)_f.name, 0x115, 0x25, 0x140, 0xc8, 0x14);
                text_colour = 0xb;
                draw_text((int)&_f.other_name, 0x19b, 0xb9, 0);
                draw_text((int)(team_names + teams[cars[_f.car].team].name * 0x14), 0x119, 0xce, 9);
                draw_text(driver_name(cars[_f.car].driver), 0x19b, 0xa9, 0);
                load_helmet(cars[_f.car].driver);
                draw_picture(0, 0x213, 0xa6, 0x40, 0x40, scratch_buffer);
                load_file_block((int)DAT_0071c740, scratch_buffer, 0xf00, teams[cars[_f.car].team].livery);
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
