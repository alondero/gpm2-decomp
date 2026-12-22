// MATCH: exact
// Oracle function at virtual address 0x0048b350.

#include "part.h"
#include "result.h"
#include "track.h"
#include "window.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern char no_key_action[];
extern char draw_race_page[];
extern char DAT_0050beb0[];
extern int network_player;
extern int network_mode;
extern int DAT_0058abe0;
extern char DAT_00638a32;
extern char DAT_00638a33;
extern int DAT_00638ba8;
extern char grid_slots[];
extern short focus_car;
extern short DAT_00645dd8;
extern char DAT_00645de0[];
extern char weather_now;
extern char DAT_00647430[];
extern short DAT_0064745a;
extern short first_finisher;
extern char car_incident[];
extern char DAT_006510d1;
extern short DAT_006510d2;
extern char DAT_006510e0[];
extern int DAT_0065123c;
extern char DAT_00651254[];
extern char DAT_00651258[];
extern char DAT_0065125a[];
extern char DAT_0065125c[];
extern int DAT_00651474;
extern char DAT_00651480[];
extern short DAT_00651596;
extern char DAT_006515b8[];
extern char DAT_006515ba[];
extern short DAT_00651b0c;
extern char DAT_00651b10[];
extern unsigned char DAT_00661100;
extern short DAT_00661208;
extern char DAT_00661210[];
extern short DAT_0066d1ac;
extern char DAT_0066d1c0;
extern char DAT_0066d1c1;
extern char DAT_0066d1c2;
extern char DAT_0066d1c3;
extern char DAT_0066d1c4;
extern char DAT_0066d1c5;
extern char DAT_0066d1c6;
extern char DAT_0066d1c7;
extern char DAT_0066d1c8;
extern char DAT_0066d1c9;
extern char DAT_0066d1ca;
extern char DAT_0066d1cb;
extern char DAT_0066d1cc;
extern char DAT_0066d200[];
extern int DAT_0066d258;
extern int DAT_0066d25c;
extern unsigned char DAT_0066d260;
extern char DAT_0066d261;
extern short DAT_0066d266;
extern short car_count;
extern short track_points;
extern char target_weather;
extern unsigned short DAT_0066d3bc;
extern unsigned char DAT_0066d3d0;
extern short race_view_on;
extern unsigned char session_type;
extern short DAT_0066de62;
extern int DAT_0066de70;
extern char DAT_0066e4e0[];
extern unsigned short race_flags;
extern char track_path[];
extern char DAT_00678a02[];
extern int DAT_0067d820;
extern short DAT_0067d82c;
extern short DAT_0067d82e;
extern short DAT_0067d830;
extern short two_cars_view_on;
extern char race_page_open;
extern char DAT_006811a2[];
extern char DAT_006811a4[];
extern char DAT_006811a6[];
extern char DAT_006811aa[];
extern char DAT_0069eb30[];
extern char DAT_0069eb3b[];
extern char DAT_0069ec12[];
extern char DAT_0069f2a6[];
extern short DAT_006ac454;
extern unsigned char DAT_006ac4b8;
extern char DAT_006adb20[];
extern char DAT_006adb29[];
extern char DAT_006adb2c[];
extern char DAT_006adb30[];
extern char DAT_006adb32[];
extern char DAT_006adb34[];
extern char DAT_006adb40[];
extern char DAT_006adb42[];
extern char DAT_006adb44[];
extern char DAT_006adb5a[];
extern char DAT_006adb8a[];
extern char DAT_006adb8b[];
extern short DAT_006b1cb2;
extern char DAT_006b2254[];
extern char points_for_place[];
extern short DAT_006b37dc;
extern unsigned char stages_to_play;
extern char DAT_006b4780[];
extern char DAT_006b47ae[];
extern char DAT_006b47fa[];
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern short track_number;
extern int DAT_0071877c;
extern int DAT_00718780;
extern int DAT_007191ec;
extern int FUN_00403710();
extern int driver_name();
extern int draw_picture();
extern int show_area();
extern int part_name();
extern int FUN_00481230();
extern int FUN_004816a0();
extern int FUN_004816f0();
extern int FUN_00481790();
extern int update_race_panel();
extern int FUN_00486220();
extern int stop_race_clock();
extern int FUN_004877e0();
extern int FUN_00489940();
extern int FUN_00489aa0();
extern int FUN_00489dd0();
extern int FUN_00494020();
extern int FUN_004940e0();
extern int FUN_00494890();
extern int FUN_00495a20();
extern int FUN_004972e0();
extern int FUN_0049a8f0();
extern int FUN_0049aa90();
extern int FUN_0049b730();
extern int restore_area();
extern int FUN_0049de50();
extern int car_in_place();
extern int FUN_004a10c0();
extern int FUN_004a1580();
extern int FUN_004a1b80();
extern int team_car();
extern int FUN_004a2050();
extern int FUN_004a8f00();
extern int show_qualifying_times_page();
extern int FUN_004a9060();
extern int FUN_004a9310();
extern int FUN_004ab2b0();
extern int FUN_004abad0();
extern int FUN_004abcf0();
extern int FUN_004abdd0();
extern int FUN_004abed0();
extern int save_or_load();
extern int play_commentary();
extern int FUN_004ce1c0();
extern int FUN_004f54e0();
extern int redraw_window();
extern int find_window();
extern int FUN_004f5fd0();
extern int FUN_004f6bb0();
extern int push_window();
extern int pop_window();
extern int FUN_004f8970();
extern int FUN_004fc400();
extern int FUN_0050beb0();
extern int FUN_0050bf00();
extern int FUN_0050c940();
extern int FUN_005115b0();
extern int FUN_005126f0();
extern int FUN_00513300();
extern int show_tv_report_panel();
extern int FUN_0051dff0();
extern int FUN_0051ed70();
extern int FUN_005209f0();
extern int FUN_00520e30();
extern int FUN_00520e50();
extern int FUN_005221f0();
extern int FUN_00523930();
extern int FUN_005272f0();
extern int FUN_00528030();
extern int FUN_00528050();
extern int FUN_00528070();
extern int FUN_00528120();
extern int FUN_0052e690();
extern int FUN_0052e910();
extern int FUN_00531890();
extern int FUN_00531b00();
extern int send_race_action();
extern int FUN_005329d0();
extern int FUN_00533bf0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memcpy();
extern int memset();
extern int rand();
extern int sprintf();

