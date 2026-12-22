// MATCH: exact
// Oracle function at virtual address 0x00527690.

#include "car.h"
#include "chassis.h"
#include "team.h"

extern char DAT_00661140[];
extern char DAT_0066d270[];
extern char DAT_0066d274[];
extern char DAT_0066d278[];
extern int DAT_0066d3ac;
extern char DAT_0069def0[];
extern char DAT_0069def6[];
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
        int local_220;
        int local_21c;
        int local_218;
        int local_214;
        int local_210;
        int local_20c;
        int local_208;
        int local_204;
        int local_200;
        int local_1fc;
        int local_1f8;
        int local_1f4;
        int local_1f0;
        int local_1ec;
        int local_1e8;
        int local_1e4;
        char local_1e0[52];
        int local_1ac;
        int local_1a8;
        char local_1a4[200];
        int local_dc;
        int local_d8;
        char local_d4[200];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = *(int *)(DAT_0066d270 + DAT_0066d3ac * 0xc);
    _f.local_4 = *(int *)(DAT_0066d274 + DAT_0066d3ac * 0xc);
    _f.local_dc = *(int *)(DAT_0066d278 + DAT_0066d3ac * 0xc);
    if (_f.local_c >= 0) {
        _f.local_8 = cars[_f.local_c].driver;
        _f.local_1ac = cars[_f.local_c].team;
        _f.local_d8 = cars[_f.local_c].seat;
    }
    strcpy((int)_f.local_1a4, "outrace.pcx");
    switch (_f.local_4) {
    case 0x1c:
        strcpy((int)_f.local_1a4, (int)DAT_0071c504);
        break;
    case 0x19:
        LoadStringA(app_instance, 0x26d8, (int)text_buffer, 0xff);
        _f.local_1e4 = (int)text_buffer;
        sprintf((int)_f.local_d4, _f.local_1e4, driver_name(_f.local_8));
        break;
    case 0x18:
        LoadStringA(app_instance, 0x26e4, (int)text_buffer, 0xff);
        _f.local_1e8 = (int)text_buffer;
        sprintf((int)_f.local_d4, _f.local_1e8, driver_name(_f.local_8), driver_name(_f.local_8));
        break;
    case 0x1a:
        LoadStringA(app_instance, 0x26e5, (int)text_buffer, 0xff);
        _f.local_1ec = (int)text_buffer;
        sprintf((int)_f.local_d4, _f.local_1ec, driver_name(_f.local_8));
        break;
    case 0x17:
        LoadStringA(app_instance, 0x26d9, (int)text_buffer, 0xff);
        _f.local_1f0 = (int)text_buffer;
        sprintf((int)_f.local_d4, _f.local_1f0, driver_name(_f.local_8), driver_name(_f.local_8));
        break;
    case 0x15:
        trim_name((int)(engine_names + *(char *)(DAT_0069def0 + (teams[_f.local_1ac].engine << 5)) * 0x14), (int)_f.local_1e0);
        if (*(int *)(DAT_0069def6 + (teams[_f.local_1ac].engine << 5)) == 0) {
            LoadStringA(app_instance, 0x26d6, (int)text_buffer, 0xff);
            _f.local_1f4 = (int)text_buffer;
            sprintf((int)_f.local_d4, _f.local_1f4, driver_name(_f.local_8), (int)_f.local_1e0);
        }
        else {
            LoadStringA(app_instance, 0x26d7, (int)text_buffer, 0xff);
            _f.local_1f8 = (int)text_buffer;
            sprintf((int)_f.local_d4, _f.local_1f8, driver_name(_f.local_8), (int)_f.local_1e0);
            *(char *)(DAT_006b4808 + (_f.local_1ac + 0) * 0x1b0 + _f.local_d8 * 0x90) = 0;
        }
        break;
    case 0x1b:
        strcpy((int)_f.local_d4, (int)DAT_00661140);
        break;
    default:
        LoadStringA(app_instance, 0x26de, (int)text_buffer, 0xff);
        _f.local_1fc = (int)text_buffer;
        sprintf((int)_f.local_d4, _f.local_1fc, driver_name(_f.local_8));
        switch (_f.local_4) {
        case 0xc:
            LoadStringA(app_instance, 0x26db, (int)text_buffer, 0xff);
            _f.local_200 = (int)text_buffer;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_200, driver_name(_f.local_8));
            break;
        case 0xa:
        case 0xb:
            LoadStringA(app_instance, 0x26dc, (int)text_buffer, 0xff);
            _f.local_204 = (int)text_buffer;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_204, driver_name(_f.local_8));
            break;
        case 3:
        case 6:
            LoadStringA(app_instance, 0x26df, (int)text_buffer, 0xff);
            _f.local_208 = (int)text_buffer;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_208, driver_name(_f.local_8));
            break;
        case 2:
            LoadStringA(app_instance, 0x26e0, (int)text_buffer, 0xff);
            _f.local_20c = (int)text_buffer;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_20c, driver_name(_f.local_8));
            break;
        case 1:
            LoadStringA(app_instance, 0x26e1, (int)text_buffer, 0xff);
            _f.local_210 = (int)text_buffer;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_210, driver_name(_f.local_8));
            break;
        case 0xd:
            LoadStringA(app_instance, 0x26e3, (int)text_buffer, 0xff);
            _f.local_214 = (int)text_buffer;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_214, driver_name(_f.local_8));
            break;
        case 0xe:
            LoadStringA(app_instance, 0x26e2, (int)text_buffer, 0xff);
            _f.local_218 = (int)text_buffer;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_218, driver_name(_f.local_8));
            break;
        case 0x11:
            LoadStringA(app_instance, 0x276f, (int)text_buffer, 0xff);
            _f.local_21c = (int)text_buffer;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_21c);
            break;
        default:
            switch (_f.local_4) {
            case 0xf:
                _f.local_1a8 = 4;
                break;
            case 9:
                _f.local_1a8 = 2;
                break;
            case 7:
                _f.local_1a8 = 0;
                break;
            case 5:
                _f.local_1a8 = 3;
                break;
            case 8:
                _f.local_1a8 = 7;
                break;
            case 4:
                for (_f.local_1a8 = 0; _f.local_1a8 < 0x13; _f.local_1a8++) {
                    if (FUN_004ce400(_f.local_1ac, _f.local_d8, _f.local_1a8) != 0 && *(short *)(DAT_006b47ae + (_f.local_1ac + 0) * 0x1b0 + _f.local_d8 * 0x90 + _f.local_1a8 * 2) == 0) {
                        break;
                    }
                }
                break;
            }
            LoadStringA(app_instance, 0x26dd, (int)text_buffer, 0xff);
            _f.local_220 = (int)text_buffer;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_220, *(int *)(component_names + _f.local_1a8 * 4));
            break;
        }
    }
    load_backdrop((int)_f.local_1a4, 0x34);
    text_colour = 0xb;
    draw_text((int)_f.local_d4, 0xb4, 0xd9, 0);
}
