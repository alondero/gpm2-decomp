// MATCH: exact
// Oracle function at virtual address 0x005126f0.

#include "car.h"
#include "team.h"

extern char car_incident[];
extern char DAT_00651b50[];
extern short race_view_on;
extern unsigned char session_type;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern char component_names[];
extern int driver_name();
extern int FUN_00512f50();
extern int last_name();
extern int FUN_00521d40();
extern int car_number();
extern int FUN_00531b00();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strchr();

void FUN_005126f0(int car, int other_car, int incident, int component)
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
        int format_17;
        int format_18;
        int format_19;
        int text;
        int format_20;
        int name;
        int incident;
        int number;
        char text_2[152];
    } _f;
#pragma pack(pop)

    _f.incident = incident;
    _f.number = car_number(car);
    _f.name = last_name(driver_name(cars[car].driver));
    switch (incident) {
    case 0x67:
    case 0x69:
    case 0x6a:
    case 0x71:
        if (session_type != 5 && teams[cars[car].team].control == 1 && *(unsigned char *)(DAT_00651b50 + car) == 0) {
            LoadStringA(app_instance, 0x242d, (int)text_buffer, 0xff);
            _f.format_20 = (int)text_buffer;
            sprintf((int)_f.text_2, _f.format_20, _f.name);
            if (*(char *)(car_incident + car) == 0) {
                *(char *)(car_incident + car) = 1;
                FUN_00521d40(*(char *)(car_incident + car), strchr((int)_f.text_2, 0));
            }
            else {
                FUN_00521d40(*(char *)(car_incident + car), strchr((int)_f.text_2, 0));
            }
            if (session_type == 2 && race_view_on == 0 && *(char *)(car_incident + car) == 2) {
            }
            else {
                LoadStringA(app_instance, 0x2404, (int)text_buffer, 0xff);
                _f.text = (int)text_buffer;
                FUN_00531b00(main_window, (int)_f.text_2, _f.text, 0);
            }
            *(char *)(DAT_00651b50 + car) = 1;
        }
    case 0x68:
        break;
    default:
        if (session_type != 5) {
            return;
        }
    }
    switch (incident) {
    case 0x77:
        LoadStringA(app_instance, 0x26ba, (int)text_buffer, 0xff);
        _f.format_19 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_19, _f.number);
        break;
    case 0x76:
        LoadStringA(app_instance, 0x26bb, (int)text_buffer, 0xff);
        _f.format_18 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_18, _f.number);
        break;
    case 0x65:
        LoadStringA(app_instance, 0x230b, (int)text_buffer, 0xff);
        _f.format_17 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_17, _f.number);
        break;
    case 0x66:
        LoadStringA(app_instance, 0x230c, (int)text_buffer, 0xff);
        _f.format_16 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_16, _f.number);
        break;
    case 0x73:
        LoadStringA(app_instance, 0x230d, (int)text_buffer, 0xff);
        _f.format_15 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_15);
        break;
    case 0x67:
        LoadStringA(app_instance, 0x230e, (int)text_buffer, 0xff);
        _f.format_14 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_14, _f.name);
        break;
    case 0x68:
        LoadStringA(app_instance, 0x230f, (int)text_buffer, 0xff);
        _f.format_13 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_13, _f.name);
        break;
    case 0x69:
        LoadStringA(app_instance, 0x2310, (int)text_buffer, 0xff);
        _f.format_12 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_12, _f.name);
        break;
    case 0x6a:
        LoadStringA(app_instance, 0x2311, (int)text_buffer, 0xff);
        _f.format_11 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_11, _f.name);
        break;
    case 0x6b:
        LoadStringA(app_instance, 0x230f, (int)text_buffer, 0xff);
        _f.format_10 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_10, _f.name);
        break;
    case 0x6c:
        LoadStringA(app_instance, 0x2313, (int)text_buffer, 0xff);
        _f.format_9 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_9, _f.name);
        break;
    case 0x6f:
        LoadStringA(app_instance, 0x2314, (int)text_buffer, 0xff);
        _f.format_8 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_8, _f.name);
        break;
    case 0x70:
        LoadStringA(app_instance, 0x2317, (int)text_buffer, 0xff);
        _f.format_7 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_7, _f.number);
        break;
    case 0x71:
        LoadStringA(app_instance, 0x2318, (int)text_buffer, 0xff);
        _f.format_6 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_6, _f.name);
        break;
    case 0x72:
        LoadStringA(app_instance, 0x2319, (int)text_buffer, 0xff);
        _f.format_5 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_5, _f.number);
        break;
    case 0x74:
        LoadStringA(app_instance, 0x231a, (int)text_buffer, 0xff);
        _f.format_4 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_4, _f.number, *(int *)(component_names + component * 4));
        break;
    case 0x75:
        LoadStringA(app_instance, 0x25e8, (int)text_buffer, 0xff);
        _f.format_3 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_3, _f.number);
        break;
    case 0x78:
        LoadStringA(app_instance, 0x2747, (int)text_buffer, 0xff);
        _f.format_2 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_2, _f.number);
        break;
    case 0x79:
        LoadStringA(app_instance, 0x2748, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format, _f.number);
        break;
    default:
        return;
    }
    FUN_00512f50((int)_f.text_2);
}
