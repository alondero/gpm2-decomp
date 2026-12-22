// MATCH: exact
// Oracle function at virtual address 0x0049de50.

#include "transport.h"
#include "result.h"
#include "car.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_0;
extern int unused_1;
extern int network_player;
extern int network_mode;
extern char DAT_00638a32;
extern int DAT_00638ba8;
extern short race_team;
extern short focus_car;
extern short first_finisher;
extern char DAT_00651256[];
extern char DAT_00651258[];
extern char car_order[];
extern short car_count;
extern short race_view_on;
extern unsigned char session_type;
extern unsigned short race_flags;
extern short race_seat;
extern char team_names[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_0071896c[];
extern char DAT_00718984[];
extern char DAT_00718994[];
extern char DAT_00718998[];
extern char DAT_0071899c[];
extern char DAT_007189c0[];
struct block_12 { char bytes[12]; };
extern int draw_number();
extern int draw_text();
extern int text_width();
extern int driver_name();
extern int fill_area();
extern int update_race_panel();
extern int clear_team_times();
extern int car_in_place();
extern int team_car();
extern int car_is_in_pits();
extern int window_is_open();
extern int find_window();
extern int redraw_whole_window();
extern int push_window();
extern int pop_window();
extern int send_packet();
extern int queue_tv_event();
extern int last_split_passed();
extern int split_time();
extern int gap_between_cars();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int abs();
extern int sprintf();
extern int strcpy();

void FUN_0049de50(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int text_3;
        char local_4bc[12];
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int car;
        int local_49c;
        int local_498;
        unsigned char count;
        char local_493[27];
        int local_478;
        int i;
        int j;
        int other_car;
        int local_468;
        int local_464;
        char local_460[40];
        char local_438[4];
        char local_434[152];
        char local_39c[4];
        char local_398[152];
        int car_3;
        char local_2fc[156];
        int y;
        int car_4;
        char local_258[40];
        int local_230;
        int car_5;
        int car_6;
        int local_224;
        int local_220;
        int count_2;
        int car_7;
        int driver;
        short local_210;
        char pad_1[2];
        short local_20c;
        short local_20a;
        short local_208;
        char pad_2[1];
        unsigned char local_205;
        char local_204[156];
        int local_168;
        int local_164;
        char text_8;
        char pad_3[31];
        char local_140[4];
        char local_13c[152];
        int car_8;
        int car_9;
        char pad_4[152];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_220 = (int)_f.local_204;
    _f.local_168 = (int)_f.local_2fc;
    _f.j = 0;
    _f.local_164 = 0;
    _f.count_2 = 0;
    _f.local_464 = 0;
    if (session_type != 5) {
        _f.other_car = 0;
        for (_f.j = 0; _f.j < 3; _f.j++) {
            _f.car_5 = race_team * 3 + _f.j;
            if (cars[_f.car_5].status < 8) {
                *(int *)((char *)&_f.car_9 + _f.other_car * 4) = _f.car_5;
                _f.other_car++;
            }
        }
        _f.car_6 = _f.other_car;
    }
    else {
        for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
            cars[_f.other_car].previous_position = cars[_f.other_car].position;
            *(char *)(_f.local_460 + _f.other_car) = car_in_place(cars[_f.other_car].position - 1);
            *(char *)(_f.local_258 + _f.other_car) = car_in_place(cars[_f.other_car].position + 1);
            *(int *)(_f.local_438 + _f.other_car * 4) = _f.other_car;
            if (!((_f.local_498 = cars[_f.other_car].status == 5 || cars[_f.other_car].status == 0x19 ? 1 : 0) != 0)) {
                *(int *)(_f.local_39c + _f.other_car * 4) = -3;
                *(int *)(_f.local_140 + _f.other_car * 4) = -3;
            }
            else {
                if (cars[_f.other_car].lap <= 0) {
                    *(int *)(_f.local_39c + _f.other_car * 4) = 0x32 - cars[_f.other_car].grid_slot;
                }
                else {
                    *(int *)(_f.local_39c + _f.other_car * 4) = cars[_f.other_car].track_position * 0xbb8 + cars[_f.other_car].speed_step + 0x64;
                }
                if (cars[_f.other_car].state == 0x85 || cars[_f.other_car].state == 0x86) {
                    *(int *)(_f.local_140 + _f.other_car * 4) = cars[_f.other_car].lap - 1;
                }
                else {
                    *(int *)(_f.local_140 + _f.other_car * 4) = cars[_f.other_car].lap;
                }
            }
        }
        for (_f.other_car = 0; _f.other_car < 0x26; _f.other_car++) {
            for (_f.i = 0; _f.i < 0x26; _f.i++) {
                if ((*(int *)(_f.local_13c + _f.i * 4) + 0) > *(int *)(_f.local_140 + _f.i * 4)) {
                    _f.local_468 = *(int *)(_f.local_398 + _f.i * 4);
                    *(int *)(_f.local_398 + _f.i * 4) = *(int *)(_f.local_39c + _f.i * 4);
                    *(int *)(_f.local_39c + _f.i * 4) = _f.local_468;
                    _f.local_230 = *(int *)(_f.local_13c + _f.i * 4);
                    *(int *)(_f.local_13c + _f.i * 4) = *(int *)(_f.local_140 + _f.i * 4);
                    *(int *)(_f.local_140 + _f.i * 4) = _f.local_230;
                    _f.local_230 = *(int *)(_f.local_434 + _f.i * 4);
                    *(int *)(_f.local_434 + _f.i * 4) = *(int *)(_f.local_438 + _f.i * 4);
                    *(int *)(_f.local_438 + _f.i * 4) = _f.local_230;
                    continue;
                }
                if (*(int *)(_f.local_13c + ((&_f.i)[0] + 0) * 4) == *(int *)(_f.local_140 + _f.i * 4) && *(int *)(_f.local_398 + ((&_f.i)[0] + 0) * 4) >= *(int *)(_f.local_39c + _f.i * 4)) {
                    _f.local_468 = *(int *)(_f.local_398 + _f.i * 4);
                    *(int *)(_f.local_398 + _f.i * 4) = *(int *)(_f.local_39c + _f.i * 4);
                    *(int *)(_f.local_39c + _f.i * 4) = _f.local_468;
                    _f.local_230 = *(int *)(_f.local_13c + _f.i * 4);
                    *(int *)(_f.local_13c + _f.i * 4) = *(int *)(_f.local_140 + _f.i * 4);
                    *(int *)(_f.local_140 + _f.i * 4) = _f.local_230;
                    _f.local_230 = *(int *)(_f.local_434 + _f.i * 4);
                    *(int *)(_f.local_434 + _f.i * 4) = *(int *)(_f.local_438 + _f.i * 4);
                    *(int *)(_f.local_438 + _f.i * 4) = _f.local_230;
                    continue;
                }
            }
        }
        for (_f.other_car = 0; _f.other_car < 0x1a; _f.other_car++) {
            cars[*(int *)(_f.local_438 + _f.other_car * 4)].position = _f.other_car;
            *(short *)(car_order + _f.other_car * 2) = *(int *)(_f.local_438 + _f.other_car * 4);
            *(int *)((char *)&_f.car_9 + _f.other_car * 4) = *(int *)(_f.local_438 + _f.other_car * 4);
        }
        if (network_mode != 0 && network_player == 0 && race_view_on != 0) {
            _f.local_478 = (int)_f.local_493;
            _f.count = 0;
            for (_f.other_car = 3; _f.other_car < 0x1a; _f.other_car++) {
                if (teams[cars[_f.other_car].team].control == 1 && cars[_f.other_car].previous_position != cars[_f.other_car].position) {
                    *(char *)(_f.local_478) = (char)_f.other_car;
                    _f.local_478++;
                    *(char *)(_f.local_478) = *(char *)(_f.other_car * 0x606 + DAT_00638ba8 + 0xc);
                    _f.local_478++;
                    _f.count++;
                }
            }
            if (_f.count != 0) {
                send_packet(0x5b, 0, 0xfe, 0, (int)&_f.count, _f.local_478 - (int)&_f.count);
            }
        }
    }
    update_race_panel(0x40, 1);
    if (session_type == 5) {
        for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
            if (cars[_f.other_car].status < 8) {
                if (cars[_f.other_car].previous_position > cars[_f.other_car].position && DAT_00638a32 > 0 && first_finisher == -1) {
                    if (cars[_f.other_car].state != 0x82 && (cars[_f.other_car].lane_marker == 0x71 || cars[_f.other_car].lane_marker == 0x72 || cars[_f.other_car].lane_marker == 0x3e8)) {
                        _f.car_3 = car_in_place(cars[_f.other_car].position + 1);
                        if (*(unsigned char *)(_f.local_258 + _f.other_car) != _f.car_3) {
                            queue_tv_event(_f.car_3, _f.other_car, 1);
                        }
                    }
                    break;
                }
                else {
                    if (cars[_f.other_car].previous_position < cars[_f.other_car].position && DAT_00638a32 > 0 && first_finisher == -1) {
                        if (cars[_f.other_car].state != 0x82 && cars[_f.other_car].state != 0x84 && cars[_f.other_car].state != 0x85 && cars[_f.other_car].state != 0x86) {
                            _f.car_3 = car_in_place(cars[_f.other_car].position - 1);
                            if ((cars[_f.car_3].lane_marker == 0x71 || cars[_f.car_3].lane_marker == 0x72 || cars[_f.car_3].lane_marker == 0x3e8) && *(unsigned char *)(_f.local_460 + _f.other_car) != _f.car_3) {
                                queue_tv_event(_f.other_car, _f.car_3, 0xa);
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    if (window_is_open(5) == 0 || car_count == 0) {
    }
    else {
        push_window(find_window(5));
        if (session_type == 5) {
        }
        else {
            pop_window();
            return;
        }
        if ((race_flags & 0x200) != 0) {
        }
        else {
            clear_team_times();
            pop_window();
            return;
        }
        text_colour = 0xa;
        _f.car_7 = team_car(race_seat, race_team);
        if ((focus_car + 0) != _f.car_7) {
            focus_car = _f.car_7;
        }
        for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
            _f.car_8 = *(int *)((char *)&_f.car_9 + _f.other_car * 4);
            _f.car_8 = _f.other_car;
            *(int *)(_f.local_438 + _f.other_car * 4) = _f.car_8;
            if (!((_f.local_49c = cars[_f.car_8].status == 5 || cars[_f.car_8].status == 0x19 ? 1 : 0) != 0)) {
                *(int *)(_f.local_39c + _f.other_car * 4) = -3;
                *(int *)(_f.local_140 + _f.other_car * 4) = -3;
            }
            else {
                *(int *)(_f.local_39c + _f.other_car * 4) = race_times[_f.car_8].fraction / 0x64 + *(short *)(DAT_00651256 + _f.car_8 * 0xe) * 0x57e40 + ((short (*)[7])DAT_00651258)[_f.car_8][0] * 0x1770 + ((&race_times[_f.car_8].seconds)[0] + 0) * 0x64;
                *(int *)(_f.local_140 + _f.other_car * 4) = race_times[_f.car_8].laps;
            }
        }
        for (_f.other_car = 0; _f.other_car < 0x26; _f.other_car++) {
            for (_f.i = 0; _f.i < 0x26; _f.i++) {
                if ((*(int *)(_f.local_13c + _f.i * 4) + 0) > *(int *)(_f.local_140 + _f.i * 4)) {
                    _f.local_468 = *(int *)(_f.local_398 + _f.i * 4);
                    *(int *)(_f.local_398 + _f.i * 4) = *(int *)(_f.local_39c + _f.i * 4);
                    *(int *)(_f.local_39c + _f.i * 4) = _f.local_468;
                    _f.local_230 = *(int *)(_f.local_13c + _f.i * 4);
                    *(int *)(_f.local_13c + _f.i * 4) = *(int *)(_f.local_140 + _f.i * 4);
                    *(int *)(_f.local_140 + _f.i * 4) = _f.local_230;
                    _f.local_230 = *(int *)(_f.local_434 + _f.i * 4);
                    *(int *)(_f.local_434 + _f.i * 4) = *(int *)(_f.local_438 + _f.i * 4);
                    *(int *)(_f.local_438 + _f.i * 4) = _f.local_230;
                    continue;
                }
                if (*(int *)(_f.local_13c + ((&_f.i)[0] + 0) * 4) == *(int *)(_f.local_140 + _f.i * 4) && *(int *)(_f.local_398 + ((&_f.i)[0] + 0) * 4) < *(int *)(_f.local_39c + _f.i * 4)) {
                    _f.local_468 = *(int *)(_f.local_398 + _f.i * 4);
                    *(int *)(_f.local_398 + _f.i * 4) = *(int *)(_f.local_39c + _f.i * 4);
                    *(int *)(_f.local_39c + _f.i * 4) = _f.local_468;
                    _f.local_230 = *(int *)(_f.local_13c + _f.i * 4);
                    *(int *)(_f.local_13c + _f.i * 4) = *(int *)(_f.local_140 + _f.i * 4);
                    *(int *)(_f.local_140 + _f.i * 4) = _f.local_230;
                    _f.local_230 = *(int *)(_f.local_434 + _f.i * 4);
                    *(int *)(_f.local_434 + _f.i * 4) = *(int *)(_f.local_438 + _f.i * 4);
                    *(int *)(_f.local_438 + _f.i * 4) = _f.local_230;
                    continue;
                }
            }
        }
        for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
            *(int *)((char *)&_f.car_9 + _f.other_car * 4) = *(int *)(_f.local_438 + _f.other_car * 4);
        }
        _f.car_4 = _f.car_9;
        if (cars[focus_car].position < 6 || (unsigned char)team_transport[race_team].cars_sent_out == 0) {
            _f.car_7 = 0;
        }
        else {
            if (cars[focus_car].position > 0x14) {
                _f.car_7 = 0x14;
            }
            else {
                _f.car_7 = cars[focus_car].position - 3;
            }
        }
        if (session_type != 5) {
            _f.car_7 = 0;
        }
        _f.count_2 = _f.car_7;
        _f.j = _f.car_7;
        if (session_type == 5) {
            _f.car = 6;
        }
        else {
            _f.car = _f.car_6;
        }
        _f.local_4 = _f.j + _f.car;
        _f.y = 0x20;
        for (; (_f.local_4 + 0) > _f.j; _f.j++) {
            _f.y += 0xf;
            _f.car_5 = *(int *)((char *)&_f.car_9 + _f.count_2 * 4);
            fill_area(0x1e, _f.y, 0x104, 0xf, 0xb);
            cars[_f.car_5].field_010 = cars[_f.car_5].position;
            _f.driver = cars[_f.car_5].driver;
            draw_text(driver_name(_f.driver), 0x2e, _f.y, 0);
            sprintf((int)&_f.text_8, (int)DAT_0071896c, cars[_f.car_5].lap);
            draw_text((int)&_f.text_8, 0x120 - text_width((int)&_f.text_8, 0), _f.y, 0);
            draw_text((int)(team_names + teams[cars[_f.car_5].team].name * 0x14), 0x9f, _f.y, 0);
            if (cars[_f.car_5].state == 0x82) {
                LoadStringA(app_instance, 0x1c00, (int)text_buffer, 0xff);
                _f.text_7 = (int)text_buffer;
                draw_text(_f.text_7, 0x21, _f.y, 0);
                LoadStringA(app_instance, 0x2672, (int)text_buffer, 0xff);
                _f.text_6 = (int)text_buffer;
                draw_text(_f.text_6, 0xd7, _f.y, 0);
            }
            else {
                draw_number(_f.j + 1, 0x21, _f.y, 0);
                if ((cars[_f.car_5].laps_since_pit < 0 && cars[_f.car_5].lap > 1 && cars[_f.car_4].last_split == 0) || cars[_f.car_5].state == 0x8d || (char)car_is_in_pits(_f.car_5) != 0) {
                    LoadStringA(app_instance, 0x2671, (int)text_buffer, 0xff);
                    _f.text_5 = (int)text_buffer;
                    strcpy((int)&_f.text_8, _f.text_5);
                }
                else {
                    if (session_type == 5 && cars[_f.car_5].laps_since_pit <= 1 && cars[_f.car_5].time_at_split_1[0] == -1) {
                        LoadStringA(app_instance, 0x2672, (int)text_buffer, 0xff);
                        _f.text_4 = (int)text_buffer;
                        strcpy((int)&_f.text_8, _f.text_4);
                    }
                    else {
                        if (session_type != 5 || cars[_f.car_5].state == 0x87) {
                            if (session_type == 5) {
                                sprintf((int)&_f.text_8, "%.1d.%.2d:%.2d.%.3d", cars[_f.car_5].race_hours, cars[_f.car_5].race_minutes, cars[_f.car_5].race_seconds, cars[*(int *)((char *)&_f.car_9 + _f.count_2 * 4)].race_fraction);
                            }
                            else {
                                sprintf((int)&_f.text_8, (int)DAT_00718984, cars[_f.car_5].lap_minutes, cars[_f.car_5].lap_seconds, cars[_f.car_5].lap_fraction);
                            }
                        }
                        else {
                            *(struct block_12 *)&_f.local_210 = *(struct block_12 *)(gap_between_cars((int)_f.local_4bc, _f.car_4, _f.car_5));
                            if (_f.local_210 == 0) {
                                if (_f.j == 0) {
                                    _f.text_8 = 0;
                                }
                                else {
                                    if (_f.local_205 != 0 && _f.car_4 != _f.car_5) {
                                        draw_text((int)DAT_00718994, 0xd2, _f.y, 0);
                                    }
                                    else {
                                        if (_f.local_205 == 0) {
                                            draw_text((int)DAT_00718998, 0xd2, _f.y, 0);
                                        }
                                    }
                                    sprintf((int)&_f.text_8, (int)DAT_0071899c, abs(_f.local_20c), abs(_f.local_20a), abs(_f.local_208));
                                }
                            }
                            else {
                                LoadStringA(app_instance, 0x2672, (int)text_buffer, 0xff);
                                _f.text_3 = (int)text_buffer;
                                strcpy((int)&_f.text_8, _f.text_3);
                            }
                        }
                    }
                }
                if (_f.j != 0) {
                    draw_text((int)&_f.text_8, 0xd8, _f.y, 0);
                }
            }
            _f.count_2++;
        }
        if (_f.car_7 == 0 && session_type == 5 && car_count != 0) {
            if ((char)car_is_in_pits(_f.car_4) != 0 || (cars[_f.car_4].laps_since_pit <= 0 && cars[_f.car_4].lap > 1 && cars[_f.car_4].last_split == 0) || cars[_f.car_4].state == 0x8d) {
                LoadStringA(app_instance, 0x2671, (int)text_buffer, 0xff);
                _f.text_2 = (int)text_buffer;
                strcpy((int)&_f.text_8, _f.text_2);
            }
            else {
                if ((race_flags & 8) != 0) {
                    sprintf((int)&_f.text_8, "%d:%.2d:%.2d.%.3d", cars[_f.car_9].lap_hours, cars[_f.car_9].lap_minutes, cars[_f.car_9].lap_seconds, cars[_f.car_9].lap_fraction);
                }
                else {
                    _f.j = last_split_passed(_f.car_4);
                    if (cars[_f.car_4].laps_since_pit <= 1 && cars[_f.car_4].time_at_split_1[0] == -1) {
                        LoadStringA(app_instance, 0x2672, (int)text_buffer, 0xff);
                        _f.text = (int)text_buffer;
                        strcpy((int)&_f.text_8, _f.text);
                    }
                    else {
                        _f.local_224 = split_time(_f.car_4, _f.j);
                        sprintf((int)&_f.text_8, (int)DAT_007189c0, *(short *)(_f.local_224 + 2), *(short *)(_f.local_224 + 4), *(short *)(_f.local_224 + 6), *(short *)(_f.local_224 + 8));
                    }
                }
            }
            draw_text((int)&_f.text_8, 0xd8, 0x2f, 0);
        }
        redraw_whole_window();
        pop_window();
    }
}