void race_step(void)
{
#pragma pack(push, 1)
    struct {
        int local_814;
        int local_810;
        int local_80c;
        int local_808;
        int local_804;
        int local_800;
        short local_7fc;
        char pad_1[2];
        int local_7f8;
        int local_7f4;
        int local_7f0;
        int local_7ec;
        int local_7e8;
        int local_7e4;
        short local_7e0;
        char pad_2[2];
        char local_7dc[4];
        int local_7d8;
        char local_7d4[20];
        int local_7c0;
        int local_7bc;
        int local_7b8;
        int local_7b4;
        int local_7b0;
        int local_7ac;
        int local_7a8;
        int local_7a4;
        int local_7a0;
        int local_79c;
        int local_798;
        int local_794;
        int local_790;
        char local_78c;
        char pad_3[3];
        int local_788;
        int local_784;
        int local_780;
        int local_77c;
        int local_778;
        int local_774;
        int local_770;
        char local_76c[2];
        short local_76a;
        int local_768;
        int local_764;
        int local_760;
        int local_75c;
        int local_758;
        int local_754;
        int local_750;
        int local_74c;
        int local_748;
        int local_744;
        int local_740;
        char local_73c[4];
        char local_738[4];
        char local_734[4];
        char local_730[4];
        char local_72c[4];
        char local_728[1420];
        int local_19c;
        int local_198;
        char local_194;
        char pad_4[3];
        int local_190;
        char local_18c[200];
        int local_c4;
        int local_c0;
        int local_bc;
        int local_b8;
        char local_b4;
        char pad_5[3];
        int local_b0;
        int local_ac;
        int local_a8;
        int local_a4;
        char local_a0[156];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_780 = 0;
    _f.local_190 = 0;
    _f.local_a8 = car_count;
    _f.local_740 = 0;
    push_window(0);
    FUN_00528030();
    if (session_type == 5) {
        _f.local_b0 = 0x1a;
    }
    else {
        _f.local_b0 = car_count;
    }
    FUN_004816a0();
    FUN_00520e30();
    if (race_view_on != 0) {
        _f.local_744 = DAT_00661100 - 3 >> 1;
    }
    else {
        if (two_cars_view_on != 0) {
            _f.local_744 = 0x14;
        }
        else {
            _f.local_744 = 0x1e;
        }
    }
    if (network_mode != 0 && session_type == 2 && race_view_on == 0) {
        goto LAB_0048b44c;
    }
LAB_0048b44c:
    ;
    DAT_006510d1 = 0;
    DAT_00638a33 = 0xff;
    DAT_0066d261 = 0xff;
    _f.local_780 = 0;
    _f.local_190 = _f.local_780;
    _f.local_a8 = car_count;
    FUN_004f6bb0(focus_car, 1);
    if (race_view_on != 0) {
        _f.local_754 = 0;
        for (_f.local_780 = 0; (car_count + 0) > _f.local_780; _f.local_780++) {
            *(int *)(_f.local_a0 + _f.local_780 * 4) = cars[_f.local_780].track_position;
            *(int *)(_f.local_73c + _f.local_754 * 0x18) = cars[_f.local_780].x;
            _f.local_74c = *(int *)(_f.local_73c + _f.local_754 * 0x18);
            *(int *)(_f.local_738 + _f.local_754 * 0x18) = cars[_f.local_780].y;
            _f.local_758 = *(int *)(_f.local_738 + _f.local_754 * 0x18);
            *(int *)(_f.local_730 + _f.local_754 * 0x18) = _f.local_74c + 0xc;
            *(int *)(_f.local_72c + _f.local_754 * 0x18) = _f.local_758 + 0xc;
            if (_f.local_74c > 0 && _f.local_758 > 0 && _f.local_74c < 0x278 && _f.local_758 < 0x193) {
                restore_area(_f.local_74c, _f.local_758, 8, 8);
            }
            _f.local_754++;
        }
    }
    do {
        DAT_0066d3bc++;
        if (session_type != 5 && session_type != 4 && DAT_00651596 != 0 && (DAT_0067d82c < 8 || race_view_on == 0)) {
            _f.local_7e0 = DAT_00651b0c;
            DAT_00651b0c--;
            if (_f.local_7e0 <= 0) {
                DAT_00651b0c = DAT_00651596;
                FUN_00489aa0(DAT_0064745a, DAT_006510d2);
                FUN_00489dd0(DAT_0064745a, DAT_006510d2);
                if (race_view_on == 0) {
                    _f.local_780 = team_car(DAT_0064745a, DAT_006510d2);
                    if ((focus_car + 0) != _f.local_780) {
                        FUN_0050c940(_f.local_780, 0x14);
                    }
                }
                if (DAT_0064745a == 1) {
                    _f.local_79c = 0;
                    _f.local_7a8 = 0;
                    _f.local_7a0 = -1;
                    _f.local_798 = DAT_006510d2;
                    _f.local_7a4 = teams[DAT_006510d2].position;
                    if (*(unsigned char *)(DAT_00651b10 + DAT_0066d266) == DAT_006510d2) {
                        DAT_0066d266++;
                    }
                    DAT_006510d2 = *(unsigned char *)(DAT_00651b10 + DAT_0066d266);
                    DAT_0066d266++;
                    if ((DAT_0066d1ac + 0) < DAT_0066d266) {
                        if ((race_flags & 8) == 0 && race_view_on != 0 && session_type == 2) {
                            play_commentary(0x49, 0, 0xc, 0, 0, 0, 0);
                            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                            _f.local_7e4 = (int)title_buffer;
                            LoadStringA(app_instance, 0x2417, (int)text_buffer, 0xff);
                            _f.local_7e8 = (int)text_buffer;
                            FUN_00531b00(main_window, _f.local_7e8, _f.local_7e4, 0);
                        }
                        DAT_00651474 = 1;
                        DAT_00651596 = 0;
                        if (network_mode != 0 && session_type == 2 && network_player == 0) {
                            FUN_004a9310();
                        }
                    }
                    else {
                        DAT_0064745a = 0;
                        update_race_panel(0x200, 1);
                    }
                }
                else {
                    DAT_0064745a = 1;
                }
            }
        }
        DAT_0067d830 = 0;
        DAT_00638a32 = 0;
        if ((race_flags & 8) == 0 && DAT_00651474 != 0 && ++DAT_00651474 >= 0x1770) {
            stop_race_clock();
            FUN_00494020();
            race_page_open = 0;
            if (network_mode != 0 && (network_mode == 0x63 || network_mode == 1)) {
            }
            else {
                LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                _f.local_7ec = (int)title_buffer;
                LoadStringA(app_instance, 0x2418, (int)text_buffer, 0xff);
                _f.local_7f0 = (int)text_buffer;
                FUN_00531b00(main_window, _f.local_7f0, _f.local_7ec, 0);
            }
            stop_race_clock();
            FUN_004a2050((int)no_key_action, 0);
            FUN_004f8970();
            if (session_type == 2) {
                show_qualifying_times_page(0);
                FUN_004a8f00();
            }
            else {
                FUN_0050beb0();
            }
            return;
        }
        if ((race_flags & 8) != 0 || session_type != 5) {
            for (_f.local_780 = 0; (car_count + 0) > _f.local_780; _f.local_780++) {
                *(short *)(DAT_0066d200 + _f.local_780 * 2) = (char)_f.local_780;
            }
        }
        for (_f.local_780 = 0; (car_count + 0) > _f.local_780; _f.local_780++) {
            if (cars[_f.local_780].status >= 8) {
                continue;
            }
            if (cars[_f.local_780].state == 0x87) {
                continue;
            }
            if (cars[_f.local_780].state == 0x82) {
                continue;
            }
            if (cars[_f.local_780].state == 0x8d) {
                continue;
            }
            if (cars[_f.local_780].state == 0x13) {
                continue;
            }
            if (cars[_f.local_780].state == 0x8e) {
                continue;
            }
            if (cars[_f.local_780].lane_marker == 0x3e8) {
                DAT_00638a32++;
            }
            DAT_0067d830++;
        }
        DAT_0067d82c = DAT_0067d830;
        if (DAT_0067d830 == 0 && (race_flags & 8) != 0) {
            FUN_004f8970();
            FUN_004fc400(0);
            return;
        }
        if (DAT_0067d830 == 0 && race_view_on == 0 && session_type == 2 && DAT_00651474 > 0x3c) {
            stop_race_clock();
            race_page_open = 0;
            FUN_00494020();
            if (network_mode != 0 && (network_mode == 0x63 || network_mode == 1)) {
            }
            else {
                LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                _f.local_7f4 = (int)title_buffer;
                LoadStringA(app_instance, 0x2418, (int)text_buffer, 0xff);
                _f.local_7f8 = (int)text_buffer;
                FUN_00531b00(main_window, _f.local_7f8, _f.local_7f4, 0);
            }
            stop_race_clock();
            FUN_004f8970();
            FUN_004a8f00();
            return;
        }
        if (session_type == 5 && (DAT_0067d830 == 0 || first_finisher != -1)) {
            stop_race_clock();
            race_flags = race_flags | 0x20;
            FUN_004f8970();
            FUN_0050bf00();
            return;
        }
        if (DAT_0067d830 == 0 && session_type == 4) {
            stop_race_clock();
            FUN_004f8970();
            FUN_004a2050((int)DAT_0050beb0, 0);
            if (((unsigned int)stages_to_play >> 4 & 1) != 0) {
                FUN_00486220();
            }
            return;
        }
        if (session_type == 4) {
            FUN_004abcf0(0xf);
        }
        else {
            if (session_type == 2 && DAT_0066d1ca == 0 && DAT_007191ec == 0) {
                play_commentary(0x49, 0, 1, 0, 0, 0, 0);
                DAT_0066d1ca = 1;
            }
        }
        if (session_type == 2 && DAT_0066d1ac >> 1 < DAT_0066d266 && DAT_0066d1cb < 5) {
            if (DAT_0065123c >= 6 && rand() * 0xc8 / 0x7fff == 0) {
                DAT_0065123c = 0;
                DAT_0066d1cb++;
            }
            else {
                FUN_004abcf0(6);
            }
        }
        if (session_type == 5 && DAT_007191ec == 0 && DAT_0067d830 > 5 && DAT_0066d1cc < 2) {
            _f.local_780 = DAT_0067d830 - 3;
            if (_f.local_780 > 0xf) {
                _f.local_780 = 0xf;
            }
            if (DAT_0066d1cc == 0 && rand() * 0xc8 / 0x7fff == 0) {
                DAT_0065123c = 0;
                DAT_0066d1cc = 1;
            }
            else {
                if (DAT_0066d1cc == 1) {
                    FUN_004abdd0(_f.local_780);
                }
            }
        }
        memset((int)DAT_00647430, 0, 0x27);
        FUN_004abed0();
        if (session_type != 5) {
            for (_f.local_770 = 0; _f.local_b0 > _f.local_770; _f.local_770++) {
                cars[_f.local_780].position = _f.local_770;
            }
        }
        for (_f.local_770 = 0; _f.local_b0 > _f.local_770; _f.local_770++) {
            _f.local_780 = *(short *)(DAT_00651480 + _f.local_770 * 2);
            if (_f.local_780 >= 0x27 || _f.local_780 < 0) {
                continue;
            }
            if (*(char *)(DAT_00647430 + _f.local_780) == 1) {
                continue;
            }
            else {
                *(char *)(DAT_00647430 + _f.local_780) = 1;
            }
            if (cars[_f.local_780].status >= 8) {
                continue;
            }
            if (cars[_f.local_780].state == 0x87) {
                continue;
            }
            if (cars[_f.local_780].state == 0x82) {
                continue;
            }
            if (cars[_f.local_780].state == 0x8d) {
                continue;
            }
            if (cars[_f.local_780].state == 0x13) {
                continue;
            }
            if (cars[_f.local_780].state == 0x8e) {
                continue;
            }
            if (_f.local_780 == 0 && rand() * 0x4e20 / 0x7fff == 0) {
                FUN_004abad0();
            }
            FUN_00523930(_f.local_780);
            _f.local_750 = (int)&cars[_f.local_780];
            _f.local_764 = (int)&cars[_f.local_780].y;
            _f.local_b4 = 0;
            cars[_f.local_780].lap_fraction = cars[_f.local_780].lap_fraction / 0x64;
            (cars[_f.local_780].lap_fraction)++;
            if (cars[_f.local_780].lap_fraction >= 0xa) {
                cars[_f.local_780].lap_fraction = 0;
                if (cars[_f.local_780].state == 0x8f && (cars[_f.local_780].lap_fraction >= 2 || cars[_f.local_780].lap_seconds != 0)) {
                    cars[_f.local_780].state = 0x82;
                    cars[_f.local_780].status = cars[_f.local_780].status + 0x14;
                    *(char *)(car_incident + _f.local_780) = 0xe;
                    FUN_005126f0(_f.local_780, _f.local_780, 0x67, 0);
                    if (network_mode != 0) {
                        send_race_action(1, _f.local_780, 0x70, cars[_f.local_780].state, cars[_f.local_780].status);
                    }
                    continue;
                }
                (cars[_f.local_780].lap_seconds)++;
                if (cars[_f.local_780].lap_seconds >= 0x3c) {
                    cars[_f.local_780].lap_seconds = 0;
                    (cars[_f.local_780].lap_minutes)++;
                    if (cars[_f.local_780].lap_minutes >= 0x3c) {
                        cars[_f.local_780].lap_minutes = 0;
                        (cars[_f.local_780].lap_hours)++;
                    }
                    if (cars[_f.local_780].lap_minutes > 0 && cars[_f.local_780].lap == 0 && session_type == 5) {
                        cars[_f.local_780].lap = 1;
                        race_times[_f.local_780].laps = cars[_f.local_780].lap;
                        race_times[_f.local_780].minutes = cars[_f.local_780].lap_minutes;
                        race_times[_f.local_780].seconds = cars[_f.local_780].lap_seconds;
                        race_times[_f.local_780].fraction = cars[_f.local_780].lap_fraction;
                        cars[_f.local_780].state = 0x82;
                        cars[_f.local_780].status = cars[_f.local_780].status + 0x14;
                        *(char *)(car_incident + _f.local_780) = 0x47;
                        FUN_005126f0(_f.local_780, _f.local_780, 0x67, 0);
                        if (network_mode != 0) {
                            send_race_action(1, _f.local_780, 0x70, cars[_f.local_780].state, cars[_f.local_780].status);
                        }
                        continue;
                    }
                    if (cars[_f.local_780].lap_minutes > 4) {
                        cars[_f.local_780].state = 0x82;
                        cars[_f.local_780].status = cars[_f.local_780].status + 0x14;
                        *(char *)(car_incident + _f.local_780) = 1;
                        FUN_005126f0(_f.local_780, _f.local_780, 0x67, 0);
                        if (network_mode != 0) {
                            send_race_action(1, _f.local_780, 0x70, cars[_f.local_780].state, cars[_f.local_780].status);
                        }
                        continue;
                    }
                }
            }
            else {
                if (cars[_f.local_780].lap_fraction == 5) {
                    _f.local_b4 = 1;
                }
            }
            _f.local_794 = rand() * 0x5a / 0x7fff;
            cars[_f.local_780].lap_fraction = cars[_f.local_780].lap_fraction * 0x64 + _f.local_794;
            cars[_f.local_780].race_fraction = cars[_f.local_780].race_fraction / 0x64;
            (cars[_f.local_780].race_fraction)++;
            if (cars[_f.local_780].race_fraction >= 0xa) {
                cars[_f.local_780].race_fraction = 0;
                (cars[_f.local_780].race_seconds)++;
                if (cars[_f.local_780].race_seconds >= 0x3c) {
                    cars[_f.local_780].race_seconds = 0;
                    (cars[_f.local_780].race_minutes)++;
                    if (cars[_f.local_780].race_minutes >= 0x3c) {
                        cars[_f.local_780].race_minutes = 0;
                        (cars[_f.local_780].race_hours)++;
                        if (cars[_f.local_780].race_hours >= 2) {
                            first_finisher = _f.local_780;
                            for (_f.local_784 = 0; _f.local_784 < 0x27; _f.local_784++) {
                                if (cars[_f.local_784].status >= 8) {
                                    continue;
                                }
                                if (cars[_f.local_784].state == 0x87) {
                                    continue;
                                }
                                if (cars[_f.local_784].state == 0x82) {
                                    continue;
                                }
                                if (cars[_f.local_784].state == 0x8d) {
                                    continue;
                                }
                                if (cars[_f.local_784].state == 0x13) {
                                    continue;
                                }
                                if (cars[_f.local_784].state == 0x8e) {
                                    continue;
                                }
                                cars[_f.local_784].previous_state = cars[_f.local_784].state;
                                cars[_f.local_784].state = 0x87;
                            }
                        }
                    }
                }
            }
            cars[_f.local_780].race_fraction = cars[_f.local_780].race_fraction * 0x64 + _f.local_794;
            if (session_type == 4) {
                if (cars[_f.local_780].state == 0x85) {
                    continue;
                }
                if (*(char *)(DAT_00645de0 + _f.local_780) == 0 && cars[_f.local_780].laps_since_pit == 0 && DAT_0066d1c8 == 0 && rand() * 0x93 / 0x7fff == 0 && DAT_007191ec == 0) {
                    play_commentary(0x48, 0, 1, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                    DAT_0066d1c8 = 1;
                }
                if (cars[_f.local_780].track_position > 0x2bc && cars[_f.local_780].laps_since_pit > 0 && rand() * 0xb / 0x7fff == 1) {
                    *(int *)_f.local_76c = FUN_004a1b80(_f.local_780, 4);
                    _f.local_194 = 1;
                    _f.local_77c = ((unsigned char (*)[640])(*(short *)_f.local_76c + 3))[_f.local_76a + 3][DAT_0067d820];
                    if (_f.local_77c < 0x60 || _f.local_77c > 0x75) {
                        _f.local_194 = 0;
                    }
                    _f.local_77c = ((unsigned char (*)[640])(*(short *)_f.local_76c - 3))[_f.local_76a - 3][DAT_0067d820];
                    if (_f.local_77c < 0x60 || _f.local_77c > 0x75) {
                        _f.local_194 = 0;
                    }
                    if (_f.local_194 == 0) {
                        *(int *)_f.local_76c = FUN_004a1b80(_f.local_780, -4);
                    }
                    cars[_f.local_780].x = *(short *)_f.local_76c;
                    cars[_f.local_780].y = _f.local_76a;
                    cars[_f.local_780].lane_marker = 0x73;
                    if (DAT_0066d1c6 == 0 && rand() * 0x2f / 0x7fff == 0 && DAT_007191ec == 0) {
                        play_commentary(0x48, 0, 8, 0, 0, 0, 0);
                        DAT_0066d1c6 = 1;
                    }
                    else {
                        if (DAT_0066d1c7 == 0 && rand() * 0x93 / 0x7fff == 0 && DAT_007191ec == 0) {
                            play_commentary(0x48, 0, 0xa, 0, 0, 0, 0);
                            DAT_0066d1c7 = 1;
                        }
                    }
                }
            }
            if (cars[_f.local_780].state == 0x8f) {
                continue;
            }
            if (cars[_f.local_780].pit_wish == 0x64 && (unsigned int)cars[_f.local_780].track_position >= (unsigned short)cars[_f.local_780].incident_point && cars[_f.local_780].state != 0x8c && cars[_f.local_780].state != 0x80) {
                cars[_f.local_780].spin_ticks = 0;
                cars[_f.local_780].state = 0x80;
                cars[_f.local_780].lane_offset = cars[_f.local_780].heading;
                FUN_005126f0(_f.local_780, _f.local_780, 0x67, 0);
                if (*(char *)(car_incident + _f.local_780) == 0) {
                    *(char *)(car_incident + _f.local_780) = 0xc;
                }
                if (teams[cars[_f.local_780].team].control == 1) {
                    FUN_00528070(_f.local_780, *(char *)(car_incident + _f.local_780), 0);
                }
                if ((char)cars[_f.local_780].tyres[cars[_f.local_780].tyre_set].condition < 1 || *(char *)(car_incident + _f.local_780) == 3 || *(char *)(car_incident + _f.local_780) == 6) {
                    FUN_005209f0(_f.local_780, -1, 5);
                }
                else {
                    if (*(char *)(car_incident + _f.local_780) == 0x47) {
                        FUN_005209f0(_f.local_780, -1, 4);
                    }
                    else {
                        FUN_005209f0(_f.local_780, -1, 2);
                    }
                }
                update_race_panel(0xffff, 1);
            }
            if (cars[_f.local_780].state == 0x84 || cars[_f.local_780].state == 0x85) {
                FUN_00495a20(_f.local_780);
                continue;
            }
            if (cars[_f.local_780].state == 0x83) {
                (cars[_f.local_780].heading)++;
                if (cars[_f.local_780].heading >= 0x10) {
                    cars[_f.local_780].heading = 0;
                }
                _f.local_19c = cars[_f.local_780].heading;
                cars[_f.local_780].heading = _f.local_19c;
                (cars[_f.local_780].spin_ticks)++;
                if (cars[_f.local_780].spin_ticks > 0xb) {
                    cars[_f.local_780].state = 8;
                    cars[_f.local_780].lane_offset = 0;
                    cars[_f.local_780].spin_ticks = 0;
                    cars[_f.local_780].heading = *(short *)(DAT_006811a6 + (cars[_f.local_780].track_position >> 1) * 0xe);
                    cars[_f.local_780].x = *(short *)(DAT_006811a2 + (cars[_f.local_780].track_position >> 1) * 0xe);
                    cars[_f.local_780].y = *(short *)(DAT_006811a4 + (cars[_f.local_780].track_position >> 1) * 0xe);
                    if ((char)FUN_0049b730(_f.local_780, cars[_f.local_780].x, cars[_f.local_780].y) == 1) {
                        cars[_f.local_780].state = 0x8c;
                        cars[_f.local_780].lane_offset = 0;
                        cars[_f.local_780].spin_ticks = 0;
                    }
                }
                continue;
            }
            if (cars[_f.local_780].state == 0x80) {
                (cars[_f.local_780].heading)++;
                if (cars[_f.local_780].heading >= 0x10) {
                    cars[_f.local_780].heading = 0;
                }
                _f.local_19c = cars[_f.local_780].heading;
                cars[_f.local_780].heading = cars[_f.local_780].lane_offset;
                *(int *)_f.local_76c = FUN_004a1b80(_f.local_780, 1);
                cars[_f.local_780].heading = _f.local_19c;
                (cars[_f.local_780].spin_ticks)++;
                *(short *)(_f.local_750) = *(short *)_f.local_76c;
                *(short *)(_f.local_764) = _f.local_76a;
                if (*(short *)(_f.local_764) < 5 || *(short *)(_f.local_764) > 0x1c2 || *(short *)(_f.local_750) < 5 || *(short *)(_f.local_750) > 0x276 || *(unsigned char *)((*(short *)(_f.local_764) + 3) * 0x280 + (int)((unsigned int)*(short *)(_f.local_750) + 3) + DAT_0067d820) < 0x60 || *(unsigned char *)((*(short *)(_f.local_764) - 3) * 0x280 + (int)((unsigned int)*(short *)(_f.local_750) - 3) + DAT_0067d820) > 0x75 || cars[_f.local_780].spin_ticks >= 0x14) {
                    cars[_f.local_780].state = 0x8c;
                    cars[_f.local_780].lane_offset = 0;
                    cars[_f.local_780].spin_ticks = 0;
                }
                continue;
            }
            if (cars[_f.local_780].state == 0x8c) {
                _f.local_7fc = cars[_f.local_780].lane_offset;
                (cars[_f.local_780].lane_offset)++;
                if (_f.local_7fc >= 9) {
                    _f.local_7ac = *(short *)(_f.local_750) - 9;
                    _f.local_7b0 = *(short *)(_f.local_764) - 9;
                    cars[_f.local_780].state = 0x82;
                    if (*(char *)(car_incident + _f.local_780) == 0) {
                        *(char *)(car_incident + _f.local_780) = 0xc;
                        FUN_005209f0(_f.local_780, -1, 2);
                    }
                    teams[cars[_f.local_780].team].field_0e2 = 1;
                    if (race_view_on != 0) {
                        if (_f.local_7b0 > 0x179) {
                            _f.local_7b0 = 0x179;
                        }
                        if (_f.local_7ac < 0xa) {
                            _f.local_7ac = 0xa;
                        }
                        if (_f.local_7b0 < 8) {
                            _f.local_7b0 = 9;
                        }
                        restore_area(_f.local_7ac, _f.local_7b0, 0x1a, 0x1a);
                        _f.local_7ac = _f.local_7ac - 6 > _f.local_7ac ? _f.local_7ac - 6 : _f.local_7ac;
                        _f.local_7b0 = _f.local_7b0 - 6 > _f.local_7b0 ? _f.local_7b0 - 6 : _f.local_7b0;
                        show_area(_f.local_7ac, _f.local_7b0, 0x20, 0x20);
                    }
                    if (0xa - (char)drivers[cars[_f.local_780].driver].luck * 2 > rand() * 0x12c / 0x7fff && FUN_004ce1c0(cars[_f.local_780].driver) == 1 && session_type == 5) {
                        _f.local_754 = rand() * 7 / 0x7fff + 1;
                        _f.local_7b4 = rand() * _f.local_754 / 0x7fff + rand() * _f.local_754 / 0x7fff + 2;
                        if (rand() * 0x64 / 0x7fff == 1 && teams[cars[_f.local_780].team].control == 1) {
                            _f.local_7b4 = 0x64;
                            _f.local_754 = _f.local_7b4;
                        }
                        drivers[cars[_f.local_780].driver].absence_cause = (char)_f.local_754;
                        drivers[cars[_f.local_780].driver].absence_races = (char)_f.local_7b4;
                        FUN_0051dff0(1, cars[_f.local_780].driver, _f.local_754, _f.local_7b4 - 1);
                        cars[_f.local_780].status = cars[_f.local_780].status + 0x14;
                        cars[_f.local_780].state = 0x82;
                        if (session_type != 5) {
                            cars[_f.local_780].state = 0x8e;
                        }
                        LoadStringA(app_instance, 0x2305, (int)text_buffer, 0xff);
                        _f.local_800 = (int)text_buffer;
                        sprintf((int)_f.local_18c, _f.local_800, driver_name(cars[_f.local_780].driver));
                        FUN_005126f0(_f.local_780, _f.local_780, 0x71, 0);
                        if ((race_flags & 8) == 0 && teams[cars[_f.local_780].team].control == 1) {
                            FUN_00528070(_f.local_780, 0x17, 0);
                        }
                    }
                    else {
                        if (rand() * 6 / 0x7fff == 1 && (race_flags & 8) == 0 && session_type != 4) {
                            chassis[cars[_f.local_780].team][cars[_f.local_780].seat].season_built = 0xffff;
                            if (*(short *)(DAT_006515b8 + cars[_f.local_780].team * 0x62) == 3) {
                                _f.local_754 = -1;
                                for (_f.local_784 = 0; _f.local_784 < 3; _f.local_784++) {
                                    if (cars[cars[_f.local_780].team * 3 + _f.local_784].status > 8 && chassis[cars[_f.local_780].team][_f.local_784].season_built >= 0 && chassis[cars[_f.local_780].team][_f.local_784].season_built < 0xff) {
                                        _f.local_754 = _f.local_784;
                                    }
                                }
                                if (_f.local_754 == -1) {
                                    cars[_f.local_780].state = 0x82;
                                    cars[_f.local_780].status = cars[_f.local_780].status + 0x14;
                                    if (session_type != 5) {
                                        cars[_f.local_780].state = 0x8e;
                                    }
                                    FUN_005126f0(_f.local_780, _f.local_780, 0x67, 0);
                                    if (teams[cars[_f.local_780].team].control == 1 && session_type != 5 && (race_flags & 8) == 0) {
                                        FUN_00528070(_f.local_780, 0x19, 0);
                                    }
                                }
                                else {
                                    (*(short *)(DAT_006515b8 + cars[_f.local_780].team * 0x62))--;
                                    memcpy((int)(chassis[cars[_f.local_780].team][cars[_f.local_780].seat].part), (int)(chassis[cars[_f.local_780].team][_f.local_754].part), 0x90);
                                    chassis[cars[_f.local_780].team][_f.local_754].season_built = 0xffff;
                                    FUN_00489940(_f.local_780);
                                    cars[_f.local_780].fuel_laps = 0;
                                    LoadStringA(app_instance, 0x240c, (int)text_buffer, 0xff);
                                    _f.local_804 = (int)text_buffer;
                                    sprintf((int)_f.local_18c, _f.local_804, driver_name(cars[_f.local_780].driver));
                                    FUN_005126f0(_f.local_780, _f.local_780, 0x67, 0);
                                    if (teams[cars[_f.local_780].team].control == 1 && session_type != 5 && (race_flags & 8) == 0) {
                                        FUN_00528070(_f.local_780, 0x18, 0);
                                    }
                                }
                                FUN_0051dff0(2, cars[_f.local_780].team, 0, 0);
                            }
                            else {
                                LoadStringA(app_instance, 0x2306, (int)text_buffer, 0xff);
                                _f.local_808 = (int)text_buffer;
                                sprintf((int)_f.local_18c, _f.local_808, driver_name(cars[_f.local_780].driver));
                                FUN_005126f0(_f.local_780, _f.local_780, 0x67, 0);
                                if (teams[cars[_f.local_780].team].control == 1 && session_type != 5 && (race_flags & 8) == 0) {
                                    FUN_00528070(_f.local_780, 0xa, 0);
                                }
                                cars[_f.local_780].state = 0x82;
                                cars[_f.local_780].status = cars[_f.local_780].status + 0x14;
                                if (session_type != 5) {
                                    cars[_f.local_780].state = 0x8e;
                                }
                            }
                        }
                        else {
                            if ((race_flags & 8) == 0) {
                                _f.local_7b8 = rand() * 3 / 0x7fff + 1;
                                for (_f.local_754 = 0; (_f.local_7b8 + 0) > _f.local_754; _f.local_754++) {
                                    do {
                                        _f.local_7d8 = rand() * 0x13 / 0x7fff;
                                    } while (FUN_005115b0(cars[_f.local_780].team, cars[_f.local_780].seat, _f.local_7d8) == 0);
                                    *(int *)(_f.local_7d4 + _f.local_754 * 4) = _f.local_7d8;
                                }
                                for (_f.local_754 = 0; (_f.local_7b8 + 0) > _f.local_754; _f.local_754++) {
                                    part_name(cars[_f.local_780].team, cars[_f.local_780].seat, *(int *)(_f.local_7d4 + _f.local_754 * 4), 0, (int)&_f.local_7bc);
                                    _f.local_7c0 = parts[(*(int *)(_f.local_7d4 + _f.local_754 * 4) << 4) + _f.local_7bc].score / 4;
                                    if (*(short *)(DAT_006515ba + cars[_f.local_780].team * 0x62) - _f.local_7c0 < 0) {
                                        do {
                                            chassis[cars[_f.local_780].team][cars[_f.local_780].seat].condition[*(int *)(_f.local_7d4 + _f.local_754 * 4)] = 0;
                                            _f.local_754++;
                                        } while ((_f.local_7b8 + 0) > _f.local_754);
                                        cars[_f.local_780].state = 0x82;
                                        cars[_f.local_780].status = cars[_f.local_780].status + 0x14;
                                        if (session_type != 5) {
                                            cars[_f.local_780].state = 0x8e;
                                        }
                                        FUN_005126f0(_f.local_780, _f.local_780, 0x67, 0);
                                        LoadStringA(app_instance, 0x2307, (int)text_buffer, 0xff);
                                        _f.local_80c = (int)text_buffer;
                                        sprintf((int)_f.local_18c, _f.local_80c, driver_name(cars[_f.local_780].driver));
                                        if (teams[cars[_f.local_780].team].control == 1 && session_type != 5 && (race_flags & 8) == 0) {
                                            FUN_00528070(_f.local_780, 0x1a, 0);
                                        }
                                    }
                                    else {
                                        *(short *)(DAT_006515ba + cars[_f.local_780].team * 0x62) = *(short *)(DAT_006515ba + cars[_f.local_780].team * 0x62) - _f.local_7c0;
                                        if (session_type != 5) {
                                            chassis[cars[_f.local_780].team][cars[_f.local_780].seat].condition[*(int *)(_f.local_7d4 + _f.local_754 * 4)] = 0x64;
                                        }
                                    }
                                }
                                if (session_type == 5 && cars[_f.local_780].status < 8) {
                                    cars[_f.local_780].status = cars[_f.local_780].status + 0x14;
                                    if (network_mode != 0) {
                                        send_race_action(1, _f.local_780, 0x70, cars[_f.local_780].state, cars[_f.local_780].status);
                                    }
                                }
                            }
                        }
                    }
                }
                continue;
            }
            _f.local_b8 = FUN_00494890(_f.local_780, 1);
            _f.local_790 = _f.local_b8 * 0x6e0 / 0x36ee80;
            cars[_f.local_780].speed_step = cars[_f.local_780].speed_step + _f.local_b8 * 0x6e0 / 0x8ca0;
            if (cars[_f.local_780].speed_step < 0) {
                cars[_f.local_780].speed_step = 0;
            }
            while (cars[_f.local_780].speed_step >= DAT_00661208) {
                _f.local_198 = *(short *)(track_path + cars[_f.local_780].track_position * 2) - 4;
                _f.local_760 = *(short *)(DAT_00678a02 + cars[_f.local_780].track_position * 2) - 4;
                _f.local_4 = cars[_f.local_780].track_position;
                cars[_f.local_780].speed_step = cars[_f.local_780].speed_step - DAT_00661208;
                _f.local_754 = *(short *)(DAT_006811aa + (cars[_f.local_780].track_position >> 1) * 0xe);
                cars[_f.local_780].track_position = cars[_f.local_780].track_position + 2;
                if (cars[_f.local_780].track_position == DAT_0066d258) {
                    FUN_0049a8f0(_f.local_780, 1);
                }
                else {
                    if (cars[_f.local_780].track_position == DAT_0066d25c) {
                        FUN_0049a8f0(_f.local_780, 2);
                    }
                }
                if (cars[_f.local_780].track_position < track_points) {
                    cars[_f.local_780].speed_class = *(short *)(DAT_006811aa + (cars[_f.local_780].track_position >> 1) * 0xe);
                    if (cars[_f.local_780].speed_class < _f.local_754) {
                        cars[_f.local_780].braking = 1;
                    }
                    else {
                        cars[_f.local_780].braking = 0;
                        if (cars[_f.local_780].laps_since_pit > 0) {
                            cars[_f.local_780].field_02a = 4 - (char)drivers[cars[_f.local_780].driver].quickness << 2;
                        }
                    }
                }
                if (session_type == 4 && cars[_f.local_780].laps_since_pit > 0) {
                    _f.local_19c = cars[_f.local_780].grid_slot * 5;
                    _f.local_810 = _f.local_19c;
                    _f.local_19c++;
                    if (*(short *)(grid_slots + _f.local_810 * 2) - 4 <= cars[_f.local_780].track_position || cars[_f.local_780].laps_since_pit > 1) {
                        cars[_f.local_780].x = *(short *)(grid_slots + _f.local_19c * 2);
                        _f.local_19c++;
                        cars[_f.local_780].y = *(short *)(grid_slots + _f.local_19c * 2);
                        _f.local_19c++;
                        cars[_f.local_780].heading = *(short *)(grid_slots + _f.local_19c * 2) * 2;
                        cars[_f.local_780].state = 0x13;
                        if (cars[_f.local_780].fuel_laps > 0) {
                            (cars[_f.local_780].fuel_laps)--;
                        }
                        if ((char)cars[_f.local_780].tyres[cars[_f.local_780].tyre_set].condition > 3) {
                            cars[_f.local_780].tyres[cars[_f.local_780].tyre_set].condition = (char)cars[_f.local_780].tyres[cars[_f.local_780].tyre_set].condition - 3;
                            (cars[_f.local_780].tyres[cars[_f.local_780].tyre_set].laps)++;
                        }
                        if ((focus_car + 0) == _f.local_780) {
                            update_race_panel(0x18, 1);
                        }
                        if (DAT_0066d1c9 == 0 && DAT_007191ec == 0) {
                            if (rand() * 2 / 0x7fff == 0) {
                                play_commentary(0x48, 0, 9, 0, 0, 0, 0);
                            }
                            else {
                                play_commentary(0x48, 0, 7, 0, 0, 0, 0);
                            }
                            DAT_0066d1c9 = 1;
                        }
                        continue;
                    }
                }
                _f.local_78c = 0;
                if (cars[_f.local_780].track_position >= track_points) {
                    cars[_f.local_780].track_position = cars[_f.local_780].track_position - track_points;
                    cars[_f.local_780].track_position = cars[_f.local_780].track_position + 2;
                    _f.local_78c = 1;
                }
                _f.local_778 = *(short *)(_f.local_750) - _f.local_198;
                _f.local_774 = *(short *)(_f.local_764) - _f.local_760;
                _f.local_a4 = *(short *)(track_path + cars[_f.local_780].track_position * 2) - 4;
                _f.local_c0 = *(short *)(DAT_00678a02 + cars[_f.local_780].track_position * 2) - 4;
                if (cars[_f.local_780].lane_marker != 0x3e8) {
                    cars[_f.local_780].heading = *(short *)(DAT_006811a6 + (cars[_f.local_780].track_position >> 1) * 0xe);
                    if (cars[_f.local_780].blocked_ticks < 5 && FUN_0049aa90(_f.local_780, _f.local_a4, _f.local_c0) == 1) {
                        cars[_f.local_780].track_position = _f.local_4;
                        (cars[_f.local_780].blocked_ticks)++;
                        if (cars[_f.local_780].blocked_ticks >= 5) {
                            cars[_f.local_780].blocked_ticks = 0;
                            if ((cars[DAT_00645dd8].position + 0) >= cars[_f.local_780].position && session_type == 5) {
                                _f.local_19c = cars[DAT_00645dd8].track_position;
                                cars[DAT_00645dd8].track_position = cars[_f.local_780].track_position;
                                cars[_f.local_780].track_position = _f.local_19c;
                                _f.local_19c = cars[DAT_00645dd8].state;
                                cars[DAT_00645dd8].state = cars[_f.local_780].state;
                                cars[_f.local_780].state = _f.local_19c;
                                _f.local_19c = cars[DAT_00645dd8].hidden;
                                cars[DAT_00645dd8].hidden = cars[_f.local_780].hidden;
                                cars[_f.local_780].hidden = (char)_f.local_19c;
                                _f.local_19c = cars[DAT_00645dd8].x;
                                cars[DAT_00645dd8].x = cars[_f.local_780].x;
                                cars[_f.local_780].x = _f.local_19c;
                                _f.local_19c = cars[DAT_00645dd8].y;
                                cars[DAT_00645dd8].y = cars[_f.local_780].y;
                                cars[_f.local_780].y = _f.local_19c;
                                cars[DAT_00645dd8].blocked_ticks = 0;
                                break;
                            }
                        }
                        if (cars[_f.local_780].orders == 6 && (cars[DAT_00645dd8].position + 0) > cars[_f.local_780].position) {
                            if (rand() * 0x83 / 0x7fff == 0) {
                                play_commentary(0x3d, 0, 7, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                            }
                            if (cars[_f.local_780].lane_marker != 0x73 && DAT_00638a32 == 0 && session_type != 4) {
                                goto LAB_0048f9ff;
                            }
                        }
                        if (cars[_f.local_780].lane_marker != 0x73 && DAT_00638a32 == 0 && session_type != 4 && cars[_f.local_780].orders != 6) {
                        LAB_0048f9ff:
                            ;
                            if (FUN_00494890(DAT_00645dd8, 0) < _f.local_b8) {
                                if (session_type == 5 && rand() * 3 / 0x7fff == 0 && cars[_f.local_780].position > 0) {
                                    play_commentary(0x43, 0, 1, (char)drivers[cars[_f.local_780].driver].id, (char)drivers[cars[DAT_00645dd8].driver].id, cars[_f.local_780].position, 0);
                                }
                                switch (cars[_f.local_780].lane_marker) {
                                case 0x71:
                                    *(int *)_f.local_76c = FUN_004a1b80(_f.local_780, 9);
                                    cars[_f.local_780].x = *(short *)_f.local_76c;
                                    cars[_f.local_780].y = _f.local_76a;
                                    cars[_f.local_780].lane_marker = 0x3e8;
                                    DAT_00638a32++;
                                    cars[_f.local_780].speed_step = 0;
                                    if (4 - (char)drivers[cars[_f.local_780].driver].intelligence > rand() * 0xfa / 0x7fff) {
                                        cars[_f.local_780].state = 0x80;
                                        cars[_f.local_780].spin_ticks = 0;
                                        cars[_f.local_780].lane_offset = cars[_f.local_780].heading;
                                        *(char *)(car_incident + _f.local_780) = rand() * 3 / 0x7fff + 0xa;
                                        FUN_005126f0(_f.local_780, _f.local_780, 0x67, 0);
                                        if (rand() * 3 / 0x7fff == 0) {
                                            cars[DAT_00645dd8].state = 0x80;
                                            cars[DAT_00645dd8].spin_ticks = 0;
                                            cars[DAT_00645dd8].lane_offset = cars[DAT_00645dd8].heading;
                                            *(char *)(car_incident + DAT_00645dd8) = rand() * 3 / 0x7fff + 0xa;
                                            *(char *)(car_incident + _f.local_780) = rand() * 3 / 0x7fff + 0xa;
                                            FUN_005126f0(_f.local_780, DAT_00645dd8, 0x67, 0);
                                            FUN_005209f0(DAT_00645dd8, _f.local_780, 6);
                                        }
                                        else {
                                            FUN_005209f0(_f.local_780, -1, 2);
                                        }
                                    }
                                    else {
                                        if (cars[_f.local_780].orders == 4) {
                                            FUN_0051ed70(_f.local_780, DAT_00645dd8);
                                            if (rand() * 0x1f / 0x7fff == 0) {
                                                play_commentary(0x3d, 0, 5, (char)drivers[cars[DAT_00645dd8].driver].id, 0, 0, 0);
                                            }
                                        }
                                        else {
                                            if (cars[DAT_00645dd8].orders == 1) {
                                                FUN_0051ed70(DAT_00645dd8, _f.local_780);
                                                if (rand() * 0x1f / 0x7fff == 0) {
                                                    play_commentary(0x3d, 0, 1, (char)drivers[cars[DAT_00645dd8].driver].id, 0, 0, 0);
                                                }
                                            }
                                        }
                                    }
                                    break;
                                case 0x72:
                                    *(int *)_f.local_76c = FUN_004a1b80(_f.local_780, -9);
                                    cars[_f.local_780].x = *(short *)_f.local_76c;
                                    cars[_f.local_780].y = _f.local_76a;
                                    cars[_f.local_780].lane_marker = 0x3e8;
                                    DAT_00638a32++;
                                    cars[_f.local_780].speed_step = 0;
                                    if (4 - (char)drivers[cars[_f.local_780].driver].experience > rand() * 0xfa / 0x7fff) {
                                        cars[_f.local_780].state = 0x80;
                                        cars[_f.local_780].spin_ticks = 0;
                                        cars[_f.local_780].lane_offset = cars[_f.local_780].heading;
                                        *(char *)(car_incident + _f.local_780) = rand() * 3 / 0x7fff + 0xa;
                                        FUN_005126f0(_f.local_780, _f.local_780, 0x67, 0);
                                        if (rand() * 3 / 0x7fff == 0) {
                                            cars[DAT_00645dd8].spin_ticks = 0;
                                            cars[DAT_00645dd8].state = 0x80;
                                            cars[DAT_00645dd8].lane_offset = cars[DAT_00645dd8].heading;
                                            *(char *)(car_incident + DAT_00645dd8) = rand() * 3 / 0x7fff + 0xa;
                                            *(char *)(car_incident + _f.local_780) = rand() * 3 / 0x7fff + 0xa;
                                            FUN_005126f0(_f.local_780, DAT_00645dd8, 0x67, 0);
                                            FUN_005209f0(DAT_00645dd8, _f.local_780, 6);
                                        }
                                        else {
                                            FUN_005209f0(_f.local_780, -1, 2);
                                        }
                                    }
                                    else {
                                        if (cars[_f.local_780].orders == 4) {
                                            FUN_0051ed70(_f.local_780, DAT_00645dd8);
                                            if (rand() * 0x1f / 0x7fff == 0) {
                                                play_commentary(0x3d, 0, 5, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                            }
                                        }
                                        else {
                                            if (cars[DAT_00645dd8].orders == 1) {
                                                FUN_0051ed70(DAT_00645dd8, _f.local_780);
                                                if (rand() * 0x1f / 0x7fff == 0) {
                                                    play_commentary(0x3d, 0, 1, (char)drivers[cars[DAT_00645dd8].driver].id, 0, 0, 0);
                                                }
                                            }
                                        }
                                    }
                                    break;
                                }
                            }
                            else {
                                if (cars[_f.local_780].speed_step > DAT_00661208 * 2) {
                                    cars[_f.local_780].speed_step = DAT_00661208 - 0x1e;
                                    if (cars[_f.local_780].speed_step < 0) {
                                        cars[_f.local_780].speed_step = 0;
                                    }
                                }
                            }
                        }
                        cars[_f.local_780].track_position = _f.local_4;
                        break;
                    }
                    else {
                        cars[_f.local_780].blocked_ticks = 0;
                    }
                }
                switch (cars[_f.local_780].state) {
                case 0xf:
                    break;
                default:
                    if (cars[_f.local_780].lane_marker == 0x3e8) {
                        break;
                    }
                    if (session_type == 5 && cars[_f.local_780].lap < 1 && (char)FUN_005221f0(_f.local_780) == 1) {
                        break;
                    }
                    if (_f.local_778 != 0) {
                        if (_f.local_778 > 0) {
                            _f.local_778--;
                        }
                        else {
                            _f.local_778++;
                        }
                    }
                    if (_f.local_774 != 0) {
                        if (_f.local_774 > 0) {
                            _f.local_774--;
                        }
                        else {
                            _f.local_774++;
                        }
                    }
                    break;
                }
                if (race_view_on != 0 && (char)FUN_0049b730(_f.local_780, _f.local_a4 + _f.local_778, ((&_f.local_c0)[0] + 0) + _f.local_774) == 1) {
                    if (_f.local_78c == 1 && session_type != 4) {
                        FUN_004972e0(_f.local_780);
                    }
                    if (DAT_0071877c > 3) {
                        goto LAB_0049082a;
                    }
                    cars[_f.local_780].track_position = _f.local_4;
                    if (_f.local_780 == DAT_0071877c) {
                        _f.local_814 = DAT_00718780;
                        DAT_00718780++;
                        if (_f.local_814 >= 7) {
                            cars[_f.local_780].state = 0x83;
                            cars[_f.local_780].spin_ticks = 0;
                            cars[_f.local_780].lane_offset = cars[_f.local_780].heading;
                        }
                    }
                    else {
                        DAT_0071877c = _f.local_780;
                        DAT_00718780 = 0;
                        if (FUN_00403710(cars[_f.local_780].x, cars[_f.local_780].y, cars[DAT_00645dd8].x, cars[DAT_00645dd8].y, 3) == 1) {
                            cars[_f.local_780].state = 0x83;
                            cars[_f.local_780].spin_ticks = 0;
                            cars[_f.local_780].lane_offset = cars[_f.local_780].heading;
                        }
                    }
                    break;
                }
                if (_f.local_780 == DAT_0071877c) {
                    DAT_0071877c = 0x63;
                    DAT_00718780 = 0;
                }
            LAB_0049082a:
                ;
                *(short *)(_f.local_750) = _f.local_a4 + _f.local_778;
                *(short *)(_f.local_764) = ((&_f.local_c0)[0] + 0) + _f.local_774;
                if (*(short *)(_f.local_750) < 0 || *(short *)(_f.local_764) < 0) {
                    *(short *)(_f.local_750) = _f.local_198;
                    *(short *)(_f.local_764) = _f.local_760;
                }
                _f.local_194 = 1;
                _f.local_77c = ((unsigned char (*)[640])(*(short *)(_f.local_750) + 3))[*(short *)(_f.local_764) + 3][DAT_0067d820];
                if (_f.local_77c < 0x60 || _f.local_77c > 0x75) {
                    _f.local_194 = 0;
                }
                _f.local_77c = ((unsigned char (*)[640])(*(short *)(_f.local_750) - 3))[*(short *)(_f.local_764) - 3][DAT_0067d820];
                if (_f.local_77c < 0x60 || _f.local_77c > 0x75) {
                    _f.local_194 = 0;
                }
                if (_f.local_194 == 0) {
                    if (cars[_f.local_780].state == 0xf) {
                        cars[_f.local_780].state = 8;
                    }
                    cars[_f.local_780].lane_marker = 0x73;
                }
                if (_f.local_b4 == 1) {
                    FUN_004a10c0(_f.local_780, _f.local_b8);
                    if (cars[_f.local_780].sample_count < 0xdb) {
                        (cars[_f.local_780].sample_count)++;
                    }
                }
                if (_f.local_78c == 1) {
                    cars[_f.local_780].speed_step = 0;
                    if (session_type == 4) {
                        switch (cars[_f.local_780].laps_since_pit) {
                        case 0:
                            (cars[_f.local_780].laps_since_pit)++;
                            break;
                        case 1:
                            if (cars[_f.local_780].race_minutes > 0) {
                                (cars[_f.local_780].laps_since_pit)++;
                            }
                            break;
                        default:
                            if (cars[_f.local_780].race_minutes < 1) {
                                cars[_f.local_780].laps_since_pit = 1;
                            }
                            break;
                        }
                    }
                    else {
                        if ((char)FUN_004972e0(_f.local_780) == 1) {
                            if ((race_flags & 8) != 0) {
                                FUN_004f8970();
                                return;
                            }
                            else {
                                continue;
                            }
                        }
                        else {
                            if (cars[_f.local_780].position == 0) {
                                FUN_0052e690(1, _f.local_780, -1);
                            }
                            else {
                                if (teams[cars[_f.local_780].team].control == 1) {
                                    FUN_0052e690(2, _f.local_780, -1);
                                }
                            }
                        }
                    }
                }
                _f.local_77c = *(unsigned char *)(*(short *)(DAT_00678a02 + cars[_f.local_780].track_position * 2) * 0x280 + *(short *)(track_path + cars[_f.local_780].track_position * 2) + DAT_0067d820);
                if (_f.local_77c <= 0x75 && _f.local_77c > 0x60) {
                    (cars[_f.local_780].field_5a6)++;
                }
                cars[_f.local_780].heading = *(short *)(DAT_006811a6 + (cars[_f.local_780].track_position >> 1) * 0xe);
                if (_f.local_77c >= 0x69 && _f.local_77c <= 0x6d) {
                    _f.local_754 = cars[_f.local_780].speed_class;
                    cars[_f.local_780].speed_class = _f.local_77c - 0x69;
                    if (cars[_f.local_780].speed_class < _f.local_754) {
                        cars[_f.local_780].braking = 1;
                    }
                    else {
                        cars[_f.local_780].braking = 0;
                        if (cars[_f.local_780].laps_since_pit > 0) {
                            cars[_f.local_780].field_02a = 4 - (char)drivers[cars[_f.local_780].driver].quickness << 2;
                        }
                    }
                }
                switch (_f.local_77c) {
                case 0x71:
                case 0x72:
                    cars[_f.local_780].lane_marker = _f.local_77c;
                    break;
                case 0x73:
                    if (session_type == 4 && cars[_f.local_780].laps_since_pit == 0) {
                        break;
                    }
                    if (session_type == 5 && cars[_f.local_780].lap == 0) {
                        break;
                    }
                    cars[_f.local_780].lane_marker = _f.local_77c;
                    if (cars[_f.local_780].state == 0xf) {
                        cars[_f.local_780].state = 8;
                    }
                    break;
                case 0x70:
                    cars[_f.local_780].pit_position = 0;
                    cars[_f.local_780].pit_progress = 0;
                    if (session_type == 4 || (session_type == 5 && cars[_f.local_780].lap == cars[_f.local_780].lap_target)) {
                        break;
                    }
                    for (_f.local_788 = 0; _f.local_788 < 4; _f.local_788++) {
                        if (((unsigned char (*)[1542])((int)cars[0].pit_lap))[_f.local_780][_f.local_788] == cars[_f.local_780].lap) {
                            cars[_f.local_780].state = 0x84;
                            cars[_f.local_780].field_508 = *(short *)(_f.local_750);
                            cars[_f.local_780].field_50a = *(short *)(_f.local_764);
                            cars[_f.local_780].speed_step = 0;
                            cars[_f.local_780].lane_marker = 0x73;
                            *(short *)(_f.local_750) = *(short *)(track_path + cars[_f.local_780].track_position * 2) - 4;
                            *(short *)(_f.local_764) = *(short *)(DAT_00678a02 + cars[_f.local_780].track_position * 2) - 4;
                            if (session_type == 5) {
                                FUN_005209f0(_f.local_780, -1, 7);
                                if (DAT_007191ec == 0 && (*(unsigned char *)(DAT_0066e4e0 + _f.local_780) & 2) == 0) {
                                    switch (_f.local_788) {
                                    case 1:
                                        play_commentary(0x3e, 0, 0xb, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                        break;
                                    case 2:
                                        play_commentary(0x3e, 0, 0xc, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                        break;
                                    case 3:
                                        play_commentary(0x3e, 0, 0xd, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                        break;
                                    }
                                }
                            }
                            break;
                        }
                    }
                    if (cars[_f.local_780].pit_request >= 1) {
                        cars[_f.local_780].state = 0x84;
                        cars[_f.local_780].field_508 = *(short *)(_f.local_750);
                        cars[_f.local_780].field_50a = *(short *)(_f.local_764);
                        cars[_f.local_780].speed_step = 0;
                        cars[_f.local_780].lane_marker = 0x73;
                        *(short *)(_f.local_750) = *(short *)(track_path + cars[_f.local_780].track_position * 2) - 4;
                        *(short *)(_f.local_764) = *(short *)(DAT_00678a02 + cars[_f.local_780].track_position * 2) - 4;
                        if (session_type == 5) {
                            FUN_005209f0(_f.local_780, -1, 7);
                        }
                    }
                    break;
                default:
                    break;
                }
            }
            if (session_type == 5 && _f.local_770 == 0 && rand() * 0x1e / 0x7fff == 0 && cars[_f.local_780].lap > 2) {
                _f.local_784 = current_track.laps - (cars[_f.local_780].lap - 1);
                if (DAT_0066d1c0 == 0 && cars[_f.local_780].lap - 3 == current_track.laps >> 1) {
                    play_commentary(0x41, 0, 0xa, 0, 0, 0, 0);
                    DAT_0066d1c0 = 1;
                }
                if (DAT_0066d1c1 == 0 && cars[_f.local_780].lap == current_track.laps - 6 >> 1) {
                    play_commentary(0x41, 0, 0xb, 0, 0, 0, 0);
                    DAT_0066d1c1 = 1;
                }
                if (DAT_0066d1c2 == 0 && cars[_f.local_780].lap == current_track.laps) {
                    play_commentary(0x41, 0, 0xc, 0, 0, 0, 0);
                    DAT_0066d1c2 = 1;
                }
                if (DAT_0066d1c3 == 0 && _f.local_784 > 2 && _f.local_784 < 0xa) {
                    play_commentary(0x41, 0, 0xd, _f.local_784, 0, 0, 0);
                    DAT_0066d1c3 = 1;
                }
                if (DAT_0066d1c4 == 0 && cars[_f.local_780].lap == current_track.laps >> 2) {
                    play_commentary(0x41, 0, 0x13, 0, 0, 0, 0);
                    DAT_0066d1c4 = 1;
                }
                if (DAT_0066d1c5 == 0 && cars[_f.local_780].lap < 0xa) {
                    if (target_weather == 0) {
                        play_commentary(0x44, 0, 1, 0, 0, 0, 0);
                        DAT_0066d1c5 = 1;
                    }
                    else {
                        if (target_weather > 2) {
                            play_commentary(0x44, 0, 2, 0, 0, 0, 0);
                            DAT_0066d1c5 = 1;
                        }
                    }
                }
            }
            else {
                if (session_type == 5 && rand() * 0x4e20 / 0x7fff == 0 && cars[_f.local_780].position < 6) {
                    _f.local_19c = rand() * 0xa / 0x7fff;
                    _f.local_784 = current_track.laps - (cars[_f.local_780].lap - 1);
                    if (_f.local_784 < 0xa) {
                        switch (_f.local_19c) {
                        case 0:
                            if (rand() * 2 / 0x7fff == 0) {
                                play_commentary(0x41, 0, 0x15, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                            }
                            else {
                                play_commentary(0x46, 0, 4, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                            }
                            break;
                        case 1:
                            if (rand() * 2 / 0x7fff == 0) {
                                play_commentary(0x41, 0, 0x16, (char)drivers[cars[_f.local_780].driver].id, *(short *)(points_for_place + cars[_f.local_780].position * 2), 0, 0);
                            }
                            else {
                                play_commentary(0x46, 0, 9, current_track.country, 0, 0, 0);
                            }
                            break;
                        case 2:
                            if (rand() * 2 / 0x7fff == 0) {
                                play_commentary(0x41, 0, 0x18, (char)drivers[cars[_f.local_780].driver].id, cars[_f.local_780].position, 0, 0);
                            }
                            else {
                                if (drivers[cars[_f.local_780].driver].races < 0x10 && drivers[cars[_f.local_780].driver].races > 1) {
                                    play_commentary(0x45, 0, 4, drivers[cars[_f.local_780].driver].races - 1, (char)drivers[cars[_f.local_780].driver].id, 0, 0);
                                }
                                else {
                                    if (drivers[cars[_f.local_780].driver].races > 0x29) {
                                        play_commentary(0x45, 0, 5, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                    }
                                    else {
                                        play_commentary(0x45, 0, 6, 0, 0, 0, 0);
                                    }
                                }
                            }
                            break;
                        case 3:
                            if (cars[_f.local_780].position == 5) {
                                play_commentary(0x41, 0, 0x19, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                            }
                            else {
                                if (drivers[cars[_f.local_780].driver].contract_races_left < 4) {
                                    play_commentary(0x46, 0, 1, (char)drivers[cars[_f.local_780].driver].id, teams[cars[_f.local_780].team].name, 0, 0);
                                }
                            }
                            break;
                        case 4:
                            if (cars[_f.local_780].position == 0) {
                                if (rand() * 2 / 0x7fff == 0) {
                                    play_commentary(0x41, 0, 0x1b, (char)drivers[cars[_f.local_780].driver].id, teams[cars[_f.local_780].team].name, 0, 0);
                                }
                                else {
                                    play_commentary(0x46, 0, 6, (char)drivers[cars[_f.local_780].driver].id, teams[cars[_f.local_780].team].name, 0, 0);
                                }
                            }
                            break;
                        case 5:
                            _f.local_19c = rand() * 5 / 0x7fff;
                            switch (_f.local_19c) {
                            case 0:
                                play_commentary(0x41, 0, 0x1d, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                break;
                            case 1:
                                if (drivers[cars[_f.local_780].driver].points == 0) {
                                    play_commentary(0x46, 0, 0x14, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                }
                                break;
                            case 2:
                                if (drivers[cars[_f.local_780].driver].season_points == 0) {
                                    play_commentary(0x46, 0, 0x13, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                }
                                break;
                            case 3:
                                play_commentary(0x46, 0, 0x15, (char)drivers[cars[_f.local_780].driver].id, *(short *)(points_for_place + cars[_f.local_780].position * 2), 0, 0);
                                break;
                            case 4:
                                play_commentary(0x46, 0, 0x16, (char)drivers[cars[_f.local_780].driver].id, ((&drivers[cars[_f.local_780].driver].season_points)[0] + 0) + *(short *)(points_for_place + cars[_f.local_780].position * 2), 0, 0);
                                break;
                            }
                            break;
                        case 6:
                            if (cars[_f.local_780].position == 0) {
                                if (drivers[cars[_f.local_780].driver].wins > 0) {
                                    play_commentary(0x41, 0, 0x1e, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                }
                                else {
                                    play_commentary(0x41, 0, 0x24, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                }
                            }
                            break;
                        case 7:
                            if (cars[_f.local_780].position == 0) {
                                play_commentary(0x44, 0, 7, teams[cars[_f.local_780].team].name, 0, 0, 0);
                            }
                            break;
                        case 8:
                            _f.local_19c = car_in_place(0);
                            _f.local_784 = car_in_place(1);
                            if (cars[_f.local_784].team == cars[_f.local_19c].team) {
                                play_commentary(0x46, 0, 1, teams[cars[_f.local_780].team].name, 0, 0, 0);
                            }
                            break;
                        case 9:
                            if (cars[_f.local_780].position == 0 && cars[_f.local_780].lap > 0x3c) {
                                play_commentary(0x46, 0, 2, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                            }
                            break;
                        }
                    }
                    else {
                        if (session_type == 5) {
                            switch (_f.local_19c) {
                            case 1:
                                play_commentary(0x41, 0, 7, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                break;
                            case 2:
                                play_commentary(0x33, 0, 3, (char)drivers[cars[_f.local_780].driver].id, cars[_f.local_780].position, 0, 0);
                                break;
                            case 3:
                                if (DAT_006b37dc == 0 && cars[_f.local_780].position > 5) {
                                    play_commentary(0x41, 0, 0x1a, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                }
                                break;
                            case 4:
                                if (target_weather > 2) {
                                    play_commentary(0x44, 0, 3, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                }
                                else {
                                    if (cars[_f.local_780].position > 7) {
                                        if (rand() * 2 / 0x7fff == 0) {
                                            play_commentary(0x45, 0, 0xe, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                        }
                                        else {
                                            play_commentary(0x46, 0, 0xd, (char)drivers[cars[_f.local_780].driver].id, current_track.country, 0, 0);
                                        }
                                    }
                                }
                                break;
                            case 5:
                                if (cars[_f.local_780].fuel_laps < 0xa) {
                                    play_commentary(0x44, 0, 6, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                }
                                else {
                                    if (cars[_f.local_780].position < 2) {
                                        play_commentary(0x46, 0, 0x11, teams[cars[_f.local_780].team].name, 0, 0, 0);
                                    }
                                }
                                break;
                            case 6:
                                _f.local_784 = rand() * 3 / 0x7fff;
                                switch (_f.local_784) {
                                case 0:
                                    play_commentary(0x46, 0, 3, (char)drivers[cars[_f.local_780].driver].id, cars[_f.local_780].position, 0, 0);
                                    break;
                                case 1:
                                    play_commentary(0x46, 0, 5, (char)drivers[cars[_f.local_780].driver].id, cars[_f.local_780].position, 0, 0);
                                    break;
                                case 2:
                                    play_commentary(0x45, 0, 3, (char)drivers[cars[_f.local_780].driver].id, cars[_f.local_780].position, 0, 0);
                                    break;
                                }
                                break;
                            case 7:
                                play_commentary(0x45, 0, 2, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                break;
                            case 8:
                                if (cars[_f.local_780].position > 9) {
                                    play_commentary(0x45, 0, 7, (char)drivers[cars[_f.local_780].driver].id, 0, 0, 0);
                                }
                                else {
                                    play_commentary(0x45, 0, 0xd, 0, 0, 0, 0);
                                }
                                break;
                            }
                        }
                    }
                }
            }
        }
        _f.local_744--;
    } while (_f.local_744 > 0 && FUN_00520e50() == 0);
LAB_00492b09:
    ;
    FUN_0049de50();
    _f.local_754 = 0;
    if (race_view_on == 0) {
        for (_f.local_780 = 0; _f.local_780 < 0x27; _f.local_780++) {
            if (cars[_f.local_780].status < 8) {
                cars[_f.local_780].hidden = 0;
                if (track_number == 5 || track_number == 0xf) {
                    if (track_number == 5) {
                        if (cars[_f.local_780].track_position >= 0x77c && cars[_f.local_780].track_position <= 0x8b8) {
                            cars[_f.local_780].hidden = 1;
                        }
                    }
                    else {
                        if (cars[_f.local_780].track_position >= 0x59e && cars[_f.local_780].track_position <= 0x5e8) {
                            cars[_f.local_780].hidden = 1;
                        }
                    }
                }
            }
        }
    }
    else {
        if (race_view_on != 0 && windows[0].page_draw == (int)draw_race_page) {
            for (_f.local_780 = 0; _f.local_780 < 0x27; _f.local_780++) {
                if (cars[_f.local_780].status < 8) {
                    *(int *)(_f.local_730 + _f.local_780 * 0x18) = cars[_f.local_780].x;
                    *(int *)(_f.local_72c + _f.local_780 * 0x18) = cars[_f.local_780].y;
                    *(int *)(_f.local_728 + _f.local_780 * 0x18) = 0;
                    *(int *)(_f.local_734 + _f.local_780 * 0x18) = *(int *)(_f.local_728 + _f.local_780 * 0x18);
                    cars[_f.local_780].hidden = 0;
                    if (track_number == 5 || track_number == 0xf) {
                        if (track_number == 5) {
                            if (cars[_f.local_780].track_position >= 0x77c && cars[_f.local_780].track_position <= 0x8b8) {
                                cars[_f.local_780].hidden = 1;
                            }
                        }
                        else {
                            if (cars[_f.local_780].track_position >= 0x59e && cars[_f.local_780].track_position <= 0x5e8) {
                                cars[_f.local_780].hidden = 1;
                            }
                        }
                    }
                }
                else {
                    *(int *)(_f.local_728 + _f.local_780 * 0x18) = 1;
                    *(int *)(_f.local_734 + _f.local_780 * 0x18) = *(int *)(_f.local_728 + _f.local_780 * 0x18);
                }
            }
            for (_f.local_780 = _f.local_190; (_f.local_a8 + 0) > _f.local_780; _f.local_780++) {
                if (cars[_f.local_780].state == 0x8c) {
                    _f.local_748 = cars[_f.local_780].lane_offset;
                    _f.local_c4 = 0x4000;
                    *(int *)(_f.local_730 + _f.local_754 * 0x18) = (cars[_f.local_780].x - 9 < 0x265 ? cars[_f.local_780].x - 9 : 0x265) > 1 ? (cars[_f.local_780].x - 9 < 0x265 ? cars[_f.local_780].x - 9 : 0x265) : 1;
                    *(int *)(_f.local_72c + _f.local_754 * 0x18) = (cars[_f.local_780].y - 9 < 0x179 ? cars[_f.local_780].y - 9 : 0x179) > 1 ? (cars[_f.local_780].y - 9 < 0x179 ? cars[_f.local_780].y - 9 : 0x179) : 1;
                    restore_area(*(int *)(_f.local_730 + _f.local_754 * 0x18), *(int *)(_f.local_72c + _f.local_754 * 0x18), 0x1a, 0x1a);
                    draw_picture(_f.local_748, *(int *)(_f.local_730 + _f.local_754 * 0x18), *(int *)(_f.local_72c + _f.local_754 * 0x18), 0x1a, 0x1a, (int)DAT_00661210);
                    show_area(*(int *)(_f.local_730 + _f.local_754 * 0x18), *(int *)(_f.local_72c + _f.local_754 * 0x18), 0x1a, 0x1a);
                }
                else {
                    FUN_004940e0(_f.local_780);
                }
            }
            _f.local_754 = 0;
            for (_f.local_780 = 0; _f.local_780 < 0x26; _f.local_780++) {
                if (*(int *)(_f.local_734 + _f.local_780 * 0x18) == 0) {
                    _f.local_ac = *(int *)(_f.local_730 + _f.local_780 * 0x18) < *(int *)(_f.local_73c + _f.local_780 * 0x18) ? *(int *)(_f.local_730 + _f.local_780 * 0x18) : *(int *)(_f.local_73c + _f.local_780 * 0x18);
                    _f.local_75c = (*(int *)(_f.local_730 + _f.local_780 * 0x18) > *(int *)(_f.local_73c + _f.local_780 * 0x18) ? *(int *)(_f.local_730 + _f.local_780 * 0x18) : *(int *)(_f.local_73c + _f.local_780 * 0x18)) + 0xc;
                    _f.local_bc = ((&*(int *)(_f.local_738 + _f.local_780 * 0x18))[0] + 0) < *(int *)(_f.local_72c + _f.local_780 * 0x18) ? ((&*(int *)(_f.local_738 + _f.local_780 * 0x18))[0] + 0) : *(int *)(_f.local_72c + _f.local_780 * 0x18);
                    _f.local_768 = (((&*(int *)(_f.local_738 + _f.local_780 * 0x18))[0] + 0) > *(int *)(_f.local_72c + _f.local_780 * 0x18) ? ((&*(int *)(_f.local_738 + _f.local_780 * 0x18))[0] + 0) : *(int *)(_f.local_72c + _f.local_780 * 0x18)) + 0xc;
                    *(int *)(_f.local_734 + _f.local_780 * 0x18) = 1;
                    for (_f.local_754 = _f.local_780 + 1; _f.local_754 < 0x27; _f.local_754++) {
                        if ((*(int *)(_f.local_734 + _f.local_754 * 0x18) == 0 && *(int *)(_f.local_73c + _f.local_754 * 0x18) > _f.local_ac && *(int *)(_f.local_73c + _f.local_754 * 0x18) < _f.local_75c && *(int *)(_f.local_738 + _f.local_754 * 0x18) > _f.local_bc && *(int *)(_f.local_738 + _f.local_754 * 0x18) < _f.local_768) || (*(int *)(_f.local_73c + _f.local_754 * 0x18) > _f.local_ac && *(int *)(_f.local_73c + _f.local_754 * 0x18) < _f.local_75c && *(int *)(_f.local_738 + _f.local_754 * 0x18) + 0xc > _f.local_bc && *(int *)(_f.local_738 + _f.local_754 * 0x18) + 0xc < _f.local_768) || (*(int *)(_f.local_73c + _f.local_754 * 0x18) + 0xc > _f.local_ac && *(int *)(_f.local_73c + _f.local_754 * 0x18) + 0xc < _f.local_75c && *(int *)(_f.local_738 + _f.local_754 * 0x18) + 0xc > _f.local_bc && *(int *)(_f.local_738 + _f.local_754 * 0x18) + 0xc < _f.local_768) || (*(int *)(_f.local_73c + _f.local_754 * 0x18) + 0xc > _f.local_ac && *(int *)(_f.local_73c + _f.local_754 * 0x18) + 0xc < _f.local_75c && *(int *)(_f.local_738 + _f.local_754 * 0x18) > _f.local_bc && *(int *)(_f.local_738 + _f.local_754 * 0x18) < _f.local_768)) {
                            _f.local_ac = *(int *)(_f.local_73c + _f.local_754 * 0x18) < _f.local_ac ? *(int *)(_f.local_73c + _f.local_754 * 0x18) : _f.local_ac;
                            _f.local_75c = *(int *)(_f.local_73c + _f.local_754 * 0x18) + 0xc > _f.local_75c ? *(int *)(_f.local_73c + _f.local_754 * 0x18) + 0xc : _f.local_75c;
                            _f.local_bc = *(int *)(_f.local_738 + _f.local_754 * 0x18) < _f.local_bc ? *(int *)(_f.local_738 + _f.local_754 * 0x18) : _f.local_bc;
                            _f.local_768 = *(int *)(_f.local_738 + _f.local_754 * 0x18) + 0xc > _f.local_768 ? *(int *)(_f.local_738 + _f.local_754 * 0x18) + 0xc : _f.local_768;
                            *(int *)(_f.local_734 + _f.local_754 * 0x18) = 1;
                        }
                        if (*(int *)(_f.local_728 + _f.local_754 * 0x18) == 0 && ((*(int *)(_f.local_730 + _f.local_754 * 0x18) > _f.local_ac && *(int *)(_f.local_730 + _f.local_754 * 0x18) < _f.local_75c && *(int *)(_f.local_72c + _f.local_754 * 0x18) > _f.local_bc && *(int *)(_f.local_72c + _f.local_754 * 0x18) < _f.local_768) || (*(int *)(_f.local_730 + _f.local_754 * 0x18) > _f.local_ac && *(int *)(_f.local_730 + _f.local_754 * 0x18) < _f.local_75c && *(int *)(_f.local_72c + _f.local_754 * 0x18) + 0xc > _f.local_bc && *(int *)(_f.local_72c + _f.local_754 * 0x18) + 0xc < _f.local_768) || (*(int *)(_f.local_730 + _f.local_754 * 0x18) + 0xc > _f.local_ac && *(int *)(_f.local_730 + _f.local_754 * 0x18) + 0xc < _f.local_75c && *(int *)(_f.local_72c + _f.local_754 * 0x18) + 0xc > _f.local_bc && *(int *)(_f.local_72c + _f.local_754 * 0x18) + 0xc < _f.local_768) || (*(int *)(_f.local_730 + _f.local_754 * 0x18) + 0xc > _f.local_ac && *(int *)(_f.local_730 + _f.local_754 * 0x18) + 0xc < _f.local_75c && *(int *)(_f.local_72c + _f.local_754 * 0x18) > _f.local_bc && *(int *)(_f.local_72c + _f.local_754 * 0x18) < _f.local_768))) {
                            _f.local_ac = *(int *)(_f.local_730 + _f.local_754 * 0x18) < _f.local_ac ? *(int *)(_f.local_730 + _f.local_754 * 0x18) : _f.local_ac;
                            _f.local_75c = *(int *)(_f.local_730 + _f.local_754 * 0x18) + 0xc > _f.local_75c ? *(int *)(_f.local_730 + _f.local_754 * 0x18) + 0xc : _f.local_75c;
                            _f.local_bc = *(int *)(_f.local_72c + _f.local_754 * 0x18) < _f.local_bc ? *(int *)(_f.local_72c + _f.local_754 * 0x18) : _f.local_bc;
                            _f.local_768 = *(int *)(_f.local_72c + _f.local_754 * 0x18) + 0xc > _f.local_768 ? *(int *)(_f.local_72c + _f.local_754 * 0x18) + 0xc : _f.local_768;
                            *(int *)(_f.local_728 + _f.local_754 * 0x18) = 1;
                        }
                    }
                    show_area((_f.local_ac < 0x280 ? _f.local_ac : 0x280) > 0 ? (_f.local_ac < 0x280 ? _f.local_ac : 0x280) : 0, (_f.local_bc < 0x1cc ? _f.local_bc : 0x1cc) > 0 ? (_f.local_bc < 0x1cc ? _f.local_bc : 0x1cc) : 0, (_f.local_75c - _f.local_ac < 0x280 ? _f.local_75c - _f.local_ac : 0x280) > 1 ? (_f.local_75c - _f.local_ac < 0x280 ? _f.local_75c - _f.local_ac : 0x280) : 1, (_f.local_768 - _f.local_bc < 0x1cc ? _f.local_768 - _f.local_bc : 0x1cc) > 1 ? (_f.local_768 - _f.local_bc < 0x1cc ? _f.local_768 - _f.local_bc : 0x1cc) : 1);
                }
            }
            for (_f.local_780 = 0; (car_count + 0) > _f.local_780; _f.local_780++) {
                if (*(int *)(_f.local_728 + _f.local_780 * 0x18) == 0) {
                    show_area(*(int *)(_f.local_730 + _f.local_780 * 0x18), *(int *)(_f.local_72c + _f.local_780 * 0x18), 0xc, 0xc);
                }
                if (*(int *)(_f.local_734 + _f.local_780 * 0x18) == 0) {
                    show_area(*(int *)(_f.local_73c + _f.local_780 * 0x18), *(int *)(_f.local_738 + _f.local_780 * 0x18), 0xc, 0xc);
                }
            }
            if (push_window(find_window(3)) != -1) {
                FUN_004a1580();
                FUN_004f5fd0();
                pop_window();
            }
            if (push_window(find_window(5)) != -1) {
                FUN_004a1580();
                FUN_004f5fd0();
                pop_window();
            }
            redraw_window(find_window(6));
        }
    }
    if (network_mode != 0 && network_player == 0 && (race_view_on != 0 || session_type == 5)) {
        FUN_00531890(0, 0xfe, 0);
    }
    pop_window();
    if (network_mode != 0) {
    }
    goto LAB_004939dc;
    FUN_00528070(1, 0x17, 0);
    FUN_00528070(0, 0x19, 0);
    FUN_00528070(0, 0x1a, 0);
    FUN_00528070(0, 0x18, 0);
    FUN_00528070(0, 0xa, 0);
    FUN_005209f0(0, -1, 2);
LAB_004939dc:
    ;
    if (session_type == 2) {
        FUN_004877e0();
        FUN_004a9060();
        FUN_00528120();
        if (network_mode != 0 && network_mode == 2 && race_view_on == 0 && DAT_0067d82e % 2 == 0 && DAT_006b1cb2 == 1) {
            FUN_004ab2b0();
        }
    }
    if (DAT_0066d3bc % 0x32 == 0) {
        FUN_0052e910();
    }
    if (DAT_0066d3bc >= 0x258) {
        DAT_0066d3bc = 0;
        DAT_0066de62 = 0;
        DAT_0067d82e++;
        if (DAT_0067d82e % 5 == 0) {
            if (network_mode != 0 && network_player == 0) {
                save_or_load(0x80, "Backup.Gps");
            }
            if (session_type == 5 && DAT_0066d1cc == 2) {
                DAT_0066d1cc = 0;
            }
            if (network_mode != 0 && network_player != 0) {
            }
            else {
                if (weather_now < target_weather) {
                    weather_now++;
                    if (weather_now > 3) {
                        play_commentary(0x47, 0, 5, 0, 0, 0, 0);
                    }
                }
                else {
                    if (weather_now > target_weather) {
                        weather_now--;
                    }
                }
                FUN_00481230(1);
                if (network_mode != 0 && network_player == 0 && (race_flags & 8) == 0) {
                    FUN_005329d0(1, 0, 0x66, target_weather, weather_now);
                }
            }
        }
        if (network_mode != 0 && network_player != 0) {
        }
        else {
            DAT_0066d260++;
            if ((DAT_0066d260 + 0) >= DAT_0066d3d0) {
                DAT_0066d260 = 0;
                if (target_weather > 0) {
                    _f.local_780 = 0;
                    if (rand() * 3 / 0x7fff == 1) {
                        target_weather++;
                        if (target_weather > 4) {
                            target_weather = 1;
                        }
                        _f.local_780 = 1;
                    }
                    else {
                        if (rand() * 3 / 0x7fff == 1) {
                            target_weather--;
                            if (target_weather < 1) {
                                target_weather = 4;
                            }
                            _f.local_780 = 1;
                        }
                    }
                    if (_f.local_780 == 1) {
                        if (network_mode != 0 && network_player == 0 && (race_flags & 8) == 0) {
                            FUN_005329d0(1, 0, 0x66, target_weather, weather_now);
                        }
                        DAT_0066de70 = target_weather;
                        FUN_005209f0(-1, -1, 0x14);
                        switch (target_weather) {
                        case 0:
                            break;
                        case 1:
                            play_commentary(0x47, 0, 2, 0, 0, 0, 0);
                            break;
                        default:
                            if (weather_now < 2) {
                                play_commentary(0x47, 0, 1, 0, 0, 0, 0);
                                break;
                            }
                            if (weather_now > target_weather) {
                                play_commentary(0x47, 0, 4, 0, 0, 0, 0);
                            }
                            else {
                                play_commentary(0x47, 0, 3, 0, 0, 0, 0);
                            }
                            break;
                        }
                        FUN_00481230(1);
                    }
                }
            }
        }
    }
    if (FUN_004816f0() > 0) {
        if (race_view_on != 0 || two_cars_view_on != 0) {
            stop_race_clock();
            if (network_mode != 0) {
                for (_f.local_780 = 0; _f.local_780 < 4; _f.local_780++) {
                    *(char *)(_f.local_7dc + _f.local_780) = 0;
                }
                _f.local_754 = FUN_004816f0();
                for (_f.local_780 = 0; _f.local_754 > _f.local_780; _f.local_780++) {
                    if (*(unsigned char *)(_f.local_7dc + cars[*(unsigned char *)(DAT_006510e0 + _f.local_780)].team) == 0) {
                        FUN_00533bf0(cars[*(unsigned char *)(DAT_006510e0 + _f.local_780)].team);
                        FUN_00513300(cars[*(unsigned char *)(DAT_006510e0 + _f.local_780)].team, cars[*(unsigned char *)(DAT_006510e0 + _f.local_780)].seat, 1);
                        *(char *)(_f.local_7dc + *(unsigned char *)(DAT_006510e0 + _f.local_780)) = 1;
                    }
                    return;
                }
            }
            FUN_00481790();
        }
        return;
    }
    else {
        if (FUN_00528050() > 0) {
            FUN_005272f0();
        }
        else {
            show_tv_report_panel();
        }
    }
    if (race_view_on == 0) {
        if (two_cars_view_on != 0) {
        }
        else {
            FUN_00494020();
        }
    }
    else {
        FUN_004f54e0(find_window(1));
        FUN_004f6bb0(focus_car, 0);
    }
}
