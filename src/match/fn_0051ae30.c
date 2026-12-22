// MATCH: exact
// Oracle function at virtual address 0x0051ae30.

#include "car.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char team_names[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_0071c240[];
extern char DAT_0071c248[];
extern char DAT_0071c260[];
extern char DAT_0071c264[];
extern int draw_text();
extern int draw_centred_text();
extern int text_width();
extern int driver_name();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_qualifying_list(void)
{
    int local_11;
    int local_7;
    int text_h;
    int text_8;
    int text_g;
    int text_7;
    int text_f;
    int text_6;
    int text_e;
    int text_5;
    int text_d;
    int text_4;
    int local_18c;
    int j;
    int this_car;
    int this_other_car;
    int local_2;
    char local_1[4];
    char local_174[152];
    int h;
    char local_d8[4];
    char local_9[152];
    int a;
    int local_13;
    char text_11[52];

    for (this_other_car = 0; this_other_car < 0x27; this_other_car++) {
        *(int *)(local_1 + this_other_car * 4) = this_other_car;
        if (cars[this_other_car].status == session_type || cars[this_other_car].status == session_type + 0x14) {
            local_18c = 1;
        }
        else {
            local_18c = 0;
        }
        if (local_18c == 0) {
            *(int *)(local_d8 + this_other_car * 4) = 0x7fffffff;
        }
        else {
            if (cars[this_other_car].lap < 2 || cars[this_other_car].best_minutes > 5) {
                *(int *)(local_d8 + this_other_car * 4) = 0xffffff;
            }
            else {
                *(int *)(local_d8 + this_other_car * 4) = cars[this_other_car].best_minutes * 0xea60 + cars[this_other_car].best_seconds * 0x3e8 + cars[this_other_car].best_fraction;
            }
        }
    }
    for (this_other_car = 0; this_other_car < 0x26; this_other_car++) {
        for (j = 0; j < 0x26; j++) {
            if (*(int *)(local_9 + j * 4) < *(int *)(local_d8 + j * 4)) {
                local_2 = *(int *)(local_9 + j * 4);
                *(int *)(local_9 + j * 4) = *(int *)(local_d8 + j * 4);
                *(int *)(local_d8 + j * 4) = local_2;
                local_13 = *(int *)(local_174 + j * 4);
                *(int *)(local_174 + j * 4) = *(int *)(local_1 + j * 4);
                *(int *)(local_1 + j * 4) = local_13;
                continue;
            }
        }
    }
    text_colour = 0xa;
    LoadStringA(app_instance, 0x2339, (int)text_buffer, 0xff);
    text_4 = (int)text_buffer;
    draw_centred_text(text_4, 0x140, 0x3f, 9);
    text_colour = 0xe0;
    LoadStringA(app_instance, 0x2339, (int)text_buffer, 0xff);
    text_d = (int)text_buffer;
    draw_centred_text(text_d, 0x140, 0x3d, 9);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1b99, (int)text_buffer, 0xff);
    text_5 = (int)text_buffer;
    draw_text(text_5, 7, 0x88, 0);
    LoadStringA(app_instance, 0x1b99, (int)text_buffer, 0xff);
    text_e = (int)text_buffer;
    draw_text(text_e, 0x145, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, (int)text_buffer, 0xff);
    text_6 = (int)text_buffer;
    draw_text(text_6, 0x8e, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, (int)text_buffer, 0xff);
    text_f = (int)text_buffer;
    draw_text(text_f, 0x1cc, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, (int)text_buffer, 0xff);
    text_7 = (int)text_buffer;
    draw_text(text_7, 0xe4, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, (int)text_buffer, 0xff);
    text_g = (int)text_buffer;
    draw_text(text_g, 0x223, 0x88, 0);
    if (session_type == 5) {
        LoadStringA(app_instance, 0x1b9c, (int)text_buffer, 0xff);
        text_8 = (int)text_buffer;
        draw_text(text_8, 0x125, 0x88, 0);
        LoadStringA(app_instance, 0x1b9c, (int)text_buffer, 0xff);
        text_h = (int)text_buffer;
        draw_text(text_h, 0x263, 0x88, 0);
    }
    if (session_type < 5) {
    }
    text_colour = 0xb;
    for (this_other_car = 0; this_other_car < 0x1a; this_other_car++) {
        if (this_other_car >= 0xd) {
            a = 0x145;
        }
        else {
            a = 7;
        }
        if (this_other_car >= 0xd) {
            local_7 = this_other_car - 0xd << 4;
        }
        else {
            local_7 = this_other_car << 4;
        }
        h = local_7 + 0x98;
        this_car = *(int *)(local_1 + this_other_car * 4);
        if ((race_flags & 8) != 0 && (this_car < 0 || this_car > 0xb)) {
            continue;
        }
        if (cars[this_car].status == session_type || cars[this_car].status == session_type + 0x14) {
            local_11 = 1;
        }
        else {
            local_11 = 0;
        }
        if (local_11 == 0) {
            continue;
        }
        text_colour = 0xb;
        if (teams[cars[this_car].team].control == 1) {
            text_colour = 0xdc;
        }
        sprintf((int)text_11, (int)DAT_0071c240, this_other_car + 1);
        draw_text((int)text_11, a, h, 0);
        draw_text(driver_name(cars[this_car].driver), a + 0x16, h, 0);
        draw_text((int)(team_names + teams[cars[this_car].team].name * 0x14), a + 0x87, h, 0);
        if (cars[this_car].best_minutes > 5 || (cars[this_car].best_minutes > 5 && cars[this_car].lap < 2)) {
            sprintf((int)text_11, (int)DAT_0071c248);
        }
        else {
            sprintf((int)text_11, "%d:%.2d.%.3d", cars[this_car].best_minutes, cars[this_car].best_seconds, cars[this_car].best_fraction);
        }
        draw_text((int)text_11, a + 0xdf, h, 0);
        if (cars[this_car].best_minutes > 5 || (cars[this_car].best_minutes > 5 && cars[this_car].lap < 2)) {
            strcpy((int)text_11, (int)DAT_0071c260);
        }
        else {
            sprintf((int)text_11, (int)DAT_0071c264, cars[this_car].best_lap_number);
        }
        if (session_type == 5) {
            draw_text((int)text_11, a + 0x12e - text_width((int)text_11, 0), h, 0);
        }
    }
    if ((race_flags & 8) != 0) {
    }
    else {
        this_other_car = 0;
    }
}
