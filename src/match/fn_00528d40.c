// MATCH: exact
// Oracle function at virtual address 0x00528d40.

#include "engine.h"
#include "car.h"
#include "chassis.h"
#include "team.h"

extern short focus_car;
extern char weather_now;
extern char car_incident[];
extern unsigned char session_type;
extern char text_buffer[];
extern char text_colour;
extern char title_buffer[];
extern int app_instance;
extern char DAT_0071c520[];
extern char DAT_0071c52c[];
extern char DAT_0071c534[];
extern char DAT_0071c53c[];
extern char component_names[];
extern char DAT_0071da18[];
extern int draw_number();
extern int draw_text();
extern int draw_centred_text();
extern int driver_name();
extern int draw_page_background();
extern int load_backdrop();
extern int tyre_pressure_step();
extern int tyre_pressure_string();
extern int draw_range_bar();
extern int gearbox_is_strong_enough();
extern int cooling_is_good_enough();
extern int part_can_be_changed();
extern int component_has_choice();
extern int next_pit_lap();
extern int FUN_0052a910();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_car_data_page(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int format;
        int text_6;
        int format_2;
        int text_7;
        int text_8;
        int text_9;
        int text_10;
        int text_11;
        int text_12;
        int text_13;
        int text_14;
        int title;
        int text_15;
        int title_2;
        int text_16;
        int format_3;
        int format_4;
        int text_17;
        int text_18;
        int text_19;
        int text_20;
        int local_14c;
        int text_21;
        int text_22;
        int local_140;
        int format_5;
        int text_23;
        int text_24;
        int local_130;
        int text_25;
        int text_26;
        int text_27;
        int format_6;
        int local_11c;
        int text_28;
        int text_29;
        int local_110;
        int text_30;
        int text_31;
        int local_104;
        int text_32;
        int format_7;
        int tyres;
        int count;
        int component;
        int x;
        int part;
        int y;
        int x_2;
        int number;
        int local_d8;
        int x_3;
        int x_4;
        char text_33;
        char pad_1[199];
        int x_5;
    } _f;
