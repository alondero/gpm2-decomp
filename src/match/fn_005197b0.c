// MATCH: exact
// Oracle function at virtual address 0x005197b0.

#include "result.h"
#include "car.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern char DAT_00651250[];
extern char DAT_00651252[];
extern char DAT_00651254[];
extern char DAT_00651258[];
extern char DAT_0065125a[];
extern char DAT_00651256[];
extern char DAT_0065125c[];
extern short laps_to_run;
extern unsigned char session_type;
extern char session_started;
extern char team_names[];
extern char DAT_006b1ca0[];
extern short qualifying_count;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_0071c200[];
extern char DAT_0071c208[];
extern char DAT_0071c22c[];
extern int draw_text();
extern int draw_centred_text();
extern int text_width();
extern int driver_name();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_race_order_list(void)
{
    int format;
    int local_26c_l;
    int local_268_m;
    int local_264_m;
    int local_260_m;
    int local_25c_l;
    int text_k;
    int local_254_m;
    int local_250_m;
    int local_24c_l;
    int local_248_m;
    int local_244_m;
    int local_240_m;
    int b;
    int local_238_m;
    int local_230_l;
    char local_22c_k[4];
    char local_228_l[152];
    int count_7;
    int car_4;
    int y_a;
    char local_188_l[4];
    char local_184_l[152];
    int x_a;
    int laps_a;
    int local_e4_i;
    int local_e0_i;
    int local_dc_g;
    int local_d8_i;
    char text_j[52];
    char local_9c_p[152];
    int local_a0_i;
    int local_4_l;

    count_7 = 0;
    for (car_4 = 0; car_4 < 0x27; car_4++) {
        *(int *)(local_22c_k + car_4 * 4) = car_4;
        if (!((local_240_m = cars[car_4].status == 5 || cars[car_4].status == 0x19 ? 1 : 0) != 0)) {
            *(int *)(local_188_l + car_4 * 4) = -3;
            *(int *)((char *)&local_a0_i + car_4 * 4) = -3;
        }
        else {
            count_7++;
            *(int *)(local_188_l + car_4 * 4) = (int)((unsigned int)race_times[(&car_4)[0]].seconds * 0x64 + race_times[car_4].hours * 0x57e40 + race_times[car_4].fraction / 0x64) + race_times[car_4].minutes * 0x1770;
            *(int *)((char *)&local_a0_i + car_4 * 4) = race_times[car_4].laps;
        }
    }
    for (car_4 = 0; car_4 < 0x26; car_4++) {
        for (b = 0; b < 0x26; b++) {
            if (*(int *)(local_9c_p + b * 4) > *(int *)((char *)&local_a0_i + b * 4)) {
                local_230_l = *(int *)(local_184_l + b * 4);
                *(int *)(local_184_l + b * 4) = *(int *)(local_188_l + b * 4);
                *(int *)(local_188_l + b * 4) = local_230_l;
                laps_a = *(int *)(local_9c_p + b * 4);
                *(int *)(local_9c_p + b * 4) = *(int *)((char *)&local_a0_i + b * 4);
                *(int *)((char *)&local_a0_i + b * 4) = laps_a;
                laps_a = *(int *)(local_228_l + b * 4);
                *(int *)(local_228_l + b * 4) = *(int *)(local_22c_k + b * 4);
                *(int *)(local_22c_k + b * 4) = laps_a;
                continue;
            }
            if (*(int *)(local_9c_p + b * 4) == *(int *)((char *)&local_a0_i + b * 4) && *(int *)(local_184_l + b * 4) < *(int *)(local_188_l + b * 4)) {
                local_230_l = *(int *)(local_184_l + b * 4);
                *(int *)(local_184_l + b * 4) = *(int *)(local_188_l + b * 4);
                *(int *)(local_188_l + b * 4) = local_230_l;
                laps_a = *(int *)(local_9c_p + b * 4);
                *(int *)(local_9c_p + b * 4) = *(int *)((char *)&local_a0_i + b * 4);
                *(int *)((char *)&local_a0_i + b * 4) = laps_a;
                laps_a = *(int *)(local_228_l + b * 4);
                *(int *)(local_228_l + b * 4) = *(int *)(local_22c_k + b * 4);
                *(int *)(local_22c_k + b * 4) = laps_a;
                continue;
            }
        }
    }
    text_colour = 0xa;
    LoadStringA(app_instance, 0x2322, (int)text_buffer, 0xff);
    local_244_m = (int)text_buffer;
    draw_centred_text(local_244_m, 0x140, 0x3f, 9);
    text_colour = 0xe0;
    LoadStringA(app_instance, 0x2322, (int)text_buffer, 0xff);
    local_248_m = (int)text_buffer;
    draw_centred_text(local_248_m, 0x140, 0x3d, 9);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1b99, (int)text_buffer, 0xff);
    local_24c_l = (int)text_buffer;
    draw_text(local_24c_l, 7, 0x88, 0);
    LoadStringA(app_instance, 0x1b99, (int)text_buffer, 0xff);
    local_250_m = (int)text_buffer;
    draw_text(local_250_m, 0x145, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, (int)text_buffer, 0xff);
    local_254_m = (int)text_buffer;
    draw_text(local_254_m, 0x8e, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, (int)text_buffer, 0xff);
    text_k = (int)text_buffer;
    draw_text(text_k, 0x1cc, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, (int)text_buffer, 0xff);
    local_25c_l = (int)text_buffer;
    draw_text(local_25c_l, 0xe4, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, (int)text_buffer, 0xff);
    local_260_m = (int)text_buffer;
    draw_text(local_260_m, 0x223, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, (int)text_buffer, 0xff);
    local_264_m = (int)text_buffer;
    draw_text(local_264_m, 0x125, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, (int)text_buffer, 0xff);
    local_268_m = (int)text_buffer;
    draw_text(local_268_m, 0x263, 0x88, 0);
    if (session_started == 0) {
        count_7 = qualifying_count;
        for (car_4 = 0; car_4 < count_7; car_4++) {
            *(int *)(local_22c_k + car_4 * 4) = qualifying_times[car_4].car;
        }
    }
    text_colour = 0xb;
    for (car_4 = 0; car_4 < count_7; car_4++) {
        if (car_4 >= 0xd) {
            x_a = 0x145;
        }
        else {
            x_a = 7;
        }
        if (car_4 >= 0xd) {
            local_26c_l = car_4 - 0xd << 4;
        }
        else {
            local_26c_l = car_4 << 4;
        }
        y_a = local_26c_l + 0x98;
        local_238_m = *(int *)(local_22c_k + car_4 * 4);
        text_colour = 0xb;
        if (teams[race_times[local_238_m].team].control == 1) {
            text_colour = 0xdc;
        }
        sprintf((int)text_j, (int)DAT_0071c200, car_4 + 1);
        draw_text((int)text_j, x_a, y_a, 0);
        draw_text(driver_name(race_times[local_238_m].driver), x_a + 0x16, y_a, 0);
        draw_text((int)(team_names + teams[race_times[local_238_m].team].name * 0x14), x_a + 0x87, y_a, 0);
        if (car_4 == 0) {
            sprintf((int)text_j, (int)DAT_0071c208, race_times[local_238_m].hours, race_times[local_238_m].minutes, race_times[local_238_m].seconds, race_times[local_238_m].fraction);
            local_d8_i = *(short *)(DAT_0065125a + ((&local_238_m)[0] + 0) * 0xe) * 0x64 + race_times[(&local_238_m)[0]].minutes * 0x1770 + race_times[local_238_m].hours * 0x57e40 + race_times[local_238_m].fraction / 0x64;
        }
        else {
            if (*(int *)((char *)&local_a0_i + car_4 * 4) != local_a0_i) {
                laps_a = *(int *)((char *)&local_a0_i + car_4 * 4) - local_a0_i;
                LoadStringA(app_instance, 0x12e0, (int)text_buffer, 0xff);
                format = (int)text_buffer;
                sprintf((int)text_j, format, laps_a);
            }
            else {
                local_4_l = *(int *)(local_188_l + car_4 * 4);
                local_4_l -= local_d8_i;
                local_230_l = local_4_l / 0x57e40;
                laps_a = local_230_l;
                local_4_l -= local_230_l * 0x57e40;
                local_230_l = local_4_l / 0x1770;
                local_dc_g = local_230_l;
                local_4_l -= local_230_l * 0x1770;
                local_230_l = local_4_l / 0x64;
                local_e0_i = local_230_l;
                local_4_l -= local_230_l * 0x64;
                local_e4_i = local_4_l;
                sprintf((int)text_j, "+%d:%.2d:%.2d", local_dc_g, local_e0_i, local_e4_i);
            }
        }
        draw_text((int)text_j, x_a + 0xdf, y_a, 0);
        laps_a = race_times[local_238_m].laps;
        if (session_type == 5 && laps_to_run < laps_a) {
            laps_a = laps_to_run;
        }
        if (session_type == 5 && laps_a != 0) {
            laps_a--;
        }
        sprintf((int)text_j, (int)DAT_0071c22c, laps_a);
        draw_text((int)text_j, x_a + 0x12e - text_width((int)text_j, 0), y_a, 0);
    }
}
