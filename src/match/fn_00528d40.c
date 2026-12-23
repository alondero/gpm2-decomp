// MATCH: exact
// Oracle function at virtual address 0x00528d40.

#include "text.h"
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
extern char component_names[];
extern char tyre_names[];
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
extern int tyre_temperature_level();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_car_data_page(void)
{
#pragma pack(push, 1)
    struct {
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
    load_backdrop("dumgame.pcx", 0x104);
    draw_page_background(0x61);
    text_colour = 0xb;
    sprintf((int)&_f.text_33, load_text(0x274a), driver_name(cars[focus_car].driver));
    draw_text((int)&_f.text_33, _f.x_2, _f.y, 4);
    _f.y += 0xa;
    _f.y += 0x10;
    text_colour = 0xdc;
    _f.x_3 = draw_text(load_text(0x274b), _f.x_2, _f.y, 0);
    text_colour = 0xb;
    if ((cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) != 0) {
        _f.x_3 = draw_number(cars[focus_car].lap, _f.x_3 + 3, _f.y, 0);
    }
    else {
        _f.x_3 = draw_text(load_text(0x3b28), _f.x_3 + 3, _f.y, 0);
    }
    text_colour = 0xdc;
    _f.x_3 = draw_text(load_text(0x2784), _f.x_3 + 3, _f.y, 0);
    text_colour = 0xb;
    if ((cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) != 0) {
        _f.x_3 = draw_number(cars[focus_car].lap_target, _f.x_3 + 3, _f.y, 0);
    }
    else {
        _f.x_3 = draw_text(load_text(0x3b28), _f.x_3 + 3, _f.y, 0);
    }
    text_colour = 0xdc;
    _f.x_3 = draw_text(load_text(0x274c), _f.x_5, _f.y, 0);
    text_colour = 0xb;
    if ((cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) != 0) {
        sprintf((int)&_f.text_33, load_text(0x2783), cars[focus_car].fuel_laps);
    }
    else {
        strcpy((int)&_f.text_33, load_text(0x3b28));
    }
    draw_text((int)&_f.text_33, _f.x_3 + 3, _f.y, 0);
    text_colour = 0xdc;
    _f.number = next_pit_lap(focus_car);
    if (_f.number == -1) {
        _f.x_3 = draw_text(load_text(0x274e), _f.x_4, _f.y, 0);
    }
    else {
        _f.x_3 = draw_text(load_text(0x274d), _f.x_4, _f.y, 0);
    }
    text_colour = 0xb;
    if ((cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) != 0) {
        if (_f.number != -1) {
            draw_number(_f.number, _f.x_3 + 3, _f.y, 0);
        }
    }
    else {
        draw_text(load_text(0x3b28), _f.x_3 + 3, _f.y, 0);
    }
    _f.y += 0x10;
    text_colour = 0xdc;
    _f.x_3 = draw_text(load_text(0x274f), _f.x_2, _f.y, 0);
    sprintf((int)&_f.text_33, load_text(0x2785), cars[focus_car].race_hours, cars[focus_car].race_minutes, cars[focus_car].race_seconds, cars[focus_car].race_fraction);
    text_colour = 0xb;
    if ((cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) == 0) {
        strcpy((int)&_f.text_33, load_text(0x3b28));
    }
    draw_text((int)&_f.text_33, _f.x_3 + 3, _f.y, 0);
    text_colour = 0xdc;
    _f.x_3 = draw_text(load_text(0x2750), _f.x_5, _f.y, 0);
    text_colour = 0xb;
    if ((cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) != 0 && session_type == 5) {
        draw_number(cars[focus_car].position + 1, _f.x_3 + 3, _f.y, 0);
    }
    else {
        draw_text(load_text(0x3b28), _f.x_3 + 3, _f.y, 0);
    }
    _f.y += 0x20;
    text_colour = 0xdc;
    draw_text(load_text(0x2751), _f.x_2, _f.y, 0);
    _f.tyres = (int)&cars[focus_car].tyres[cars[focus_car].tyre_set];
    _f.y += 0x10;
    text_colour = 0xdc;
    _f.x_3 = draw_text(load_text(0x2752), _f.x_2, _f.y, 0);
    text_colour = 0xb;
    _f.x_3 = draw_text(*(int *)(tyre_names + *(unsigned char *)(_f.tyres) * 4), _f.x_3 + 3, _f.y, 0);
    text_colour = 0xdc;
    _f.x_3 = draw_text(load_text(0x2755), _f.x_5, _f.y, 0);
    text_colour = 0xb;
    sprintf((int)&_f.text_33, "%d %%", *(char *)(_f.tyres + 2));
    _f.x_3 = draw_text((int)&_f.text_33, _f.x_3 + 3, _f.y, 0);
    text_colour = 0xdc;
    if (*(char *)(_f.tyres + 2) < 0x14) {
        sprintf((int)&_f.text_33, load_text(0x2753), *(char *)(_f.tyres + 2));
    }
    else {
        if (*(char *)(_f.tyres + 2) < 0x28) {
            sprintf((int)&_f.text_33, load_text(0x2754), *(char *)(_f.tyres + 2));
        }
        else {
            _f.text_33 = 0;
        }
    }
    text_colour = 0xb;
    draw_text((int)&_f.text_33, _f.x_3 + 3, _f.y, 0);
    _f.y += 0x10;
    text_colour = 0xdc;
    _f.x_3 = draw_text(load_text(0x2756), _f.x_2, _f.y, 0);
    text_colour = 0xb;
    draw_text(load_title(tyre_temperature_level(focus_car) + 0x2761), _f.x_3 + 3, _f.y, 0);
    text_colour = 0xdc;
    _f.x_3 = draw_text(load_text(0x2757), _f.x_5, _f.y, 0);
    text_colour = 0xb;
    _f.local_d8 = tyre_pressure_string(tyre_pressure_step(chassis[cars[focus_car].team][cars[focus_car].seat].tyre_pressure));
    draw_text(load_title(_f.local_d8), _f.x_3 + 3, _f.y, 0);
    _f.y += 0x20;
    text_colour = 0xdc;
    draw_text(load_text(0x2758), _f.x_2, _f.y, 0);
    _f.tyres = (int)&cars[focus_car].tyres[cars[focus_car].tyre_set];
    _f.y += 0x10;
    _f.x_3 = draw_text(load_text(0x2759), _f.x_2, _f.y, 0);
    text_colour = 0xb;
    if (*(char *)(car_incident + focus_car) == 0x47) {
        draw_text(load_text(0x3b6d), _f.x_3 + 3, _f.y, 0);
    }
    else {
        if (cooling_is_good_enough(cars[focus_car].team, cars[focus_car].seat) != 0) {
            draw_text(load_text(0x275a), _f.x_3 + 3, _f.y, 0);
        }
        else {
            draw_text(load_text(0x275b), _f.x_3 + 3, _f.y, 0);
        }
    }
    text_colour = 0xdc;
    _f.x_3 = draw_text(load_text(0x275c), _f.x_5, _f.y, 0);
    text_colour = 0xb;
    if (gearbox_is_strong_enough(cars[focus_car].team, cars[focus_car].seat, engines[teams[cars[focus_car].team].engine].horsepower) != 0) {
        draw_text(load_text(0x275a), _f.x_3 + 3, _f.y, 0);
    }
    else {
        draw_text(load_text(0x275b), _f.x_3 + 3, _f.y, 0);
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
                sprintf((int)&_f.text_33, "%d%%", *(short *)(_f.part + _f.component * 2 + 0x2e));
                draw_range_bar(_f.x, _f.y, 0x64, 0xe, 0x1e, 0xdc, 0, *(short *)(_f.part + _f.component * 2 + 0x2e), 0x64, 1);
            }
            else {
                sprintf((int)&_f.text_33, load_text(0x275d));
            }
            draw_centred_text((int)&_f.text_33, _f.x + 0x32, _f.y, 0);
            _f.y += 0x10;
        }
    }
    _f.y -= 0xc0;
    _f.y += 0x20;
    text_colour = 0xdc;
    draw_text(load_text(0x275e), 0x154, _f.y, 0);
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
                sprintf((int)&_f.text_33, "%d%%", *(short *)(_f.part + _f.component * 2 + 0x2e));
                draw_range_bar(_f.x, _f.y, 0x64, 0xe, 0x1e, 0xdc, 0, *(short *)(_f.part + _f.component * 2 + 0x2e), 0x64, 1);
            }
            else {
                sprintf((int)&_f.text_33, load_text(0x275d));
                draw_range_bar(_f.x, _f.y, 0x64, 0xe, 0x1e, 0xdc, 0, 0x64, 0x64, 1);
            }
            draw_centred_text((int)&_f.text_33, _f.x + 0x32, _f.y, 0);
            _f.y += 0x10;
        }
    }
    text_colour = 0xdc;
    _f.y = 0x168;
    _f.x_2 = draw_text(load_text(0x2777), 0x32, _f.y + 0x10, 0) + 4;
    text_colour = 0xb;
    if (cars[focus_car].fuel_laps <= 2) {
        _f.y += 0x10;
        draw_text(load_text(0x2778), _f.x_2, _f.y, 0);
    }
    if ((*(int *)(_f.part + 0x84) & 2) != 0) {
        _f.y += 0x10;
        draw_text(load_text(0x2779), _f.x_2, _f.y, 0);
    }
    if ((*(int *)(_f.part + 0x84) & 0x10) != 0) {
        _f.y += 0x10;
        draw_text(load_text(0x277a), _f.x_2, _f.y, 0);
    }
    if (_f.y == 0x168) {
        _f.y += 0x10;
        draw_text(load_text(weather_now + 0x21ca), _f.x_2, _f.y, 0);
    }
}
