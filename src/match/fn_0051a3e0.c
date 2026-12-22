// MATCH: exact
// Oracle function at virtual address 0x0051a3e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "result.h"
#include "car.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_0;
extern short page_context;
extern char car_incident;
extern char session_started;
extern char team_names;
extern short qualifying_count;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
extern char DAT_0071c238;
extern char s___2d__0071c230[];
int draw_text();
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int text_width(int text, unsigned int font);
unsigned char * driver_name(int driver);
int retirement_reason(unsigned int incident, char *text);
int sprintf();
int strcpy();

void draw_retirements_list(void)
{
    int zero_2;
    int order_k[39];
    int the_row_offset;
    int heading2_4;
    int alt_title_l;
    int inner_4;
    int count_8;
    int r;
    int time_swap_9;
    char text_j[152];
    int this_heading6;
    int driver_5;
    int times_8[39];
    int b;
    int positions_l[39];
    int the_title;
    int this_heading4;
    int this_heading5;
    int this_heading8;
    int the_final_string;
    int this_heading7;
    int row_5;
    int valid_3;
    int heading1_4;
    int heading3_5;
    int swap_3;

    row_5 = 0;
    zero_2 = 0;
    count_8 = 0;
    if (page_context == 10) {
        LoadStringA(app_instance, 0x23ae, &text_buffer, 0xff);
        the_title = (int)&text_buffer;
        strcpy(text_j, the_title);
    }
    else {
        LoadStringA(app_instance, 0x2323, &text_buffer, 0xff);
        alt_title_l = (int)&text_buffer;
        strcpy(text_j, alt_title_l);
    }
    text_colour = 10;
    draw_centred_text(text_j, 0x140, 0x3f, 9);
    text_colour = 0xe0;
    draw_centred_text(text_j, 0x140, 0x3d, 9);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    heading1_4 = (int)&text_buffer;
    draw_text(heading1_4, 7, 0x88, 0);
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    heading2_4 = (int)&text_buffer;
    draw_text(heading2_4, 0x145, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    heading3_5 = (int)&text_buffer;
    draw_text(heading3_5, 0x8e, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    this_heading4 = (int)&text_buffer;
    draw_text(this_heading4, 0x1cc, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, &text_buffer, 0xff);
    this_heading5 = (int)&text_buffer;
    draw_text(this_heading5, 0xe4, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, &text_buffer, 0xff);
    this_heading6 = (int)&text_buffer;
    draw_text(this_heading6, 0x223, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
    this_heading7 = (int)&text_buffer;
    draw_text(this_heading7, 0x125, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
    this_heading8 = (int)&text_buffer;
    draw_text(this_heading8, 0x263, 0x88, 0);
    for (row_5 = 0; row_5 < 0x27; row_5 = row_5 + 1) {
        order_k[row_5] = row_5;
        if ((cars[row_5].status == 5) ||
            (cars[row_5].status == 25)) {
            valid_3 = 1;
        }
        else {
            valid_3 = 0;
        }
        if (valid_3 == 0) {
            times_8[row_5] = -3;
            positions_l[row_5] = -3;
        }
        else {
            count_8 = count_8 + 1;
            times_8[row_5] =
                (race_times[row_5].seconds * 100 | 0) +
                race_times[row_5].hours * 360000 +
                race_times[row_5].minutes * 6000 +
                (int)race_times[row_5].fraction / 100;
            positions_l[row_5] = (int)race_times[row_5].laps;
        }
    }
    for (row_5 = 0; row_5 < 0x26; row_5 = row_5 + 1) {
        inner_4 = 0;
        goto inner_test;
    inner_increment:
        inner_4 = inner_4 + 1;
    inner_test:
        if (inner_4 < 0x26) {
            if (positions_l[inner_4] < positions_l[inner_4 + 1]) {
                time_swap_9 = times_8[inner_4 + 1];
                times_8[inner_4 + 1] = times_8[inner_4];
                times_8[inner_4] = time_swap_9;
                swap_3 = positions_l[inner_4 + 1];
                positions_l[inner_4 + 1] = positions_l[inner_4];
                positions_l[inner_4] = swap_3;
                swap_3 = order_k[inner_4 + 1];
                order_k[inner_4 + 1] = order_k[inner_4];
                order_k[inner_4] = swap_3;
                goto inner_increment;
            }
            if ((positions_l[inner_4 + 1] == positions_l[inner_4]) &&
                (times_8[inner_4 + 1] < times_8[inner_4])) {
                time_swap_9 = times_8[inner_4 + 1];
                times_8[inner_4 + 1] = times_8[inner_4];
                times_8[inner_4] = time_swap_9;
                swap_3 = positions_l[inner_4 + 1];
                positions_l[inner_4 + 1] = positions_l[inner_4];
                positions_l[inner_4] = swap_3;
                swap_3 = order_k[inner_4 + 1];
                order_k[inner_4 + 1] = order_k[inner_4];
                order_k[inner_4] = swap_3;
                goto inner_increment;
            }
        inner_bottom:
            goto inner_increment;
        }
    }
    if (session_started == 0) {
        for (row_5 = 0; (qualifying_count | 0) > row_5; row_5 = row_5 + 1) {
            order_k[row_5] = (int)qualifying_times[row_5].car;
        }
    }
    for (row_5 = 0; row_5 < count_8; row_5 = row_5 + 1) {
        if (row_5 >= 0xd) {
            b = 0x145;
        }
        else {
            b = 7;
        }
        if (row_5 >= 0xd) {
            the_row_offset = (row_5 - 0xd) << 4;
        }
        else {
            the_row_offset = row_5 << 4;
        }
        r = the_row_offset + 0x98;
        driver_5 = order_k[row_5];
        text_colour = 0xb;
        if (cars[driver_5].state == 0x82) {
            text_colour = 100;
        }
        if (teams[cars[driver_5].team].control == 1) {
            text_colour = 0xdc;
        }
        sprintf(text_j, s___2d__0071c230, row_5 + 1);
        draw_text(text_j, b, r, 0);
        draw_text(driver_name((int)race_times[driver_5].driver), b + 0x16, r, 0);
        draw_text(&team_names +
            (unsigned int)teams[race_times[driver_5].team].name * 0x14
            , b + 0x87, r, 0);
        if (cars[driver_5].state == 0x82) {
            retirement_reason((int)(char)(&car_incident)[driver_5], text_j);
        }
        else {
            LoadStringA(app_instance, 0x2333, &text_buffer, 0xff);
            the_final_string = (int)&text_buffer;
            sprintf(text_j, the_final_string);
        }
        draw_text(text_j, b + 0xdf, r, 0);
        sprintf(text_j, &DAT_0071c238, (unsigned int)cars[driver_5].lap);
        draw_text(text_j, b + 0x12e - text_width(text_j, 0), r, 0);
    }
}
