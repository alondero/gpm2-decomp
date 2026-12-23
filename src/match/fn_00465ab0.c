// MATCH: exact
// Oracle function at virtual address 0x00465ab0.


#include "text.h"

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

/* The parts that can be changed, sorted by condition; 100 is as new. */
#pragma pack(push, 2)
struct part_condition {
    int condition;
    unsigned char component;
};
#pragma pack(pop)

void draw_mechanics_report_page(void)
{
    int count_8;
    int part_9;
    struct part_condition the_parts[28];
    int other_part_2;
    int shown_components_4[4];
    char this_text[500];
    int n;
    int g;
    int y_5;
    int this_component;
    int i;
    int team_m;
    int unread_2;
    int the_first;
    struct range range_2[40];
    int entry_4;
    int value;
    int the_text;
    int line_progress_5;
    int width_m;
    char reasons_5[8][100];
    int y;
    int the_last;
    int part_k;
    int seat_a;
    int smallest;
    int the_height;

    g = 0xaa;
    width_m = 0x190;
    y = 0x6e;
    the_height = 0x10;
    shown_components_4[0] = 0xc;
    shown_components_4[1] = 0xb;
    shown_components_4[2] = 1;
    shown_components_4[3] = 0x11;
    work_out_performance(0);
    memset((int)range_2, 0, 0x1e0);
    for (entry_4 = 0; entry_4 < 0x28; entry_4++) {
        range_2[entry_4].least = 0x7fff;
    }
    other_part_2 = (int)(chassis[page_choice_1][page_choice_2].part);
    for (team_m = 0; team_m < 0xd; team_m++) {
        if (teams[team_m].control != 2) {
            for (seat_a = 0; seat_a < 3; seat_a++) {
                part_k = (int)(chassis[team_m][seat_a].part);
                for (this_component = 0; this_component < 0x13; this_component++) {
                    part_name(team_m, seat_a, this_component, 0, (int)&line_progress_5);
                    if (range_2[this_component].most < line_progress_5) {
                        range_2[this_component].most = line_progress_5;
                    }
                    if (range_2[this_component].least > line_progress_5) {
                        range_2[this_component].least = line_progress_5;
                    }
                }
                for (this_component = 0; this_component < 9; this_component++) {
                    line_progress_5 = teams[team_m].line_progress[this_component];
                    if (range_2[this_component + 0x13].most < line_progress_5) {
                        range_2[this_component + 0x13].most = line_progress_5;
                    }
                    if (range_2[this_component + 0x13].least > line_progress_5) {
                        range_2[this_component + 0x13].least = line_progress_5;
                    }
                }
                if (*(short *)(part_k + 0x80) > range_2[31].most) {
                    range_2[31].most = *(short *)(part_k + 0x80);
                }
                if (*(short *)(part_k + 0x80) < range_2[31].least) {
                    range_2[31].least = *(short *)(part_k + 0x80);
                }
                if (*(short *)(part_k + 0x82) > range_2[30].most) {
                    range_2[30].most = *(short *)(part_k + 0x82);
                }
                if (*(short *)(part_k + 0x82) < range_2[30].least) {
                    range_2[30].least = *(short *)(part_k + 0x82);
                }
                if (*(short *)(part_k + 0x7c) > range_2[32].most) {
                    range_2[32].most = *(short *)(part_k + 0x7c);
                }
                if (*(short *)(part_k + 0x7c) < range_2[32].least) {
                    range_2[32].least = *(short *)(part_k + 0x7c);
                }
                if (*(short *)(part_k + 0x7e) > range_2[34].most) {
                    range_2[34].most = *(short *)(part_k + 0x7e);
                }
                if (*(short *)(part_k + 0x7e) < range_2[34].least) {
                    range_2[34].least = *(short *)(part_k + 0x7e);
                }
                if (engines[teams[team_m].engine].horsepower > range_2[33].most) {
                    range_2[33].most = engines[teams[team_m].engine].horsepower;
                }
                if (engines[teams[team_m].engine].horsepower < range_2[33].least) {
                    range_2[33].least = engines[teams[team_m].engine].horsepower;
                }
            }
        }
    }
    draw_page_background(0x5b);
    draw_page_title();
    text_colour = 0xb;
    draw_text(load_text(0x264e), 0x1e, 0x4a, 4);
    if (page_context == 7) {
        entry_4 = find_driver(page_choice_1, page_choice_2) - 1;
        if (entry_4 != -1) {
            load_helmet(entry_4);
            draw_picture(0, 0x21f, 0x20, 0x40, 0x40, scratch_buffer);
            text_colour = 0xb;
            draw_text(driver_name(entry_4), 0x212 - text_width(driver_name(entry_4), 0), 0x2d, 0);
        }
        else {
            draw_text(load_text(0x19e8), 0x212 - text_width(load_text(0x19e8), 0), 0x2d, 0);
        }
    }
    text_colour = 0xdc;
    for (i = 0; i < 6; i++) {
        this_text[0] = 0;
        count_8 = 0;
        switch (i) {
        case 0:
            value = *(short *)(other_part_2 + 0x82);
            the_last = range_2[30].most;
            the_first = 0;
            if (engines[teams[page_choice_1].engine].horsepower != range_2[33].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), load_text(0x265a));
            }
            if ((rules.banned_driver_aids & 4) == 0 && teams[page_choice_1].line_progress[2] != range_2[21].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 21 * 4));
            }
            if (*(unsigned char *)(other_part_2 + 5) != range_2[5].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 5 * 4));
            }
            if (*(unsigned char *)(other_part_2 + 6) != range_2[6].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 6 * 4));
            }
            if (count_8 > 3) {
                count_8 = 3;
            }
            if (count_8 == 0) {
                strcpy((int)this_text, load_text(0x2658));
                value = the_last;
            }
            else {
                sprintf((int)this_text, load_text(count_8 + 0x264f), (int)reasons_5[0], (int)reasons_5[1], (int)reasons_5[2], (int)reasons_5[3]);
            }
            if (gearbox_is_strong_enough(page_choice_1, page_choice_2, engines[teams[page_choice_1].engine].horsepower) == 0) {
                strcat((int)this_text, "~");
                strcat(strchr((int)this_text, 0), load_text(0x2657));
            }
            if (cooling_is_good_enough(page_choice_1, page_choice_2) == 0) {
                strcat((int)this_text, "~");
                strcat(strchr((int)this_text, 0), load_text(0x265b));
                for (n = 0; n < 4; n++) {
                    this_component = shown_components_4[n];
                    if (part_can_be_changed(page_choice_1, page_choice_2, this_component) != 0) {
                        part_name(page_choice_1, page_choice_2, this_component, 0, (int)&part_9);
                        if (teams[player_team].part_owned[this_component][part_9 + 1] < 0x10) {
                            sprintf(strchr((int)this_text, 0), load_text(0x265e), *(int *)(component_names + this_component * 4));
                            entry_4 = 0;
                            n = 0x64;
                        }
                    }
                }
                if (n < 0x64) {
                    for (n = 0; n < 4; n++) {
                        this_component = shown_components_4[n];
                        if (teams[player_team].part_owned[this_component][*(unsigned char *)(part_count + this_component) - 1] != *(unsigned char *)(part_count + this_component) - 1) {
                            sprintf(strchr((int)this_text, 0), load_text(0x265f), *(int *)(component_names + this_component * 4));
                            entry_4 = 0;
                            n = 0x64;
                        }
                    }
                }
            }
            break;
        case 1:
            value = *(short *)(other_part_2 + 0x80);
            the_last = range_2[31].most;
            the_first = 0;
            if ((rules.banned_driver_aids & 4) == 0 && teams[page_choice_1].line_progress[2] != range_2[21].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 21 * 4));
            }
            if ((rules.banned_driver_aids & 0x40) == 0 && teams[page_choice_1].line_progress[6] != range_2[25].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 25 * 4));
            }
            if ((rules.banned_driver_aids & 0x20) == 0 && teams[page_choice_1].line_progress[5] != range_2[24].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 24 * 4));
            }
            if (*(unsigned char *)(other_part_2 + 6) != range_2[6].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 6 * 4));
            }
            if (count_8 == 0) {
                strcpy((int)this_text, load_text(0x2659));
                value = the_last;
            }
            else {
                if (count_8 > 3) {
                    count_8 = 3;
                }
                sprintf((int)this_text, load_text(count_8 + 0x264f), (int)reasons_5[0], (int)reasons_5[1], (int)reasons_5[2], (int)reasons_5[3]);
            }
            break;
        case 2:
            value = range_2[34].most + range_2[34].least - *(short *)(other_part_2 + 0x7e);
            the_last = range_2[34].most;
            the_first = range_2[34].least;
            count_8 = 0;
            if (*(short *)(other_part_2 + 0x7a) < season_number) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), load_text(0x265d));
            }
            if (*(unsigned char *)(other_part_2 + 0xe) != range_2[14].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 14 * 4));
            }
            if (*(unsigned char *)(other_part_2 + 0xd) != range_2[13].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 13 * 4));
            }
            if (*(unsigned char *)(other_part_2 + 0xb) != range_2[11].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 11 * 4));
            }
            if ((rules.banned_driver_aids & 0x10) == 0 && teams[page_choice_1].line_progress[4] != range_2[23].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 23 * 4));
            }
            if (*(unsigned char *)(other_part_2 + 0x11) != range_2[17].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 17 * 4));
            }
            if (*(unsigned char *)(other_part_2 + 0xc) != range_2[12].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 12 * 4));
            }
            if (*(unsigned char *)(other_part_2 + 0x12) != range_2[18].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 18 * 4));
            }
            if (count_8 == 0) {
                strcpy((int)this_text, load_text(0x2660));
                value = the_last;
            }
            else {
                if (count_8 > 3) {
                    count_8 = 3;
                }
                sprintf((int)this_text, load_text(count_8 + 0x264f), (int)reasons_5[0], (int)reasons_5[1], (int)reasons_5[2], (int)reasons_5[3]);
            }
            break;
        case 3:
            value = ((&range_2[32].most)[0]) + range_2[32].least - *(short *)(other_part_2 + 0x7c);
            the_last = range_2[32].most;
            the_first = range_2[32].least;
            if ((rules.banned_driver_aids & 0x100) == 0 && teams[page_choice_1].line_progress[8] != range_2[27].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 27 * 4));
            }
            if ((rules.banned_driver_aids & 0x80) == 0 && teams[page_choice_1].line_progress[7] != range_2[26].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 26 * 4));
            }
            if ((rules.banned_driver_aids & 8) == 0 && teams[page_choice_1].line_progress[3] != range_2[22].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 22 * 4));
            }
            if ((rules.banned_driver_aids & 1) == 0 && teams[page_choice_1].line_progress[0] != range_2[19].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 19 * 4));
            }
            if (driver_aids_are_outdated(page_choice_1, page_choice_2) != 0) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 6 * 4));
            }
            if (*(unsigned char *)(other_part_2 + 4) != range_2[4].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 4 * 4));
            }
            if (*(unsigned char *)(other_part_2 + 3) != range_2[3].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 3 * 4));
            }
            if (*(unsigned char *)(other_part_2 + 8) != range_2[7].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 7 * 4));
            }
            if ((rules.banned_driver_aids & 2) == 0 && teams[page_choice_1].line_progress[1] != range_2[20].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + 20 * 4));
            }
            if (count_8 == 0) {
                strcpy((int)this_text, load_text(0x265c));
                value = the_last;
            }
            else {
                if (count_8 > 3) {
                    count_8 = 3;
                }
                do {
                    sprintf((int)this_text, load_text(count_8 + 0x264f), (int)reasons_5[0], (int)reasons_5[1], (int)reasons_5[2], (int)reasons_5[3]);
                    count_8--;
                } while (text_width((int)this_text, 0) > 0x1ae);
            }
            for (entry_4 = 0; entry_4 < 0x13; entry_4++) {
                if (*(unsigned char *)(((&entry_4)[0]) + other_part_2 + 0x56) == 0 && part_can_be_changed(team_m, seat_a, entry_4) != 0) {
                    sprintf((int)this_text, load_text(0x2709), *(int *)(component_names + entry_4 * 4));
                    break;
                }
            }
            if (teams[page_choice_1].chassis_test_laps < 0x12c) {
                strcpy((int)this_text, load_text(0x2710));
            }
            if (teams[page_choice_1].engine_test_laps < 0x64) {
                strcpy((int)this_text, load_text(0x2710));
            }
            break;
        case 5:
            value = *(short *)(other_part_2 + 0x74);
            the_last = rules.minimum_weight;
            the_first = 0;
            if ((the_last + 0) > value) {
                sprintf((int)this_text, load_text(0x2648), the_last - value);
            }
            else {
                if ((the_last + 0) == value) {
                    sprintf((int)this_text, load_text(0x2649));
                }
                else {
                    sprintf((int)this_text, load_text(0x264a), value - the_last);
                    strcat((int)this_text, "~");
                    for (this_component = 0; this_component < 0x13 && count_8 < 3; this_component++) {
                        if (part_can_be_changed(page_choice_1, page_choice_2, this_component) != 0) {
                            part_name(page_choice_1, page_choice_2, this_component, 0, (int)&part_9);
                            for (entry_4 = 0xf; entry_4 >= 0; entry_4--) {
                                if (((unsigned char (*)[16])(&teams[player_team].part_owned[0][entry_4]))[this_component][0] < *(unsigned char *)(part_count + this_component) && parts[(this_component << 4) + part_9].score > parts[(this_component << 4) + entry_4].score) {
                                    strcpy((int)((char *)reasons_5 + count_8++ * 100), *(int *)(component_names + this_component * 4));
                                    entry_4 = 0;
                                }
                            }
                        }
                    }
                    if (count_8 > 3) {
                        count_8 = 3;
                    }
                    if (count_8 != 0) {
                        sprintf(strchr((int)this_text, 0), load_text(count_8 + 0x2661), (int)reasons_5[0], (int)reasons_5[1], (int)reasons_5[2], (int)reasons_5[3]);
                    }
                }
            }
            the_last <<= 1;
            break;
        case 4:
            unread_2 = 0;
            smallest = 0x7fff;
            value = 0;
            the_first = 0;
            this_component = 0;
            the_last = 0;
            for (entry_4 = 0; entry_4 < 0x13; entry_4++) {
                if (part_can_be_changed(page_choice_1, page_choice_2, entry_4) != 0) {
                    the_last += 0x64;
                    value += *(short *)(other_part_2 + entry_4 * 2 + 0x2e);
                    the_parts[this_component].condition = *(short *)(other_part_2 + entry_4 * 2 + 0x2e);
                    the_parts[this_component].component = (char)entry_4;
                    this_component++;
                }
            }
            qsort((int)the_parts, this_component, 6, (int)compare_unsigned);
            if (the_parts[0].condition == 0x64) {
                strcpy((int)this_text, load_text(0x264b));
            }
            else {
                if ((unsigned int)the_parts[0].condition >= 0x5a) {
                    strcpy((int)this_text, load_text(0x3b88));
                }
                else {
                    if (the_parts[0].condition == 0) {
                        sprintf((int)this_text, load_text(0x264c), *(int *)(component_names + the_parts[0].component * 4));
                    }
                    else {
                        sprintf((int)this_text, load_text(0x264d), *(int *)(component_names + the_parts[0].component * 4), *(short *)(other_part_2 + the_parts[0].component * 2 + 0x2e), *(int *)(component_names + the_parts[1].component * 4), *(short *)(other_part_2 + the_parts[1].component * 2 + 0x2e), *(int *)(component_names + the_parts[2].component * 4), *(short *)(other_part_2 + the_parts[2].component * 2 + 0x2e));
                        if (text_width((int)this_text, 0) > 0x1ae || the_parts[2].condition == 0x64) {
                            sprintf((int)this_text, load_text(0x2653), *(int *)(component_names + the_parts[0].component * 4), *(short *)(other_part_2 + the_parts[0].component * 2 + 0x2e), *(int *)(component_names + the_parts[1].component * 4), *(short *)(other_part_2 + the_parts[1].component * 2 + 0x2e));
                            if (text_width((int)this_text, 0) > 0x1ae || the_parts[1].condition == 0x64) {
                                sprintf((int)this_text, load_text(0x26fe), *(int *)(component_names + the_parts[0].component * 4), *(short *)(other_part_2 + the_parts[0].component * 2 + 0x2e));
                            }
                        }
                    }
                }
            }
            break;
        }
        y_5 = y;
        text_colour = 0xdc;
        draw_text(load_text(i + 0x25f8), 0x1e, y + 2, 0);
        if (i == 5) {
            draw_range_bar(g, y, width_m, the_height, 0xdc, 0x19, the_first, value, the_last, 0);
            draw_line((width_m >> 1) + g, y - 2, (width_m >> 1) + g, ((&the_height)[0]) + y + 2, 0xa);
        }
        else {
            draw_range_bar(g, y, width_m, the_height, 0x5b, 0xe0, the_first, value, the_last, 0);
        }
        text_colour = 0xb;
        draw_text((int)this_text, g, y + 0x13, 0);
        the_text = (int)this_text;
        while ((the_text = strchr(the_text, 0x7e)) != 0) {
            y += 0x10;
            the_text++;
        }
        y += 0x28;
        draw_bevel(0x19, y_5 - 5, 0x262, y - 5, 0xa, 0xa, 0);
        draw_line(g - 5, y_5 - 5, g - 5, y - 5, 0xa);
    }
}