#pragma pack(pop)

    _f.x_2 = 0x32;
    _f.y = 0x3c;
    _f.x_5 = 0xc8;
    _f.x_4 = 0x154;
    _f.part = (int)(chassis[cars[focus_car].team][cars[focus_car].seat].part);
    load_backdrop((int)DAT_0071c520, 0x104);
    draw_page_background(0x61);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x274a, (int)text_buffer, 0xff);
    _f.format_7 = (int)text_buffer;
    sprintf((int)&_f.text_33, _f.format_7, driver_name(cars[focus_car].driver));
    draw_text((int)&_f.text_33, _f.x_2, _f.y, 4);
    _f.y += 0xa;
    _f.y += 0x10;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x274b, (int)text_buffer, 0xff);
    _f.text_32 = (int)text_buffer;
    _f.x_3 = draw_text(_f.text_32, _f.x_2, _f.y, 0);
    text_colour = 0xb;
    if (cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) {
        _f.local_104 = 1;
    }
    else {
        _f.local_104 = 0;
    }
    if (_f.local_104 != 0) {
        _f.x_3 = draw_number(cars[focus_car].lap, _f.x_3 + 3, _f.y, 0);
    }
    else {
        LoadStringA(app_instance, 0x3b28, (int)text_buffer, 0xff);
        _f.text_31 = (int)text_buffer;
        _f.x_3 = draw_text(_f.text_31, _f.x_3 + 3, _f.y, 0);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2784, (int)text_buffer, 0xff);
    _f.text_30 = (int)text_buffer;
    _f.x_3 = draw_text(_f.text_30, _f.x_3 + 3, _f.y, 0);
    text_colour = 0xb;
    if (cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) {
        _f.local_110 = 1;
    }
    else {
        _f.local_110 = 0;
    }
    if (_f.local_110 != 0) {
        _f.x_3 = draw_number(cars[focus_car].lap_target, _f.x_3 + 3, _f.y, 0);
    }
    else {
        LoadStringA(app_instance, 0x3b28, (int)text_buffer, 0xff);
        _f.text_29 = (int)text_buffer;
        _f.x_3 = draw_text(_f.text_29, _f.x_3 + 3, _f.y, 0);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x274c, (int)text_buffer, 0xff);
    _f.text_28 = (int)text_buffer;
    _f.x_3 = draw_text(_f.text_28, _f.x_5, _f.y, 0);
    text_colour = 0xb;
    if (cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) {
        _f.local_11c = 1;
    }
    else {
        _f.local_11c = 0;
    }
    if (_f.local_11c != 0) {
        LoadStringA(app_instance, 0x2783, (int)text_buffer, 0xff);
        _f.format_6 = (int)text_buffer;
        sprintf((int)&_f.text_33, _f.format_6, cars[focus_car].fuel_laps);
    }
    else {
        LoadStringA(app_instance, 0x3b28, (int)text_buffer, 0xff);
        _f.text_27 = (int)text_buffer;
        strcpy((int)&_f.text_33, _f.text_27);
    }
    draw_text((int)&_f.text_33, _f.x_3 + 3, _f.y, 0);
    text_colour = 0xdc;
    _f.number = next_pit_lap(focus_car);
    if (_f.number == -1) {
        LoadStringA(app_instance, 0x274e, (int)text_buffer, 0xff);
        _f.text_26 = (int)text_buffer;
        _f.x_3 = draw_text(_f.text_26, _f.x_4, _f.y, 0);
    }
    else {
        LoadStringA(app_instance, 0x274d, (int)text_buffer, 0xff);
        _f.text_25 = (int)text_buffer;
        _f.x_3 = draw_text(_f.text_25, _f.x_4, _f.y, 0);
    }
    text_colour = 0xb;
    if (cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) {
        _f.local_130 = 1;
    }
    else {
        _f.local_130 = 0;
    }
    if (_f.local_130 != 0) {
        if (_f.number != -1) {
            draw_number(_f.number, _f.x_3 + 3, _f.y, 0);
        }
    }
    else {
        LoadStringA(app_instance, 0x3b28, (int)text_buffer, 0xff);
        _f.text_24 = (int)text_buffer;
        draw_text(_f.text_24, _f.x_3 + 3, _f.y, 0);
    }
    _f.y += 0x10;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x274f, (int)text_buffer, 0xff);
    _f.text_23 = (int)text_buffer;
    _f.x_3 = draw_text(_f.text_23, _f.x_2, _f.y, 0);
    LoadStringA(app_instance, 0x2785, (int)text_buffer, 0xff);
    _f.format_5 = (int)text_buffer;
    sprintf((int)&_f.text_33, _f.format_5, cars[focus_car].race_hours, cars[focus_car].race_minutes, cars[focus_car].race_seconds, cars[focus_car].race_fraction);
    text_colour = 0xb;
    if (cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) {
        _f.local_140 = 1;
    }
    else {
        _f.local_140 = 0;
    }
    if (_f.local_140 == 0) {
        LoadStringA(app_instance, 0x3b28, (int)text_buffer, 0xff);
        _f.text_22 = (int)text_buffer;
        strcpy((int)&_f.text_33, _f.text_22);
    }
    draw_text((int)&_f.text_33, _f.x_3 + 3, _f.y, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2750, (int)text_buffer, 0xff);
    _f.text_21 = (int)text_buffer;
    _f.x_3 = draw_text(_f.text_21, _f.x_5, _f.y, 0);
    text_colour = 0xb;
    if (cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) {
        _f.local_14c = 1;
    }
    else {
        _f.local_14c = 0;
    }
    if (_f.local_14c != 0 && session_type == 5) {
        draw_number(cars[focus_car].position + 1, _f.x_3 + 3, _f.y, 0);
    }
    else {
        LoadStringA(app_instance, 0x3b28, (int)text_buffer, 0xff);
        _f.text_20 = (int)text_buffer;
        draw_text(_f.text_20, _f.x_3 + 3, _f.y, 0);
    }
    _f.y += 0x20;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2751, (int)text_buffer, 0xff);
    _f.text_19 = (int)text_buffer;
    draw_text(_f.text_19, _f.x_2, _f.y, 0);
    _f.tyres = (int)&cars[focus_car].tyres[cars[focus_car].tyre_set];
    _f.y += 0x10;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2752, (int)text_buffer, 0xff);
    _f.text_18 = (int)text_buffer;
    _f.x_3 = draw_text(_f.text_18, _f.x_2, _f.y, 0);
    text_colour = 0xb;
    _f.x_3 = draw_text(*(int *)(DAT_0071da18 + *(unsigned char *)(_f.tyres) * 4), _f.x_3 + 3, _f.y, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2755, (int)text_buffer, 0xff);
    _f.text_17 = (int)text_buffer;
    _f.x_3 = draw_text(_f.text_17, _f.x_5, _f.y, 0);
    text_colour = 0xb;
    sprintf((int)&_f.text_33, (int)DAT_0071c52c, *(char *)(_f.tyres + 2));
    _f.x_3 = draw_text((int)&_f.text_33, _f.x_3 + 3, _f.y, 0);
    text_colour = 0xdc;
    if (*(char *)(_f.tyres + 2) < 0x14) {
        LoadStringA(app_instance, 0x2753, (int)text_buffer, 0xff);
        _f.format_4 = (int)text_buffer;
        sprintf((int)&_f.text_33, _f.format_4, *(char *)(_f.tyres + 2));
    }
    else {
        if (*(char *)(_f.tyres + 2) < 0x28) {
            LoadStringA(app_instance, 0x2754, (int)text_buffer, 0xff);
            _f.format_3 = (int)text_buffer;
            sprintf((int)&_f.text_33, _f.format_3, *(char *)(_f.tyres + 2));
        }
        else {
            _f.text_33 = 0;
        }
    }
    text_colour = 0xb;
    draw_text((int)&_f.text_33, _f.x_3 + 3, _f.y, 0);
    _f.y += 0x10;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2756, (int)text_buffer, 0xff);
    _f.text_16 = (int)text_buffer;
    _f.x_3 = draw_text(_f.text_16, _f.x_2, _f.y, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, FUN_0052a910(focus_car) + 0x2761, (int)title_buffer, 0xff);
    _f.title_2 = (int)title_buffer;
    draw_text(_f.title_2, _f.x_3 + 3, _f.y, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2757, (int)text_buffer, 0xff);
    _f.text_15 = (int)text_buffer;
    _f.x_3 = draw_text(_f.text_15, _f.x_5, _f.y, 0);
    text_colour = 0xb;
    _f.local_d8 = tyre_pressure_string(tyre_pressure_step(chassis[cars[focus_car].team][cars[focus_car].seat].tyre_pressure));
    LoadStringA(app_instance, _f.local_d8, (int)title_buffer, 0xff);
    _f.title = (int)title_buffer;
    draw_text(_f.title, _f.x_3 + 3, _f.y, 0);
    _f.y += 0x20;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2758, (int)text_buffer, 0xff);
    _f.text_14 = (int)text_buffer;
    draw_text(_f.text_14, _f.x_2, _f.y, 0);
    _f.tyres = (int)&cars[focus_car].tyres[cars[focus_car].tyre_set];
    _f.y += 0x10;
    LoadStringA(app_instance, 0x2759, (int)text_buffer, 0xff);
    _f.text_13 = (int)text_buffer;
    _f.x_3 = draw_text(_f.text_13, _f.x_2, _f.y, 0);
    text_colour = 0xb;
    if (*(char *)(car_incident + focus_car) == 0x47) {
        LoadStringA(app_instance, 0x3b6d, (int)text_buffer, 0xff);
        _f.text_12 = (int)text_buffer;
        draw_text(_f.text_12, _f.x_3 + 3, _f.y, 0);
    }
    else {
        if (cooling_is_good_enough(cars[focus_car].team, cars[focus_car].seat) != 0) {
            LoadStringA(app_instance, 0x275a, (int)text_buffer, 0xff);
            _f.text_11 = (int)text_buffer;
            draw_text(_f.text_11, _f.x_3 + 3, _f.y, 0);
        }
        else {
            LoadStringA(app_instance, 0x275b, (int)text_buffer, 0xff);
            _f.text_10 = (int)text_buffer;
            draw_text(_f.text_10, _f.x_3 + 3, _f.y, 0);
        }
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x275c, (int)text_buffer, 0xff);
    _f.text_9 = (int)text_buffer;
    _f.x_3 = draw_text(_f.text_9, _f.x_5, _f.y, 0);
    text_colour = 0xb;
    if (gearbox_is_strong_enough(cars[focus_car].team, cars[focus_car].seat, engines[teams[cars[focus_car].team].engine].horsepower) != 0) {
        LoadStringA(app_instance, 0x275a, (int)text_buffer, 0xff);
        _f.text_8 = (int)text_buffer;
        draw_text(_f.text_8, _f.x_3 + 3, _f.y, 0);
    }
    else {
        LoadStringA(app_instance, 0x275b, (int)text_buffer, 0xff);
        _f.text_7 = (int)text_buffer;
        draw_text(_f.text_7, _f.x_3 + 3, _f.y, 0);
    }
    _f.y += 0x10;
    _f.count = 0;
    _f.x = _f.count;
    for (_f.component = 0; _f.component <= 7; _f.component++) {
        if (component_has_choice(_f.component) != 0) {
            _f.local_d8 = draw_text(*(int *)(component_names + _f.component * 4), _f.x_2, (_f.count << 4) + _f.y, 0);
            if ((_f.local_d8 + 0) > _f.x) {
                _f.x = _f.local_d8;
            }
            _f.count++;
        }
    }
    text_colour = 0xa;
    _f.x += 0xa;
    for (_f.component = 0; _f.component <= 7; _f.component++) {
        if (component_has_choice(_f.component) != 0) {
            if (part_can_be_changed(cars[focus_car].team, cars[focus_car].seat, _f.component) != 0) {
                sprintf((int)&_f.text_33, (int)DAT_0071c534, *(short *)(_f.part + _f.component * 2 + 0x2e));
                draw_range_bar(_f.x, _f.y, 0x64, 0xe, 0x1e, 0xdc, 0, *(short *)(_f.part + _f.component * 2 + 0x2e), 0x64, 1);
            }
            else {
                LoadStringA(app_instance, 0x275d, (int)text_buffer, 0xff);
                _f.format_2 = (int)text_buffer;
                sprintf((int)&_f.text_33, _f.format_2);
            }
            draw_centred_text((int)&_f.text_33, _f.x + 0x32, _f.y, 0);
            _f.y += 0x10;
        }
    }
    _f.y -= 0xc0;
    _f.y += 0x20;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x275e, (int)text_buffer, 0xff);
    _f.text_6 = (int)text_buffer;
    draw_text(_f.text_6, 0x154, _f.y, 0);
    text_colour = 0xb;
    _f.y += 0x10;
    _f.count = 0;
    _f.x = _f.count;
    for (_f.component = 0xb; _f.component < 0x13; _f.component++) {
        if (component_has_choice(_f.component) != 0) {
            _f.local_d8 = draw_text(*(int *)(component_names + _f.component * 4), 0x154, (_f.count << 4) + _f.y, 0);
            if ((_f.local_d8 + 0) > _f.x) {
                _f.x = _f.local_d8;
            }
            _f.count++;
        }
    }
    text_colour = 0xa;
    _f.x += 0xa;
    for (_f.component = 0xb; _f.component < 0x13; _f.component++) {
        if (component_has_choice(_f.component) != 0) {
            if (part_can_be_changed(cars[focus_car].team, cars[focus_car].seat, _f.component) != 0) {
                sprintf((int)&_f.text_33, (int)DAT_0071c53c, *(short *)(_f.part + _f.component * 2 + 0x2e));
                draw_range_bar(_f.x, _f.y, 0x64, 0xe, 0x1e, 0xdc, 0, *(short *)(_f.part + _f.component * 2 + 0x2e), 0x64, 1);
            }
            else {
                LoadStringA(app_instance, 0x275d, (int)text_buffer, 0xff);
                _f.format = (int)text_buffer;
                sprintf((int)&_f.text_33, _f.format);
                draw_range_bar(_f.x, _f.y, 0x64, 0xe, 0x1e, 0xdc, 0, 0x64, 0x64, 1);
            }
            draw_centred_text((int)&_f.text_33, _f.x + 0x32, _f.y, 0);
            _f.y += 0x10;
        }
    }
    text_colour = 0xdc;
    _f.y = 0x168;
    LoadStringA(app_instance, 0x2777, (int)text_buffer, 0xff);
    _f.text_5 = (int)text_buffer;
    _f.x_2 = draw_text(_f.text_5, 0x32, _f.y + 0x10, 0) + 4;
    text_colour = 0xb;
    if (cars[focus_car].fuel_laps <= 2) {
        _f.y += 0x10;
        LoadStringA(app_instance, 0x2778, (int)text_buffer, 0xff);
        _f.text_4 = (int)text_buffer;
        draw_text(_f.text_4, _f.x_2, _f.y, 0);
    }
    if ((*(int *)(_f.part + 0x84) & 2) != 0) {
        _f.y += 0x10;
        LoadStringA(app_instance, 0x2779, (int)text_buffer, 0xff);
        _f.text_3 = (int)text_buffer;
        draw_text(_f.text_3, _f.x_2, _f.y, 0);
    }
    if ((*(int *)(_f.part + 0x84) & 0x10) != 0) {
        _f.y += 0x10;
        LoadStringA(app_instance, 0x277a, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        draw_text(_f.text_2, _f.x_2, _f.y, 0);
    }
    if (_f.y == 0x168) {
        _f.y += 0x10;
        LoadStringA(app_instance, weather_now + 0x21ca, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        draw_text(_f.text, _f.x_2, _f.y, 0);
    }
}
