// MATCH: exact
// Oracle function at virtual address 0x004aa220.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "result.h"
#include "car.h"
#include "driver.h"
#include "team.h"

extern int network_player;
extern int network_mode;
extern char team_names;
extern short qualifying_count;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
int draw_text();
unsigned char * driver_name(int driver);
int draw_page_background(char background);
unsigned int * slowest_allowed_time(unsigned int *result);
int play_commentary(int kind, unsigned int flags, int phrase, int value_1, int value_2, int value_3, int value_4);
unsigned int time_is_longer(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds, int other_fraction);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int rand();
int sprintf();

#pragma pack(push, 1)
struct AA220Record {
    int data[6];
    short tail;
};
#pragma pack(pop)

void draw_failed_to_qualify_page(void)
{
    int x4_4;
    int driver_2;
    int cache26d4_2;
    char current_record_8[26];
    int x2_4;
    int last_driver_k;
    char entries_3[432];
    int this_index;
    int packet_entries_2;
    int this_cache3b2e;
    int finishers_6;
    int the_row;
    char *this_cursor;
    int cache26d3_2;
    int x1_4;
    int cache26d2_2;
    struct {
        short delta_hour;
        short delta_minute;
    } record_8;
    int total_count_8;
    int cache26d1_2;
    int cache26d0_2;
    int f;
    short delta_millis_2;
    int the_first_three;
    int initial_zero_l;
    char unused_13[12];
    int displayed_a;
    int cache26d5_4;
    int this_ranking[39];
    int the_right;
    int cache26cf_a;
    int cache26ce_a;
    char this_text[200];
    char unused_14[8];
    int format_2;
    char this_input_record[28];

    initial_zero_l = 0;
    x1_4 = 0x32;
    x2_4 = 0x9b;
    x4_4 = 0xdc;
    the_right = 0x122;
    the_first_three = 0;
    last_driver_k = 0;
    this_cursor = entries_3 + 0x10;
    packet_entries_2 = 0;
    draw_page_background(0x5e);
    if (qualifying_count != 0) {
        *(struct AA220Record *)current_record_8 =
            *(struct AA220Record *)slowest_allowed_time(this_input_record);
    }
    finishers_6 = 0;
    for (this_index = 0; this_index < qualifying_count; this_index = this_index + 1) {
        if (time_is_longer(0, (int)qualifying_times[this_index].minutes,
            (int)qualifying_times[this_index].seconds,
            (int)qualifying_times[this_index].fraction, 0,
            (int)*(short *)(current_record_8 + 8),
            (int)*(short *)(current_record_8 + 10),
            (int)*(short *)(current_record_8 + 12)) != 0) {
            finishers_6 = finishers_6 + 1;
        }
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x26ce, &text_buffer, 0xff);
    cache26ce_a = (int)&text_buffer;
    draw_text(cache26ce_a, 0x32, 0x32, 6);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x26cf, &text_buffer, 0xff);
    cache26cf_a = (int)&text_buffer;
    draw_text(cache26cf_a, 0x32, 0x46, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x26d0, &text_buffer, 0xff);
    cache26d0_2 = (int)&text_buffer;
    draw_text(cache26d0_2, x1_4, 0x78, 0);
    LoadStringA(app_instance, 0x26d1, &text_buffer, 0xff);
    cache26d1_2 = (int)&text_buffer;
    draw_text(cache26d1_2, x2_4, 0x78, 0);
    LoadStringA(app_instance, 0x26d2, &text_buffer, 0xff);
    cache26d2_2 = (int)&text_buffer;
    draw_text(cache26d2_2, x4_4, 0x78, 0);
    LoadStringA(app_instance, 0x26d3, &text_buffer, 0xff);
    cache26d3_2 = (int)&text_buffer;
    draw_text(cache26d3_2, the_right, 0x78, 0);
    total_count_8 = (int)qualifying_count;
    if (3 < finishers_6) {
        for (this_index = 0; this_index < finishers_6; this_index = this_index + 1) {
            this_ranking[this_index + 3] = total_count_8 - (finishers_6 - this_index);
        }
        this_ranking[0] = total_count_8 - 3;
        this_ranking[1] = total_count_8 - 2;
        this_ranking[2] = total_count_8 - 1;
    }
    else {
        for (this_index = 0; this_index < finishers_6; this_index = this_index + 1) {
            this_ranking[this_index] = total_count_8 - (finishers_6 - this_index);
        }
    }
    displayed_a = 0;
    f = 0x76;
    for (the_row = 0; the_row < finishers_6; the_row = the_row + 1) {
        this_index = this_ranking[the_row];
        driver_2 = (int)qualifying_times[this_index].car;
        f = f + 0x10;
        displayed_a = displayed_a + 1;
        if ((3 < finishers_6) && (the_row == 3)) {
            text_colour = 0xdc;
            f = f + 6;
            LoadStringA(app_instance, 0x3b2e, &text_buffer, 0xff);
            this_cache3b2e = (int)&text_buffer;
            draw_text(this_cache3b2e, x1_4, f, 0);
            f = f + 0x36;
        }
        if (displayed_a < 0x10) {
            if (teams[cars[driver_2].team].control == 1) {
                text_colour = 100;
                if (the_row < 3) {
                    the_first_three = the_first_three + 1;
                    last_driver_k = (int)drivers[cars[driver_2].driver].id;
                }
            }
            else {
                text_colour = 0xb;
            }
            draw_text(driver_name((int)cars[driver_2].driver),
                x1_4, f, 0);
            draw_text(&team_names +
                (unsigned int)teams[cars[driver_2].team].name * 0x14,
                x2_4, f, 0);
            sprintf(this_text, "%.2d:%.2d.%.3d",
                (int)qualifying_times[this_index].minutes,
                (int)qualifying_times[this_index].seconds,
                (int)qualifying_times[this_index].fraction);
            draw_text(this_text, x4_4, f, 0);
            record_8.delta_hour = qualifying_times[this_index].minutes - *(short *)(current_record_8 + 8);
            record_8.delta_minute = qualifying_times[this_index].seconds - *(short *)(current_record_8 + 10);
            delta_millis_2 = qualifying_times[this_index].fraction - *(short *)(current_record_8 + 12);
            if (delta_millis_2 < 0) {
                delta_millis_2 = delta_millis_2 + 1000;
                record_8.delta_minute--;
            }
            if (record_8.delta_minute < 0) {
                record_8.delta_minute = record_8.delta_minute + 0x3c;
                record_8.delta_hour--;
            }
            if (record_8.delta_hour < 0) {
                LoadStringA(app_instance, 0x26d4, &text_buffer, 0xff);
                cache26d4_2 = (int)&text_buffer;
                draw_text(cache26d4_2, the_right, f, 0);
            }
            else {
                sprintf(this_text, "%.2d:%.2d.%.3d", (int)record_8.delta_hour, (int)record_8.delta_minute,
                    (int)delta_millis_2);
                draw_text(this_text, the_right, f, 0);
            }
            if ((network_mode != 0) && (network_player == 0)) {
                this_cursor[0] = cars[driver_2].driver;
                this_cursor[1] = cars[driver_2].team;
                this_cursor[3] = text_colour;
                this_cursor[4] = (unsigned char)record_8.delta_hour;
                this_cursor[5] = (unsigned char)record_8.delta_minute;
                *(short *)(this_cursor + 6) = delta_millis_2;
                this_cursor = this_cursor + 8;
                this_cursor[4] = qualifying_times[this_index].minutes;
                this_cursor[5] = qualifying_times[this_index].seconds;
                *(short *)(this_cursor + 6) = qualifying_times[this_index].fraction;
                this_cursor = this_cursor + 8;
                packet_entries_2 = packet_entries_2 + 1;
            }
        }
    }
    text_colour = 100;
    LoadStringA(app_instance, 0x2670, &text_buffer, 0xff);
    format_2 = (int)&text_buffer;
    sprintf(this_text, format_2, (int)*(short *)(current_record_8 + 8),
        (int)*(short *)(current_record_8 + 10), (int)*(short *)(current_record_8 + 12));
    draw_text(this_text, 0x32, f + 0x20, 0);
    LoadStringA(app_instance, 0x26d5, &text_buffer, 0xff);
    cache26d5_4 = (int)&text_buffer;
    sprintf(this_text, cache26d5_4, (int)qualifying_times[0].minutes, (int)qualifying_times[0].seconds, (int)qualifying_times[0].fraction);
    draw_text(this_text, 0x32, f + 0x30, 0);
    if ((network_mode != 0) && (network_player == 0)) {
        entries_3[0] = (unsigned char)packet_entries_2;
        entries_3[4] = (unsigned char)*(short *)(current_record_8 + 8);
        entries_3[5] = (unsigned char)*(short *)(current_record_8 + 10);
        *(short *)(entries_3 + 6) = *(short *)(current_record_8 + 12);
        entries_3[12] = qualifying_times[0].minutes;
        entries_3[13] = qualifying_times[0].seconds;
        *(short *)(entries_3 + 14) = qualifying_times[0].fraction;
        send_packet(0x1c, 0, 0xfe, 0, (int)entries_3, (((this_cursor - entries_3) >> 2) >> 1) << 3);
    }
    if (network_mode != 0) {} else {
        if (1 < the_first_three) {
            play_commentary(0x49, 1, 0x15, 0, 0, 0, 0);
        }
        else if (the_first_three == 1) {
            play_commentary(0x49, 1, 0x13, last_driver_k, 0, 0, 0);
        }
        else {
            driver_2 = (rand() * 3) / 0x7fff;
            switch (driver_2) {
            case 0:
                play_commentary(0x49, 1, 0xe, (int)drivers[qualifying_times[0].driver].id, 0, 0, 0);
                break;
            case 1:
                if (finishers_6 == 0) {
                    play_commentary(0x49, 1, 0x10, 0, 0, 0, 0);
                }
                else if (finishers_6 == 1) {
                    play_commentary(0x49, 1, 0x12, 0, 0, 0, 0);
                }
                else {
                    if (3 < finishers_6) {
                        finishers_6 = 3;
                    }
                    play_commentary(0x49, 1, 0x11, finishers_6, 0, 0, 0);
                }
                break;
            case 2:
                play_commentary(0x49, 1, 0x16, (int)drivers[qualifying_times[0].driver].id, 0, 0, 0);
                break;
            }
        }
    }
}
