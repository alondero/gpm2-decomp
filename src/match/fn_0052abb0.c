// MATCH: exact
// Oracle function at virtual address 0x0052abb0.

#include "lap.h"
#include "car.h"

extern int page_choice_1;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int draw_text();
extern int text_width();
extern int driver_name();
extern int draw_page_background();
extern int load_backdrop();
extern int time_is_faster();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();
struct block_12 { char bytes[12]; };

void draw_lap_times_page(void)
{
    int format_2;
    int text_h;
    int text_8;
    int text_g;
    int text_7;
    int format_a;
    int local_6;
    int local_5;
    int local_4;
    int car_n;
    int the_count;
    int k;
    char text_3[8];
    int j;
    int local_2;
    int local_80;
    int local_7c;
    int local_1;
    int local_18;
    int local_70;
    int count_l;
    char text[8];
    struct {
        short local_60;
        short local_5e;
    } record_m;
    struct {
        short other_minutes;
        short other_seconds;
    } record_l;
    struct {
        short other_fraction;
        char local_56;
        char local_55;
    } record_k;
    int local_54;
    struct {
        short local_50;
        short count_3;
    } record_j;
    struct {
        short count_4;
        short count_5;
    } record_i;
    struct {
        short local_48;
        char local_46;
        char local_45;
    } record_9;
    char text_j[52];
    int local_9;
    int local_13;
    int local_8;
    int local_12;

    local_9 = 0x32;
    local_13 = 0xc8;
    local_8 = 0x15e;
    local_12 = 0x1f4;
    local_7c = 0x17;
    local_1 = 0x17;
    local_18 = 0x14;
    local_70 = 0x14;
    car_n = page_choice_1;
    local_54 = -1;
    local_80 = (int)(lap_times[car_n]);
    record_j.local_50 = 0;
    record_j.count_3 = 0;
    record_i.count_4 = 0;
    record_i.count_5 = 0;
    record_9.local_48 = 0;
    record_9.local_46 = 0;
    record_9.local_45 = 0;
    record_m.local_60 = 0;
    record_m.local_5e = 0x270f;
    record_l.other_minutes = 0x270f;
    record_l.other_seconds = 0x270f;
    record_k.other_fraction = 0x270f;
    record_k.local_56 = 0;
    record_k.local_55 = 0;
    load_backdrop("dumgame.pcx", 0x104);
    draw_page_background(0x60);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2766, (int)text_buffer, 0xff);
    format_a = (int)text_buffer;
    sprintf((int)text_j, format_a, driver_name(cars[car_n].driver));
    draw_text((int)text_j, local_9 - 0x12, 0x12, 4);
    LoadStringA(app_instance, 0x2764, (int)text_buffer, 0xff);
    text_7 = (int)text_buffer;
    strcpy((int)text_3, text_7);
    LoadStringA(app_instance, 0x3b6f, (int)text_buffer, 0xff);
    text_g = (int)text_buffer;
    strcpy((int)text, text_g);
    text_colour = 0xdc;
    for (k = 0; k < 4; k++) {
        LoadStringA(app_instance, 0x1b9c, (int)text_buffer, 0xff);
        text_8 = (int)text_buffer;
        draw_text(text_8, *(int *)((char *)&local_9 + k * 4) - 0x12, 0x28, 0);
        LoadStringA(app_instance, 0x1b9b, (int)text_buffer, 0xff);
        text_h = (int)text_buffer;
        draw_text(text_h, *(int *)((char *)&local_9 + k * 4) + 0x19, 0x28, 0);
    }
    for (k = 0; cars[car_n].lap > k; k++) {
        if (*(unsigned char *)(local_80 + 0xb) == 1 && time_is_faster(0, *(short *)(local_80 + 4), *(short *)(local_80 + 6), *(short *)(local_80 + 8), 0, record_l.other_minutes, record_l.other_seconds, record_k.other_fraction) != 0) {
            local_54 = k;
            *(struct block_12 *)&record_m.local_60 = *(struct block_12 *)(local_80);
        }
        local_80 += 0xc;
    }
    local_80 = (int)(&lap_times[car_n][1]);
    the_count = 0;
    count_l = the_count;
    local_2 = *(int *)((char *)&local_9 + the_count * 4);
    j = 0x39;
    for (k = 1; cars[car_n].lap > k; k++) {
        if (k != 0) {
            if (local_54 == k) {
                text_colour = 0xdc;
            }
            else {
                text_colour = 0xb;
            }
            sprintf((int)text_j, "%d.", k);
            draw_text((int)text_j, local_2 - text_width((int)text_j, 0), j, 0);
            goto LAB_0052b0da;
            local_5 = lap_times[car_n][0].fraction + *(short *)(local_80 + 8);
            local_4 = lap_times[car_n][0].seconds + *(short *)(local_80 + 6);
            local_6 = lap_times[car_n][0].minutes + *(short *)(local_80 + 4);
            if (local_5 >= 0x3e8) {
                local_5 -= 0x3e8;
                local_4++;
            }
            if (local_4 >= 0x3c) {
                local_4 -= 0x3c;
                local_6++;
            }
            if (local_6 >= 0x3c) {
                local_6 -= 0x3c;
            }
            sprintf((int)text_j, "%d:%.2d:%.3d", local_6, local_4, local_5);
            goto LAB_0052b103;
        LAB_0052b0da:
            ;
            sprintf((int)text_j, "%d:%.2d:%.3d", *(short *)(local_80 + 4), *(short *)(local_80 + 6), *(short *)(local_80 + 8));
        LAB_0052b103:
            ;
            draw_text((int)text_j, local_2 + 0x19, j, 0);
            if (*(unsigned char *)(local_80 + 0xb) == 0) {
                if (k == 0) {
                    draw_text((int)text, local_2 + 0x5a, j, 0);
                }
                else {
                    draw_text((int)text_3, local_2 + 0x5a, j, 0);
                }
            }
            record_9.local_48 = *(short *)(local_80 + 8) + record_9.local_48;
            while (record_9.local_48 >= 0x3e8) {
                record_9.local_48 = record_9.local_48 - 0x3e8;
                record_i.count_5++;
            }
            record_i.count_5 = *(short *)(local_80 + 6) + record_i.count_5;
            while (record_i.count_5 >= 0x3c) {
                record_i.count_5 = record_i.count_5 - 0x3c;
                record_i.count_4++;
            }
            record_i.count_4 = *(short *)(local_80 + 4) + record_i.count_4;
            while (record_i.count_4 >= 0x3c) {
                record_i.count_4 = record_i.count_4 - 0x3c;
                record_j.count_3++;
            }
            local_80 += 0xc;
            if (k != 0) {
                count_l++;
                if (*(int *)((char *)&local_7c + the_count * 4) <= count_l) {
                    count_l = 0;
                    the_count++;
                    local_2 = *(int *)((char *)&local_9 + the_count * 4);
                    j = 0x39;
                }
                else {
                    j += 0x10;
                }
            }
        }
    }
    if (cars[car_n].lap <= 1) {
        record_9.local_48 = 0;
        record_i.count_5 = record_9.local_48;
        record_i.count_4 = record_i.count_5;
        record_j.count_3 = record_i.count_4;
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2765, (int)text_buffer, 0xff);
    format_2 = (int)text_buffer;
    sprintf((int)text_j, format_2, record_j.count_3, record_i.count_4, record_i.count_5, record_9.local_48);
    draw_text((int)text_j, 0x1bc, 0x186, 0);
}
