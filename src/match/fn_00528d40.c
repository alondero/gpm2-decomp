// MATCH: exact
// Oracle function at virtual address 0x00528d40.

#include "car.h"
#include "chassis.h"
#include "team.h"

extern short focus_car;
extern char weather_now;
extern char car_incident[];
extern unsigned char session_type;
extern char DAT_0069def2[];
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
extern int FUN_00457d80();
extern int FUN_00457e40();
extern int FUN_00467c90();
extern int FUN_0049d1f0();
extern int FUN_0049d290();
extern int FUN_004ce400();
extern int FUN_004ce4c0();
extern int FUN_0052a830();
extern int FUN_0052a910();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_car_data_page(void)
{
#pragma pack(push, 1)
    struct {
        int local_1b4;
        int local_1b0;
        int local_1ac;
        int local_1a8;
        int local_1a4;
        int local_1a0;
        int local_19c;
        int local_198;
        int local_194;
        int local_190;
        int local_18c;
        int local_188;
        int local_184;
        int local_180;
        int local_17c;
        int local_178;
        int local_174;
        int local_170;
        int local_16c;
        int local_168;
        int local_164;
        int local_160;
        int local_15c;
        int local_158;
        int local_154;
        int local_150;
        int local_14c;
        int local_148;
        int local_144;
        int local_140;
        int local_13c;
        int local_138;
        int local_134;
        int local_130;
        int local_12c;
        int local_128;
        int local_124;
        int local_120;
        int local_11c;
        int local_118;
        int local_114;
        int local_110;
        int local_10c;
        int local_108;
        int local_104;
        int local_100;
        int local_fc;
        int local_f8;
        int local_f4;
        int local_f0;
        int local_ec;
        int local_e8;
        int local_e4;
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        char local_cc;
        char pad_1[199];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_e0 = 0x32;
    _f.local_e4 = 0x3c;
    _f.local_4 = 0xc8;
    _f.local_d0 = 0x154;
    _f.local_e8 = (int)(chassis[cars[focus_car].team][cars[focus_car].seat].part);
    load_backdrop((int)DAT_0071c520, 0x104);
    draw_page_background(0x61);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x274a, (int)text_buffer, 0xff);
    _f.local_fc = (int)text_buffer;
    sprintf((int)&_f.local_cc, _f.local_fc, driver_name(cars[focus_car].driver));
    draw_text((int)&_f.local_cc, _f.local_e0, _f.local_e4, 4);
    _f.local_e4 += 0xa;
    _f.local_e4 += 0x10;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x274b, (int)text_buffer, 0xff);
    _f.local_100 = (int)text_buffer;
    _f.local_d4 = draw_text(_f.local_100, _f.local_e0, _f.local_e4, 0);
    text_colour = 0xb;
    if (cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) {
        _f.local_104 = 1;
    }
    else {
        _f.local_104 = 0;
    }
    if (_f.local_104 != 0) {
        _f.local_d4 = draw_number(cars[focus_car].lap, _f.local_d4 + 3, _f.local_e4, 0);
    }
    else {
        LoadStringA(app_instance, 0x3b28, (int)text_buffer, 0xff);
        _f.local_108 = (int)text_buffer;
        _f.local_d4 = draw_text(_f.local_108, _f.local_d4 + 3, _f.local_e4, 0);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2784, (int)text_buffer, 0xff);
    _f.local_10c = (int)text_buffer;
    _f.local_d4 = draw_text(_f.local_10c, _f.local_d4 + 3, _f.local_e4, 0);
    text_colour = 0xb;
    if (cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) {
        _f.local_110 = 1;
    }
    else {
        _f.local_110 = 0;
    }
    if (_f.local_110 != 0) {
        _f.local_d4 = draw_number(cars[focus_car].lap_target, _f.local_d4 + 3, _f.local_e4, 0);
    }
    else {
        LoadStringA(app_instance, 0x3b28, (int)text_buffer, 0xff);
        _f.local_114 = (int)text_buffer;
        _f.local_d4 = draw_text(_f.local_114, _f.local_d4 + 3, _f.local_e4, 0);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x274c, (int)text_buffer, 0xff);
    _f.local_118 = (int)text_buffer;
    _f.local_d4 = draw_text(_f.local_118, _f.local_4, _f.local_e4, 0);
    text_colour = 0xb;
    if (cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) {
        _f.local_11c = 1;
    }
    else {
        _f.local_11c = 0;
    }
    if (_f.local_11c != 0) {
        LoadStringA(app_instance, 0x2783, (int)text_buffer, 0xff);
        _f.local_120 = (int)text_buffer;
        sprintf((int)&_f.local_cc, _f.local_120, cars[focus_car].fuel_laps);
    }
    else {
        LoadStringA(app_instance, 0x3b28, (int)text_buffer, 0xff);
        _f.local_124 = (int)text_buffer;
        strcpy((int)&_f.local_cc, _f.local_124);
    }
    draw_text((int)&_f.local_cc, _f.local_d4 + 3, _f.local_e4, 0);
    text_colour = 0xdc;
    _f.local_dc = FUN_0052a830(focus_car);
    if (_f.local_dc == -1) {
        LoadStringA(app_instance, 0x274e, (int)text_buffer, 0xff);
        _f.local_128 = (int)text_buffer;
        _f.local_d4 = draw_text(_f.local_128, _f.local_d0, _f.local_e4, 0);
    }
    else {
        LoadStringA(app_instance, 0x274d, (int)text_buffer, 0xff);
        _f.local_12c = (int)text_buffer;
        _f.local_d4 = draw_text(_f.local_12c, _f.local_d0, _f.local_e4, 0);
    }
    text_colour = 0xb;
    if (cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) {
        _f.local_130 = 1;
    }
    else {
        _f.local_130 = 0;
    }
    if (_f.local_130 != 0) {
        if (_f.local_dc != -1) {
            draw_number(_f.local_dc, _f.local_d4 + 3, _f.local_e4, 0);
        }
    }
    else {
        LoadStringA(app_instance, 0x3b28, (int)text_buffer, 0xff);
        _f.local_134 = (int)text_buffer;
        draw_text(_f.local_134, _f.local_d4 + 3, _f.local_e4, 0);
    }
    _f.local_e4 += 0x10;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x274f, (int)text_buffer, 0xff);
    _f.local_138 = (int)text_buffer;
    _f.local_d4 = draw_text(_f.local_138, _f.local_e0, _f.local_e4, 0);
    LoadStringA(app_instance, 0x2785, (int)text_buffer, 0xff);
    _f.local_13c = (int)text_buffer;
    sprintf((int)&_f.local_cc, _f.local_13c, cars[focus_car].race_hours, cars[focus_car].race_minutes, cars[focus_car].race_seconds, cars[focus_car].race_fraction);
    text_colour = 0xb;
    if (cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) {
        _f.local_140 = 1;
    }
    else {
        _f.local_140 = 0;
    }
    if (_f.local_140 == 0) {
        LoadStringA(app_instance, 0x3b28, (int)text_buffer, 0xff);
        _f.local_144 = (int)text_buffer;
        strcpy((int)&_f.local_cc, _f.local_144);
    }
    draw_text((int)&_f.local_cc, _f.local_d4 + 3, _f.local_e4, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2750, (int)text_buffer, 0xff);
    _f.local_148 = (int)text_buffer;
    _f.local_d4 = draw_text(_f.local_148, _f.local_4, _f.local_e4, 0);
    text_colour = 0xb;
    if (cars[focus_car].status == session_type || cars[focus_car].status == session_type + 0x14) {
        _f.local_14c = 1;
    }
    else {
        _f.local_14c = 0;
    }
    if (_f.local_14c != 0 && session_type == 5) {
        draw_number(cars[focus_car].position + 1, _f.local_d4 + 3, _f.local_e4, 0);
    }
    else {
        LoadStringA(app_instance, 0x3b28, (int)text_buffer, 0xff);
        _f.local_150 = (int)text_buffer;
        draw_text(_f.local_150, _f.local_d4 + 3, _f.local_e4, 0);
    }
    _f.local_e4 += 0x20;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2751, (int)text_buffer, 0xff);
    _f.local_154 = (int)text_buffer;
    draw_text(_f.local_154, _f.local_e0, _f.local_e4, 0);
    _f.local_f8 = (int)&cars[focus_car].tyres[cars[focus_car].tyre_set];
    _f.local_e4 += 0x10;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2752, (int)text_buffer, 0xff);
    _f.local_158 = (int)text_buffer;
    _f.local_d4 = draw_text(_f.local_158, _f.local_e0, _f.local_e4, 0);
    text_colour = 0xb;
    _f.local_d4 = draw_text(*(int *)(DAT_0071da18 + *(unsigned char *)(_f.local_f8) * 4), _f.local_d4 + 3, _f.local_e4, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2755, (int)text_buffer, 0xff);
    _f.local_15c = (int)text_buffer;
    _f.local_d4 = draw_text(_f.local_15c, _f.local_4, _f.local_e4, 0);
    text_colour = 0xb;
    sprintf((int)&_f.local_cc, (int)DAT_0071c52c, *(char *)(_f.local_f8 + 2));
    _f.local_d4 = draw_text((int)&_f.local_cc, _f.local_d4 + 3, _f.local_e4, 0);
    text_colour = 0xdc;
    if (*(char *)(_f.local_f8 + 2) < 0x14) {
        LoadStringA(app_instance, 0x2753, (int)text_buffer, 0xff);
        _f.local_160 = (int)text_buffer;
        sprintf((int)&_f.local_cc, _f.local_160, *(char *)(_f.local_f8 + 2));
    }
    else {
        if (*(char *)(_f.local_f8 + 2) < 0x28) {
            LoadStringA(app_instance, 0x2754, (int)text_buffer, 0xff);
            _f.local_164 = (int)text_buffer;
            sprintf((int)&_f.local_cc, _f.local_164, *(char *)(_f.local_f8 + 2));
        }
        else {
            _f.local_cc = 0;
        }
    }
    text_colour = 0xb;
    draw_text((int)&_f.local_cc, _f.local_d4 + 3, _f.local_e4, 0);
    _f.local_e4 += 0x10;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2756, (int)text_buffer, 0xff);
    _f.local_168 = (int)text_buffer;
    _f.local_d4 = draw_text(_f.local_168, _f.local_e0, _f.local_e4, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, FUN_0052a910(focus_car) + 0x2761, (int)title_buffer, 0xff);
    _f.local_16c = (int)title_buffer;
    draw_text(_f.local_16c, _f.local_d4 + 3, _f.local_e4, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2757, (int)text_buffer, 0xff);
    _f.local_170 = (int)text_buffer;
    _f.local_d4 = draw_text(_f.local_170, _f.local_4, _f.local_e4, 0);
    text_colour = 0xb;
    _f.local_d8 = FUN_00457e40(FUN_00457d80(chassis[cars[focus_car].team][cars[focus_car].seat].tyre_pressure));
    LoadStringA(app_instance, _f.local_d8, (int)title_buffer, 0xff);
    _f.local_174 = (int)title_buffer;
    draw_text(_f.local_174, _f.local_d4 + 3, _f.local_e4, 0);
    _f.local_e4 += 0x20;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2758, (int)text_buffer, 0xff);
    _f.local_178 = (int)text_buffer;
    draw_text(_f.local_178, _f.local_e0, _f.local_e4, 0);
    _f.local_f8 = (int)&cars[focus_car].tyres[cars[focus_car].tyre_set];
    _f.local_e4 += 0x10;
    LoadStringA(app_instance, 0x2759, (int)text_buffer, 0xff);
    _f.local_17c = (int)text_buffer;
    _f.local_d4 = draw_text(_f.local_17c, _f.local_e0, _f.local_e4, 0);
    text_colour = 0xb;
    if (*(char *)(car_incident + focus_car) == 0x47) {
        LoadStringA(app_instance, 0x3b6d, (int)text_buffer, 0xff);
        _f.local_180 = (int)text_buffer;
        draw_text(_f.local_180, _f.local_d4 + 3, _f.local_e4, 0);
    }
    else {
        if (FUN_0049d290(cars[focus_car].team, cars[focus_car].seat) != 0) {
            LoadStringA(app_instance, 0x275a, (int)text_buffer, 0xff);
            _f.local_184 = (int)text_buffer;
            draw_text(_f.local_184, _f.local_d4 + 3, _f.local_e4, 0);
        }
        else {
            LoadStringA(app_instance, 0x275b, (int)text_buffer, 0xff);
            _f.local_188 = (int)text_buffer;
            draw_text(_f.local_188, _f.local_d4 + 3, _f.local_e4, 0);
        }
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x275c, (int)text_buffer, 0xff);
    _f.local_18c = (int)text_buffer;
    _f.local_d4 = draw_text(_f.local_18c, _f.local_4, _f.local_e4, 0);
    text_colour = 0xb;
    if (FUN_0049d1f0(cars[focus_car].team, cars[focus_car].seat, *(short *)(DAT_0069def2 + (teams[cars[focus_car].team].engine << 5))) != 0) {
        LoadStringA(app_instance, 0x275a, (int)text_buffer, 0xff);
        _f.local_190 = (int)text_buffer;
        draw_text(_f.local_190, _f.local_d4 + 3, _f.local_e4, 0);
    }
    else {
        LoadStringA(app_instance, 0x275b, (int)text_buffer, 0xff);
        _f.local_194 = (int)text_buffer;
        draw_text(_f.local_194, _f.local_d4 + 3, _f.local_e4, 0);
    }
    _f.local_e4 += 0x10;
    _f.local_f4 = 0;
    _f.local_ec = _f.local_f4;
    for (_f.local_f0 = 0; _f.local_f0 <= 7; _f.local_f0++) {
        if (FUN_004ce4c0(_f.local_f0) != 0) {
            _f.local_d8 = draw_text(*(int *)(component_names + _f.local_f0 * 4), _f.local_e0, (_f.local_f4 << 4) + _f.local_e4, 0);
            if ((_f.local_d8 + 0) > _f.local_ec) {
                _f.local_ec = _f.local_d8;
            }
            _f.local_f4++;
        }
    }
    text_colour = 0xa;
    _f.local_ec += 0xa;
    for (_f.local_f0 = 0; _f.local_f0 <= 7; _f.local_f0++) {
        if (FUN_004ce4c0(_f.local_f0) != 0) {
            if (FUN_004ce400(cars[focus_car].team, cars[focus_car].seat, _f.local_f0) != 0) {
                sprintf((int)&_f.local_cc, (int)DAT_0071c534, *(short *)(_f.local_e8 + _f.local_f0 * 2 + 0x2e));
                FUN_00467c90(_f.local_ec, _f.local_e4, 0x64, 0xe, 0x1e, 0xdc, 0, *(short *)(_f.local_e8 + _f.local_f0 * 2 + 0x2e), 0x64, 1);
            }
            else {
                LoadStringA(app_instance, 0x275d, (int)text_buffer, 0xff);
                _f.local_198 = (int)text_buffer;
                sprintf((int)&_f.local_cc, _f.local_198);
            }
            draw_centred_text((int)&_f.local_cc, _f.local_ec + 0x32, _f.local_e4, 0);
            _f.local_e4 += 0x10;
        }
    }
    _f.local_e4 -= 0xc0;
    _f.local_e4 += 0x20;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x275e, (int)text_buffer, 0xff);
    _f.local_19c = (int)text_buffer;
    draw_text(_f.local_19c, 0x154, _f.local_e4, 0);
    text_colour = 0xb;
    _f.local_e4 += 0x10;
    _f.local_f4 = 0;
    _f.local_ec = _f.local_f4;
    for (_f.local_f0 = 0xb; _f.local_f0 < 0x13; _f.local_f0++) {
        if (FUN_004ce4c0(_f.local_f0) != 0) {
            _f.local_d8 = draw_text(*(int *)(component_names + _f.local_f0 * 4), 0x154, (_f.local_f4 << 4) + _f.local_e4, 0);
            if ((_f.local_d8 + 0) > _f.local_ec) {
                _f.local_ec = _f.local_d8;
            }
            _f.local_f4++;
        }
    }
    text_colour = 0xa;
    _f.local_ec += 0xa;
    for (_f.local_f0 = 0xb; _f.local_f0 < 0x13; _f.local_f0++) {
        if (FUN_004ce4c0(_f.local_f0) != 0) {
            if (FUN_004ce400(cars[focus_car].team, cars[focus_car].seat, _f.local_f0) != 0) {
                sprintf((int)&_f.local_cc, (int)DAT_0071c53c, *(short *)(_f.local_e8 + _f.local_f0 * 2 + 0x2e));
                FUN_00467c90(_f.local_ec, _f.local_e4, 0x64, 0xe, 0x1e, 0xdc, 0, *(short *)(_f.local_e8 + _f.local_f0 * 2 + 0x2e), 0x64, 1);
            }
            else {
                LoadStringA(app_instance, 0x275d, (int)text_buffer, 0xff);
                _f.local_1a0 = (int)text_buffer;
                sprintf((int)&_f.local_cc, _f.local_1a0);
                FUN_00467c90(_f.local_ec, _f.local_e4, 0x64, 0xe, 0x1e, 0xdc, 0, 0x64, 0x64, 1);
            }
            draw_centred_text((int)&_f.local_cc, _f.local_ec + 0x32, _f.local_e4, 0);
            _f.local_e4 += 0x10;
        }
    }
    text_colour = 0xdc;
    _f.local_e4 = 0x168;
    LoadStringA(app_instance, 0x2777, (int)text_buffer, 0xff);
    _f.local_1a4 = (int)text_buffer;
    _f.local_e0 = draw_text(_f.local_1a4, 0x32, _f.local_e4 + 0x10, 0) + 4;
    text_colour = 0xb;
    if (cars[focus_car].fuel_laps <= 2) {
        _f.local_e4 += 0x10;
        LoadStringA(app_instance, 0x2778, (int)text_buffer, 0xff);
        _f.local_1a8 = (int)text_buffer;
        draw_text(_f.local_1a8, _f.local_e0, _f.local_e4, 0);
    }
    if ((*(int *)(_f.local_e8 + 0x84) & 2) != 0) {
        _f.local_e4 += 0x10;
        LoadStringA(app_instance, 0x2779, (int)text_buffer, 0xff);
        _f.local_1ac = (int)text_buffer;
        draw_text(_f.local_1ac, _f.local_e0, _f.local_e4, 0);
    }
    if ((*(int *)(_f.local_e8 + 0x84) & 0x10) != 0) {
        _f.local_e4 += 0x10;
        LoadStringA(app_instance, 0x277a, (int)text_buffer, 0xff);
        _f.local_1b0 = (int)text_buffer;
        draw_text(_f.local_1b0, _f.local_e0, _f.local_e4, 0);
    }
    if (_f.local_e4 == 0x168) {
        _f.local_e4 += 0x10;
        LoadStringA(app_instance, weather_now + 0x21ca, (int)text_buffer, 0xff);
        _f.local_1b4 = (int)text_buffer;
        draw_text(_f.local_1b4, _f.local_e0, _f.local_e4, 0);
    }
}
