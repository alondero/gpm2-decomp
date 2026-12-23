// MATCH: exact
// Oracle function at virtual address 0x00465ab0.


#include "text.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern char compare_unsigned[];
extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern unsigned char season_number;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int scratch_buffer;
extern char part_count[];
extern char component_names[];
extern int draw_text();
extern int draw_line();
extern int text_width();
extern int draw_bevel();
extern int driver_name();
extern int draw_picture();
extern int draw_page_background();
extern int load_helmet();
extern int find_driver();
extern int part_name();
extern int work_out_performance();
extern int draw_page_title();
extern int draw_range_bar();
extern int driver_aids_are_outdated();
extern int gearbox_is_strong_enough();
extern int cooling_is_good_enough();
extern int part_can_be_changed();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memset();
extern int qsort();
extern int sprintf();
extern int strcat();
extern int strchr();
extern int strcpy();

// Below the declarations, because above them it would change the operand order.
#include "rules.h"
#include "engine.h"
#include "part.h"
#include "chassis.h"
#include "team.h"

/* The best and the worst value of all cars: parts 0 to 18, research lines 19 to 27, then what the engine and the car reach. */
struct range {
    int most;
    int least;
    int unknown_08;
};

void draw_mechanics_report_page(void)
{
#pragma pack(push, 1)
    struct {
        int seat;
        int i;
        int component;
        int team;
        int local_7f4;
        int table;
        unsigned char local_7ec;
        char pad_1[1];
        int local_7ea;
        unsigned char local_7e6;
        char pad_2[1];
        int local_7e4;
        unsigned char local_7e0;
        char pad_3[151];
        struct range range[40];
        int value;
        int part;
        int local_560;
        int part_3;
        int j;
        int text_17;
        int y;
        int line_progress_10;
        char reasons[8][100];
        int x;
        int height;
        int other_part;
        int y_2;
        int local_218[4];
        int width;
        int last;
        char text_18;
        char pad_29[499];
        int count;
        int local_8;
        int first;
    } _f;
#pragma pack(pop)

    _f.x = 0xaa;
    _f.width = 0x190;
    _f.y = 0x6e;
    _f.height = 0x10;
    _f.local_218[0] = 0xc;
    _f.local_218[1] = 0xb;
    _f.local_218[2] = 1;
    _f.local_218[3] = 0x11;
    work_out_performance(0);
    memset((int)_f.range, 0, 0x1e0);
    for (_f.local_7f4 = 0; _f.local_7f4 < 0x28; _f.local_7f4++) {
        _f.range[_f.local_7f4].least = 0x7fff;
    }
    _f.other_part = (int)(chassis[page_choice_1][page_choice_2].part);
    for (_f.team = 0; _f.team < 0xd; _f.team++) {
        if (teams[_f.team].control != 2) {
            for (_f.seat = 0; _f.seat < 3; _f.seat++) {
                _f.part = (int)(chassis[_f.team][_f.seat].part);
                for (_f.component = 0; _f.component < 0x13; _f.component++) {
                    part_name(_f.team, _f.seat, _f.component, 0, (int)&_f.line_progress_10);
                    if (_f.range[_f.component].most < _f.line_progress_10) {
                        _f.range[_f.component].most = _f.line_progress_10;
                    }
                    if (_f.range[_f.component].least > _f.line_progress_10) {
                        _f.range[_f.component].least = _f.line_progress_10;
                    }
                }
                for (_f.component = 0; _f.component < 9; _f.component++) {
                    _f.line_progress_10 = teams[_f.team].line_progress[_f.component];
                    if (_f.range[_f.component + 0x13].most < _f.line_progress_10) {
                        _f.range[_f.component + 0x13].most = _f.line_progress_10;
                    }
                    if (_f.range[_f.component + 0x13].least > _f.line_progress_10) {
                        _f.range[_f.component + 0x13].least = _f.line_progress_10;
                    }
                }
                if (*(short *)(_f.part + 0x80) > _f.range[31].most) {
                    _f.range[31].most = *(short *)(_f.part + 0x80);
                }
                if (*(short *)(_f.part + 0x80) < _f.range[31].least) {
                    _f.range[31].least = *(short *)(_f.part + 0x80);
                }
                if (*(short *)(_f.part + 0x82) > _f.range[30].most) {
                    _f.range[30].most = *(short *)(_f.part + 0x82);
                }
                if (*(short *)(_f.part + 0x82) < _f.range[30].least) {
                    _f.range[30].least = *(short *)(_f.part + 0x82);
                }
                if (*(short *)(_f.part + 0x7c) > _f.range[32].most) {
                    _f.range[32].most = *(short *)(_f.part + 0x7c);
                }
                if (*(short *)(_f.part + 0x7c) < _f.range[32].least) {
                    _f.range[32].least = *(short *)(_f.part + 0x7c);
                }
                if (*(short *)(_f.part + 0x7e) > _f.range[34].most) {
                    _f.range[34].most = *(short *)(_f.part + 0x7e);
                }
                if (*(short *)(_f.part + 0x7e) < _f.range[34].least) {
                    _f.range[34].least = *(short *)(_f.part + 0x7e);
                }
                if (engines[teams[_f.team].engine].horsepower > _f.range[33].most) {
                    _f.range[33].most = engines[teams[_f.team].engine].horsepower;
                }
                if (engines[teams[_f.team].engine].horsepower < _f.range[33].least) {
                    _f.range[33].least = engines[teams[_f.team].engine].horsepower;
                }
            }
        }
    }
    draw_page_background(0x5b);
    draw_page_title();
    text_colour = 0xb;
    draw_text(load_text(0x264e), 0x1e, 0x4a, 4);
    if (page_context == 7) {
        _f.local_7f4 = find_driver(page_choice_1, page_choice_2) - 1;
        if (_f.local_7f4 != -1) {
            load_helmet(_f.local_7f4);
            draw_picture(0, 0x21f, 0x20, 0x40, 0x40, scratch_buffer);
            text_colour = 0xb;
            draw_text(driver_name(_f.local_7f4), 0x212 - text_width(driver_name(_f.local_7f4), 0), 0x2d, 0);
        }
        else {
            draw_text(load_text(0x19e8), 0x212 - text_width(load_text(0x19e8), 0), 0x2d, 0);
        }
    }
    text_colour = 0xdc;
    for (_f.j = 0; _f.j < 6; _f.j++) {
        _f.text_18 = 0;
        _f.count = 0;
        switch (_f.j) {
        case 0:
            _f.value = *(short *)(_f.other_part + 0x82);
            _f.last = _f.range[30].most;
            _f.first = 0;
            if (engines[teams[page_choice_1].engine].horsepower != _f.range[33].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), load_text(0x265a));
            }
            if ((rules.banned_driver_aids & 4) == 0 && teams[page_choice_1].line_progress[2] != _f.range[21].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 21 * 4));
            }
            if (*(unsigned char *)(_f.other_part + 5) != _f.range[5].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 5 * 4));
            }
            if (*(unsigned char *)(_f.other_part + 6) != _f.range[6].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 6 * 4));
            }
            if (_f.count > 3) {
                _f.count = 3;
            }
            if (_f.count == 0) {
                strcpy((int)&_f.text_18, load_text(0x2658));
                _f.value = _f.last;
            }
            else {
                sprintf((int)&_f.text_18, load_text(_f.count + 0x264f), (int)_f.reasons[0], (int)_f.reasons[1], (int)_f.reasons[2], (int)_f.reasons[3]);
            }
            if (gearbox_is_strong_enough(page_choice_1, page_choice_2, engines[teams[page_choice_1].engine].horsepower) == 0) {
                strcat((int)&_f.text_18, "~");
                strcat(strchr((int)&_f.text_18, 0), load_text(0x2657));
            }
            if (cooling_is_good_enough(page_choice_1, page_choice_2) == 0) {
                strcat((int)&_f.text_18, "~");
                strcat(strchr((int)&_f.text_18, 0), load_text(0x265b));
                for (_f.i = 0; _f.i < 4; _f.i++) {
                    _f.component = _f.local_218[_f.i];
                    if (part_can_be_changed(page_choice_1, page_choice_2, _f.component) != 0) {
                        part_name(page_choice_1, page_choice_2, _f.component, 0, (int)&_f.part_3);
                        if (teams[(&player_team)[0]].part_owned[_f.component][_f.part_3 + 1] < 0x10) {
                            sprintf(strchr((int)&_f.text_18, 0), load_text(0x265e), *(int *)(component_names + _f.component * 4));
                            _f.local_7f4 = 0;
                            _f.i = 0x64;
                        }
                    }
                }
                if (_f.i < 0x64) {
                    for (_f.i = 0; _f.i < 4; _f.i++) {
                        _f.component = _f.local_218[_f.i];
                        if (teams[player_team].part_owned[_f.component][*(unsigned char *)(part_count + _f.component) - 1] != *(unsigned char *)(part_count + _f.component) - 1) {
                            sprintf(strchr((int)&_f.text_18, 0), load_text(0x265f), *(int *)(component_names + _f.component * 4));
                            _f.local_7f4 = 0;
                            _f.i = 0x64;
                        }
                    }
                }
            }
            break;
        case 1:
            _f.value = *(short *)(_f.other_part + 0x80);
            _f.last = _f.range[31].most;
            _f.first = 0;
            if ((rules.banned_driver_aids & 4) == 0 && teams[page_choice_1].line_progress[2] != _f.range[21].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 21 * 4));
            }
            if ((rules.banned_driver_aids & 0x40) == 0 && teams[page_choice_1].line_progress[6] != _f.range[25].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 25 * 4));
            }
            if ((rules.banned_driver_aids & 0x20) == 0 && teams[page_choice_1].line_progress[5] != _f.range[24].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 24 * 4));
            }
            if (*(unsigned char *)(_f.other_part + 6) != _f.range[6].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 6 * 4));
            }
            if (_f.count == 0) {
                strcpy((int)&_f.text_18, load_text(0x2659));
                _f.value = _f.last;
            }
            else {
                if (_f.count > 3) {
                    _f.count = 3;
                }
                sprintf((int)&_f.text_18, load_text(_f.count + 0x264f), (int)_f.reasons[0], (int)_f.reasons[1], (int)_f.reasons[2], (int)_f.reasons[3]);
            }
            break;
        case 2:
            _f.value = _f.range[34].most + _f.range[34].least - *(short *)(_f.other_part + 0x7e);
            _f.last = _f.range[34].most;
            _f.first = _f.range[34].least;
            _f.count = 0;
            if (*(short *)(_f.other_part + 0x7a) < season_number) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), load_text(0x265d));
            }
            if (*(unsigned char *)(_f.other_part + 0xe) != _f.range[14].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 14 * 4));
            }
            if (*(unsigned char *)(_f.other_part + 0xd) != _f.range[13].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 13 * 4));
            }
            if (*(unsigned char *)(_f.other_part + 0xb) != _f.range[11].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 11 * 4));
            }
            if ((rules.banned_driver_aids & 0x10) == 0 && teams[page_choice_1].line_progress[4] != _f.range[23].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 23 * 4));
            }
            if (*(unsigned char *)(_f.other_part + 0x11) != _f.range[17].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 17 * 4));
            }
            if (*(unsigned char *)(_f.other_part + 0xc) != _f.range[12].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 12 * 4));
            }
            if (*(unsigned char *)(_f.other_part + 0x12) != _f.range[18].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 18 * 4));
            }
            if (_f.count == 0) {
                strcpy((int)&_f.text_18, load_text(0x2660));
                _f.value = _f.last;
            }
            else {
                if (_f.count > 3) {
                    _f.count = 3;
                }
                sprintf((int)&_f.text_18, load_text(_f.count + 0x264f), (int)_f.reasons[0], (int)_f.reasons[1], (int)_f.reasons[2], (int)_f.reasons[3]);
            }
            break;
        case 3:
            _f.value = ((&_f.range[32].most)[0]) + _f.range[32].least - *(short *)(_f.other_part + 0x7c);
            _f.last = _f.range[32].most;
            _f.first = _f.range[32].least;
            if ((rules.banned_driver_aids & 0x100) == 0 && teams[page_choice_1].line_progress[8] != _f.range[27].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 27 * 4));
            }
            if ((rules.banned_driver_aids & 0x80) == 0 && teams[page_choice_1].line_progress[7] != _f.range[26].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 26 * 4));
            }
            if ((rules.banned_driver_aids & 8) == 0 && teams[page_choice_1].line_progress[3] != _f.range[22].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 22 * 4));
            }
            if ((rules.banned_driver_aids & 1) == 0 && teams[page_choice_1].line_progress[0] != _f.range[19].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 19 * 4));
            }
            if (driver_aids_are_outdated(page_choice_1, page_choice_2) != 0) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 6 * 4));
            }
            if (*(unsigned char *)(_f.other_part + 4) != _f.range[4].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 4 * 4));
            }
            if (*(unsigned char *)(_f.other_part + 3) != _f.range[3].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 3 * 4));
            }
            if (*(unsigned char *)(_f.other_part + 8) != _f.range[7].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 7 * 4));
            }
            if ((rules.banned_driver_aids & 2) == 0 && teams[page_choice_1].line_progress[1] != _f.range[20].most) {
                strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + 20 * 4));
            }
            if (_f.count == 0) {
                strcpy((int)&_f.text_18, load_text(0x265c));
                _f.value = _f.last;
            }
            else {
                if (_f.count > 3) {
                    _f.count = 3;
                }
                do {
                    sprintf((int)&_f.text_18, load_text(_f.count + 0x264f), (int)_f.reasons[0], (int)_f.reasons[1], (int)_f.reasons[2], (int)_f.reasons[3]);
                    _f.count--;
                } while (text_width((int)&_f.text_18, 0) > 0x1ae);
            }
            for (_f.local_7f4 = 0; _f.local_7f4 < 0x13; _f.local_7f4++) {
                if (*(unsigned char *)(((&_f.local_7f4)[0]) + _f.other_part + 0x56) == 0 && part_can_be_changed(_f.team, _f.seat, _f.local_7f4) != 0) {
                    sprintf((int)&_f.text_18, load_text(0x2709), *(int *)(component_names + _f.local_7f4 * 4));
                    break;
                }
            }
            if (teams[page_choice_1].chassis_test_laps < 0x12c) {
                strcpy((int)&_f.text_18, load_text(0x2710));
            }
            if (teams[page_choice_1].engine_test_laps < 0x64) {
                strcpy((int)&_f.text_18, load_text(0x2710));
            }
            break;
        case 5:
            _f.value = *(short *)(_f.other_part + 0x74);
            _f.last = rules.minimum_weight;
            _f.first = 0;
            if ((_f.last + 0) > _f.value) {
                sprintf((int)&_f.text_18, load_text(0x2648), _f.last - _f.value);
            }
            else {
                if ((_f.last + 0) == _f.value) {
                    sprintf((int)&_f.text_18, load_text(0x2649));
                }
                else {
                    sprintf((int)&_f.text_18, load_text(0x264a), _f.value - _f.last);
                    strcat((int)&_f.text_18, "~");
                    for (_f.component = 0; _f.component < 0x13 && _f.count < 3; _f.component++) {
                        if (part_can_be_changed(page_choice_1, page_choice_2, _f.component) != 0) {
                            part_name(page_choice_1, page_choice_2, _f.component, 0, (int)&_f.part_3);
                            for (_f.local_7f4 = 0xf; _f.local_7f4 >= 0; _f.local_7f4--) {
                                if (((unsigned char (*)[16])(&teams[player_team].part_owned[0][_f.local_7f4]))[_f.component][0] < *(unsigned char *)(part_count + _f.component) && parts[(_f.component << 4) + _f.part_3].score > parts[(_f.component << 4) + _f.local_7f4].score) {
                                    strcpy((int)((char *)_f.reasons + _f.count++ * 100), *(int *)(component_names + _f.component * 4));
                                    _f.local_7f4 = 0;
                                }
                            }
                        }
                    }
                    if (_f.count > 3) {
                        _f.count = 3;
                    }
                    if (_f.count != 0) {
                        sprintf(strchr((int)&_f.text_18, 0), load_text(_f.count + 0x2661), (int)_f.reasons[0], (int)_f.reasons[1], (int)_f.reasons[2], (int)_f.reasons[3]);
                    }
                }
            }
            _f.last <<= 1;
            break;
        case 4:
            _f.local_560 = 0;
            _f.local_8 = 0x7fff;
            _f.value = 0;
            _f.first = 0;
            _f.component = 0;
            _f.last = 0;
            for (_f.local_7f4 = 0; _f.local_7f4 < 0x13; _f.local_7f4++) {
                if (part_can_be_changed(page_choice_1, page_choice_2, _f.local_7f4) != 0) {
                    _f.last += 0x64;
                    _f.value += *(short *)(_f.other_part + _f.local_7f4 * 2 + 0x2e);
                    *(int *)((char *)&_f.table + _f.component * 6) = *(short *)(_f.other_part + _f.local_7f4 * 2 + 0x2e);
                    *(char *)((char *)&_f.local_7ec + _f.component * 6) = (char)_f.local_7f4;
                    _f.component++;
                }
            }
            qsort((int)&_f.table, _f.component, 6, (int)compare_unsigned);
            if (_f.table == 0x64) {
                strcpy((int)&_f.text_18, load_text(0x264b));
            }
            else {
                if ((unsigned int)_f.table >= 0x5a) {
                    strcpy((int)&_f.text_18, load_text(0x3b88));
                }
                else {
                    if (_f.table == 0) {
                        sprintf((int)&_f.text_18, load_text(0x264c), *(int *)(component_names + _f.local_7ec * 4));
                    }
                    else {
                        sprintf((int)&_f.text_18, load_text(0x264d), *(int *)(component_names + _f.local_7ec * 4), *(short *)(_f.other_part + _f.local_7ec * 2 + 0x2e), *(int *)(component_names + _f.local_7e6 * 4), *(short *)(_f.other_part + _f.local_7e6 * 2 + 0x2e), *(int *)(component_names + _f.local_7e0 * 4), *(short *)(_f.other_part + _f.local_7e0 * 2 + 0x2e));
                        if (text_width((int)&_f.text_18, 0) > 0x1ae || _f.local_7e4 == 0x64) {
                            sprintf((int)&_f.text_18, load_text(0x2653), *(int *)(component_names + _f.local_7ec * 4), *(short *)(_f.other_part + _f.local_7ec * 2 + 0x2e), *(int *)(component_names + _f.local_7e6 * 4), *(short *)(_f.other_part + _f.local_7e6 * 2 + 0x2e));
                            if (text_width((int)&_f.text_18, 0) > 0x1ae || _f.local_7ea == 0x64) {
                                sprintf((int)&_f.text_18, load_text(0x26fe), *(int *)(component_names + _f.local_7ec * 4), *(short *)(_f.other_part + _f.local_7ec * 2 + 0x2e));
                            }
                        }
                    }
                }
            }
            break;
        }
        _f.y_2 = _f.y;
        text_colour = 0xdc;
        draw_text(load_text(_f.j + 0x25f8), 0x1e, _f.y + 2, 0);
        if (_f.j == 5) {
            draw_range_bar(_f.x, _f.y, _f.width, _f.height, 0xdc, 0x19, _f.first, _f.value, _f.last, 0);
            draw_line((_f.width >> 1) + _f.x, _f.y - 2, (_f.width >> 1) + _f.x, ((&_f.height)[0]) + _f.y + 2, 0xa);
        }
        else {
            draw_range_bar(_f.x, _f.y, _f.width, _f.height, 0x5b, 0xe0, _f.first, _f.value, _f.last, 0);
        }
        text_colour = 0xb;
        draw_text((int)&_f.text_18, _f.x, _f.y + 0x13, 0);
        _f.text_17 = (int)&_f.text_18;
        while ((_f.text_17 = strchr(_f.text_17, 0x7e)) != 0) {
            _f.y += 0x10;
            _f.text_17++;
        }
        _f.y += 0x28;
        draw_bevel(0x19, _f.y_2 - 5, 0x262, _f.y - 5, 0xa, 0xa, 0);
        draw_line(_f.x - 5, _f.y_2 - 5, _f.x - 5, _f.y - 5, 0xa);
    }
}
