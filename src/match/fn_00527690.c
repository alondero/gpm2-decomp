// MATCH: exact
// Oracle function at virtual address 0x00527690.

#include "engine.h"
#include "car.h"
#include "chassis.h"
#include "team.h"

extern char DAT_00661140[];
extern char DAT_0066d270[];
extern char DAT_0066d274[];
extern char DAT_0066d278[];
extern int DAT_0066d3ac;
extern char engine_names[];
extern char DAT_006b47ae[];
extern char DAT_006b4808[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_0071c504[];
extern char component_names[];
extern int draw_text();
extern int driver_name();
extern int load_backdrop();
extern int trim_name();
extern int FUN_004ce400();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strchr();
extern int strcpy();

void draw_car_out_panel(void)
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
        int format_8;
        int format_9;
        int format_10;
        int format_11;
        int format_12;
        int format_13;
        int format_14;
        int format_15;
        int format_16;
        char trimmed[52];
        int team;
        int component;
        char name[200];
        int local_dc;
        int seat;
        char text[200];
        int car;
        int driver;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.car = *(int *)(DAT_0066d270 + DAT_0066d3ac * 0xc);
    _f.local_4 = *(int *)(DAT_0066d274 + DAT_0066d3ac * 0xc);
    _f.local_dc = *(int *)(DAT_0066d278 + DAT_0066d3ac * 0xc);
    if (_f.car >= 0) {
        _f.driver = cars[_f.car].driver;
        _f.team = cars[_f.car].team;
        _f.seat = cars[_f.car].seat;
    }
    strcpy((int)_f.name, "outrace.pcx");
    switch (_f.local_4) {
    case 0x1c:
        strcpy((int)_f.name, (int)DAT_0071c504);
        break;
    case 0x19:
        LoadStringA(app_instance, 0x26d8, (int)text_buffer, 0xff);
        _f.format_16 = (int)text_buffer;
        sprintf((int)_f.text, _f.format_16, driver_name(_f.driver));
        break;
    case 0x18:
        LoadStringA(app_instance, 0x26e4, (int)text_buffer, 0xff);
        _f.format_15 = (int)text_buffer;
        sprintf((int)_f.text, _f.format_15, driver_name(_f.driver), driver_name(_f.driver));
        break;
    case 0x1a:
        LoadStringA(app_instance, 0x26e5, (int)text_buffer, 0xff);
        _f.format_14 = (int)text_buffer;
        sprintf((int)_f.text, _f.format_14, driver_name(_f.driver));
        break;
    case 0x17:
        LoadStringA(app_instance, 0x26d9, (int)text_buffer, 0xff);
        _f.format_13 = (int)text_buffer;
        sprintf((int)_f.text, _f.format_13, driver_name(_f.driver), driver_name(_f.driver));
        break;
    case 0x15:
        trim_name((int)(engine_names + engines[teams[_f.team].engine].name * 0x14), (int)_f.trimmed);
        if (engines[teams[_f.team].engine].price == 0) {
            LoadStringA(app_instance, 0x26d6, (int)text_buffer, 0xff);
            _f.format_12 = (int)text_buffer;
            sprintf((int)_f.text, _f.format_12, driver_name(_f.driver), (int)_f.trimmed);
        }
        else {
            LoadStringA(app_instance, 0x26d7, (int)text_buffer, 0xff);
            _f.format_11 = (int)text_buffer;
            sprintf((int)_f.text, _f.format_11, driver_name(_f.driver), (int)_f.trimmed);
            *(char *)(DAT_006b4808 + (_f.team + 0) * 0x1b0 + _f.seat * 0x90) = 0;
        }
        break;
    case 0x1b:
        strcpy((int)_f.text, (int)DAT_00661140);
        break;
    default:
        LoadStringA(app_instance, 0x26de, (int)text_buffer, 0xff);
        _f.format_10 = (int)text_buffer;
        sprintf((int)_f.text, _f.format_10, driver_name(_f.driver));
        switch (_f.local_4) {
        case 0xc:
            LoadStringA(app_instance, 0x26db, (int)text_buffer, 0xff);
            _f.format_9 = (int)text_buffer;
            sprintf(strchr((int)_f.text, 0), _f.format_9, driver_name(_f.driver));
            break;
        case 0xa:
        case 0xb:
            LoadStringA(app_instance, 0x26dc, (int)text_buffer, 0xff);
            _f.format_8 = (int)text_buffer;
            sprintf(strchr((int)_f.text, 0), _f.format_8, driver_name(_f.driver));
            break;
        case 3:
        case 6:
            LoadStringA(app_instance, 0x26df, (int)text_buffer, 0xff);
            _f.format_7 = (int)text_buffer;
            sprintf(strchr((int)_f.text, 0), _f.format_7, driver_name(_f.driver));
            break;
        case 2:
            LoadStringA(app_instance, 0x26e0, (int)text_buffer, 0xff);
            _f.format_6 = (int)text_buffer;
            sprintf(strchr((int)_f.text, 0), _f.format_6, driver_name(_f.driver));
            break;
        case 1:
            LoadStringA(app_instance, 0x26e1, (int)text_buffer, 0xff);
            _f.format_5 = (int)text_buffer;
            sprintf(strchr((int)_f.text, 0), _f.format_5, driver_name(_f.driver));
            break;
        case 0xd:
            LoadStringA(app_instance, 0x26e3, (int)text_buffer, 0xff);
            _f.format_4 = (int)text_buffer;
            sprintf(strchr((int)_f.text, 0), _f.format_4, driver_name(_f.driver));
            break;
        case 0xe:
            LoadStringA(app_instance, 0x26e2, (int)text_buffer, 0xff);
            _f.format_3 = (int)text_buffer;
            sprintf(strchr((int)_f.text, 0), _f.format_3, driver_name(_f.driver));
            break;
        case 0x11:
            LoadStringA(app_instance, 0x276f, (int)text_buffer, 0xff);
            _f.format_2 = (int)text_buffer;
            sprintf(strchr((int)_f.text, 0), _f.format_2);
            break;
        default:
            switch (_f.local_4) {
            case 0xf:
                _f.component = 4;
                break;
            case 9:
                _f.component = 2;
                break;
            case 7:
                _f.component = 0;
                break;
            case 5:
                _f.component = 3;
                break;
            case 8:
                _f.component = 7;
                break;
            case 4:
                for (_f.component = 0; _f.component < 0x13; _f.component++) {
                    if (FUN_004ce400(_f.team, _f.seat, _f.component) != 0 && *(short *)(DAT_006b47ae + (_f.team + 0) * 0x1b0 + _f.seat * 0x90 + _f.component * 2) == 0) {
                        break;
                    }
                }
                break;
            }
            LoadStringA(app_instance, 0x26dd, (int)text_buffer, 0xff);
            _f.format = (int)text_buffer;
            sprintf(strchr((int)_f.text, 0), _f.format, *(int *)(component_names + _f.component * 4));
            break;
        }
    }
    load_backdrop((int)_f.name, 0x34);
    text_colour = 0xb;
    draw_text((int)_f.text, 0xb4, 0xd9, 0);
}
