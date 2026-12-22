// MATCH: exact
// Oracle function at virtual address 0x0051c460.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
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
extern int unused_0;
extern short focus_car;
extern char car_incident;
extern short cars_finished;
extern char team_names;
extern char text_buffer;
extern char text_colour;
extern int graphics_buffer;
extern int app_instance;
extern int scratch_buffer;
extern char s___2d___2d___3d_0071c280[];
extern char s__d___2d___2d_0071c2a4[];
extern char s__d___2d___2d_0071c2b4[];
extern char s__d___2d___2d___3d_0071c290[];
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_aligned_text();
int car_in_place(int place);
char * last_name(char *name);
int * gap_between_cars(int *param_1, int car, int other_car);
unsigned int FUN_00522ac0(int car, int other_car, char *text, unsigned char param_4);
int car_number(int car);
int sprintf();

struct time_value {
    int unused0;
    short minutes;
    short seconds;
    short milliseconds;
    short unused10;
};

void FUN_0051c460(void)
{
    struct frame {
        unsigned char *str_310;
        unsigned char *str_30c;
        unsigned char *str_308;
        unsigned char *str_304;
        unsigned char *str_300;
        unsigned char *str_2fc;
        unsigned char *str_2f8;
        unsigned char *str_2f4;
        unsigned char *str_2f0;
        unsigned char *str_2ec;
        unsigned char local_2ec[12];
        unsigned char *text;
        unsigned char *text_2;
        unsigned char *text_3;
        unsigned char *text_4;
        unsigned char *text_5;
        unsigned char *text_6;
        int x;
        unsigned int name;
        int picture;
        int team;
        int car;
        int i;
        int other_car;
        int local_2ac[40];
        int local_20c[40];
        int local_16c;
        int local_168;
        unsigned int number;
        int local_160;
        int local_15c;
        int local_158;
        struct time_value local_150;
        int local_148;
        char text_7[152];
        int driver;
        int y;
        int aiStack_a4[39];
        int local_8;
    } f;

    for (f.other_car = 0; f.other_car < 0x27; f.other_car = f.other_car + 1) {
        f.local_2ac[f.other_car + 1] = f.other_car;
        if (8 <= cars[f.other_car].status) {
            f.local_20c[f.other_car + 1] = -3;
            f.aiStack_a4[f.other_car] = -3;
        }
        else {
            f.local_20c[f.other_car + 1] =
                (((race_times[f.other_car].minutes * 6000 +
                (int)race_times[f.other_car].fraction / 100) * 1 +
                race_times[f.other_car].seconds * 100) * 1 +
                race_times[f.other_car].hours * 360000) * 1;
            f.aiStack_a4[f.other_car] = (int)race_times[f.other_car].laps;
        }
    }
    for (f.other_car = 0; f.other_car < 0x26; f.other_car = f.other_car + 1) {
        for (f.i = 0; f.i < 0x26; f.i = f.i + 1) {
            if (f.aiStack_a4[f.i] < f.aiStack_a4[f.i + 1]) {
                f.local_2ac[0] = f.local_20c[f.i + 2];
                f.local_20c[f.i + 2] = f.local_20c[f.i + 1];
                f.local_20c[f.i + 1] = f.local_2ac[0];
                f.local_16c = f.aiStack_a4[f.i + 1];
                f.aiStack_a4[f.i + 1] = f.aiStack_a4[f.i];
                f.aiStack_a4[f.i] = f.local_16c;
                f.local_16c = f.local_2ac[f.i + 2];
                f.local_2ac[f.i + 2] = f.local_2ac[f.i + 1];
                f.local_2ac[f.i + 1] = f.local_16c;
                continue;
            }
            if ((f.aiStack_a4[f.i + 1] == f.aiStack_a4[f.i]) &&
                (f.local_20c[f.i + 2] < f.local_20c[f.i + 1])) {
                f.local_2ac[0] = f.local_20c[f.i + 2];
                f.local_20c[f.i + 2] = f.local_20c[f.i + 1];
                f.local_20c[f.i + 1] = f.local_2ac[0];
                f.local_16c = f.aiStack_a4[f.i + 1];
                f.aiStack_a4[f.i + 1] = f.aiStack_a4[f.i];
                f.aiStack_a4[f.i] = f.local_16c;
                f.local_16c = f.local_2ac[f.i + 2];
                f.local_2ac[f.i + 2] = f.local_2ac[f.i + 1];
                f.local_2ac[f.i + 1] = f.local_16c;
                continue;
            }
        }
    }
    LoadStringA(app_instance, 0x233b, &text_buffer, 0xff);
    f.text_6 = &text_buffer;
    f.x = draw_aligned_text(f.text_6, 0x20, 0x14, 10, 0, 0);
    draw_aligned_text(driver_name((int)cars[focus_car].driver),
        f.x, 0x14, 10, 0, 0);
    LoadStringA(app_instance, 0x233b, &text_buffer, 0xff);
    f.text_5 = &text_buffer;
    f.x = draw_aligned_text(f.text_5, 0x1e, 0x12, 0xdc, 0, 0);
    draw_aligned_text(driver_name((int)cars[focus_car].driver),
        f.x, 0x12, 0xe0, 0, 0);
    LoadStringA(app_instance, 0x233c, &text_buffer, 0xff);
    f.text_4 = &text_buffer;
    draw_aligned_text(f.text_4, 0x20, 0x48, 10, 0, 0);
    LoadStringA(app_instance, 0x233c, &text_buffer, 0xff);
    f.text_3 = &text_buffer;
    draw_aligned_text(f.text_3, 0x1e, 0x46, 0xe0, 0, 0);
    LoadStringA(app_instance, 0x233d, &text_buffer, 0xff);
    f.text_2 = &text_buffer;
    draw_aligned_text(f.text_2, 0x142, 0x48, 10, 0, 0);
    LoadStringA(app_instance, 0x233d, &text_buffer, 0xff);
    f.text = &text_buffer;
    draw_aligned_text(f.text, 0x140, 0x46, 0xe0, 0, 0);
    f.driver = (int)cars[focus_car].driver;
    f.name = last_name(driver_name(f.driver));
    f.team = (int)cars[focus_car].team;
    f.local_148 = (int)cars[focus_car].position + (int)cars_finished;
    f.picture = f.local_148;
    for (f.car = 0; f.car < 0x1a; f.car = f.car + 1) {
        if (f.local_2ac[f.car + 1] == (int)focus_car) break;
    }
    f.local_20c[0] = f.car;
    f.y = 200;
    draw_picture(f.picture, 0x1e, f.y, 0x21, 0x21, scratch_buffer);
    f.x = draw_aligned_text(f.name, 0x43, f.y, 0xdc, 0, 0);
    text_colour = 0xb;
    f.x = draw_text(&team_names + (unsigned int)teams[f.team].name * 0x14,
        0x43, f.y + 0x20, 0);
    text_colour = 0xdc;
    f.local_150 = *(struct time_value *)gap_between_cars((int *)f.local_2ec, (int)focus_car, (int)focus_car);
    sprintf(f.text_7, s___2d___2d___3d_0071c280, (int)f.local_150.minutes, (int)f.local_150.seconds,
        (int)f.local_150.milliseconds);
    f.x = draw_text(f.text_7, f.x + 10, f.y + 0x20, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x233e, &text_buffer, 0xff);
    f.str_2ec = &text_buffer;
    f.x = draw_text(f.str_2ec, f.x + 0x11, f.y + 0x20, 0);
    text_colour = 0xdc;
    f.number = car_number((int)focus_car);
    draw_number(f.number, f.x, f.y + 0x20, 0);
    draw_picture(teams[f.team].livery, 0x43, f.y + 0x30, 0x80, 0x1e, graphics_buffer);
    f.y = 200;
    draw_picture(f.local_20c[0], 0x140, f.y, 0x21, 0x21, scratch_buffer);
    f.x = draw_aligned_text(f.name, 0x165, f.y, 0xdc, 0, 0);
    text_colour = 0xb;
    f.x = draw_text(&team_names + (unsigned int)teams[f.team].name * 0x14,
        0x165, f.y + 0x20, 0);
    text_colour = 0xdc;
    sprintf(f.text_7, s__d___2d___2d___3d_0071c290, (int)race_times[focus_car].hours
        , (int)race_times[focus_car].minutes,
        (int)race_times[focus_car].seconds,
        (int)race_times[focus_car].fraction);
    f.x = draw_text(f.text_7, f.x + 10, f.y + 0x20, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x233e, &text_buffer, 0xff);
    f.str_2f0 = &text_buffer;
    f.x = draw_text(f.str_2f0, f.x + 0x11, f.y + 0x20, 0);
    text_colour = 0xdc;
    draw_number(f.number, f.x, f.y + 0x20, 0);
    draw_picture(teams[f.team].livery, 0x165, f.y + 0x30, 0x80, 0x1e, graphics_buffer);
    if (0 < f.picture) {
        f.car = car_in_place((f.picture - 1) - (int)cars_finished);
        f.driver = (int)cars[f.car].driver;
        f.name = last_name(driver_name(f.driver));
        f.team = (int)cars[f.car].team;
        f.local_148 = (int)cars[f.car].position;
        f.y = 100;
        draw_picture((int)(&cars_finished)[0] + f.local_148, 0x1e, f.y, 0x21, 0x21, scratch_buffer);
        f.x = draw_aligned_text(f.name, 0x43, f.y, 0xdc, 0, 0);
        text_colour = 0xb;
        f.x = draw_text(&team_names + (unsigned int)teams[f.team].name * 0x14,
            0x43, f.y + 0x20, 0);
        text_colour = 0xdc;
        if (cars[focus_car].lap <
            cars[f.car].lap) {
            LoadStringA(app_instance, 0x12e0, &text_buffer, 0xff);
            f.str_2f4 = &text_buffer;
            sprintf(f.text_7, f.str_2f4,
                (unsigned int)cars[f.car].lap -
                (unsigned int)cars[focus_car].lap);
        }
        else {
            FUN_00522ac0((int)focus_car, f.car, f.text_7, 1);
        }
        f.x = draw_text(f.text_7, f.x + 10, f.y + 0x20, 0);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x233e, &text_buffer, 0xff);
        f.str_2f8 = &text_buffer;
        f.x = draw_text(f.str_2f8, f.x + 0x11, f.y + 0x20, 0);
        text_colour = 0xdc;
        f.number = car_number(f.car);
        draw_number(f.number, f.x, f.y + 0x20, 0);
        draw_picture(teams[f.team].livery, 0x43, f.y + 0x30, 0x80, 0x1e, graphics_buffer);
    }
    if (0 < f.local_20c[0]) {
        f.car = f.local_2ac[f.local_20c[0]];
        f.driver = (int)cars[f.car].driver;
        f.name = last_name(driver_name(f.driver));
        f.team = (int)cars[f.car].team;
        f.local_148 = f.local_20c[0] - 1;
        f.y = 100;
        draw_picture(f.local_148, 0x140, f.y, 0x21, 0x21, scratch_buffer);
        f.x = draw_aligned_text(f.name, 0x165, f.y, 0xdc, 0, 0);
        text_colour = 0xb;
        f.x = draw_text(&team_names + (unsigned int)teams[f.team].name * 0x14,
            0x165, f.y + 0x20, 0);
        text_colour = 0xdc;
        f.local_158 = f.local_20c[f.local_20c[0] + 1];
        f.local_8 = f.local_20c[f.local_20c[0]];
        if (cars[focus_car].lap <
            cars[f.car].lap) {
            LoadStringA(app_instance, 0x12e0, &text_buffer, 0xff);
            f.str_2fc = &text_buffer;
            sprintf(f.text_7, f.str_2fc,
                (unsigned int)cars[f.car].lap -
                (unsigned int)cars[focus_car].lap);
        }
        else {
            if ((&f.local_158)[0] > f.local_8) {
                f.local_8 = f.local_158 - f.local_8;
            }
            else {
                f.local_8 = f.local_8 - f.local_158;
            }
            f.local_2ac[0] = f.local_8 / 360000;
            f.local_16c = f.local_2ac[0];
            f.local_8 = f.local_8 - f.local_2ac[0] * 360000;
            f.local_2ac[0] = f.local_8 / 6000;
            f.local_15c = f.local_2ac[0];
            f.local_8 = f.local_8 - f.local_2ac[0] * 6000;
            f.local_2ac[0] = f.local_8 / 100;
            f.local_160 = f.local_2ac[0];
            f.local_8 = f.local_8 - f.local_2ac[0] * 100;
            f.local_168 = f.local_8;
            sprintf(f.text_7, s__d___2d___2d_0071c2a4, f.local_15c, f.local_160, f.local_168);
        }
        f.x = draw_text(f.text_7, f.x + 10, f.y + 0x20, 0);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x233e, &text_buffer, 0xff);
        f.str_300 = &text_buffer;
        f.x = draw_text(f.str_300, f.x + 0x11, f.y + 0x20, 0);
        text_colour = 0xdc;
        f.number = car_number(f.car);
        draw_number(f.number, f.x, f.y + 0x20, 0);
        draw_picture(teams[f.team].livery, 0x165, f.y + 0x30, 0x80, 0x1e, graphics_buffer);
    }
    if (f.picture < 0x19) {
        f.car = car_in_place((f.picture + 1) - (int)cars_finished);
        if ((&car_incident)[f.car] == 0) {
            f.driver = (int)cars[f.car].driver;
            f.name = last_name(driver_name(f.driver));
            f.team = (int)cars[f.car].team;
            f.local_148 = (int)cars[f.car].position;
            f.y = 300;
            draw_picture((int)(&cars_finished)[0] + f.local_148, 0x1e, f.y, 0x21, 0x21, scratch_buffer);
            f.x = draw_aligned_text(f.name, 0x43, f.y, 0xdc, 0, 0);
            text_colour = 0xb;
            f.x = draw_text(&team_names + (unsigned int)teams[f.team].name * 0x14,
                0x43, f.y + 0x20, 0);
            text_colour = 0xdc;
            if (cars[f.car].lap <
                cars[focus_car].lap) {
                LoadStringA(app_instance, 0x12e0, &text_buffer, 0xff);
                f.str_304 = &text_buffer;
                sprintf(f.text_7, f.str_304,
                    (unsigned int)cars[focus_car].lap -
                    (unsigned int)cars[f.car].lap);
            }
            else {
                FUN_00522ac0((int)focus_car, f.car, f.text_7, 1);
            }
            f.x = draw_text(f.text_7, f.x + 10, f.y + 0x20, 0);
            text_colour = 0xb;
            LoadStringA(app_instance, 0x233e, &text_buffer, 0xff);
            f.str_308 = &text_buffer;
            f.x = draw_text(f.str_308, f.x + 0x11, f.y + 0x20, 0);
            text_colour = 0xdc;
            f.number = car_number(f.car);
            draw_number(f.number, f.x, f.y + 0x20, 0);
            draw_picture(teams[f.team].livery, 0x43, f.y + 0x30, 0x80, 0x1e, graphics_buffer);
        }
    }
    if (f.local_20c[0] < 0x19) {
        f.car = f.local_2ac[f.local_20c[0] + 2];
        if ((&car_incident)[f.car] == 0) {
            f.driver = (int)cars[f.car].driver;
            f.name = last_name(driver_name(f.driver));
            f.team = (int)cars[f.car].team;
            f.local_148 = f.local_20c[0] + 1;
            f.y = 300;
            draw_picture(f.local_148, 0x140, f.y, 0x21, 0x21, scratch_buffer);
            f.x = draw_aligned_text(f.name, 0x165, f.y, 0xdc, 0, 0);
            text_colour = 0xb;
            f.x = draw_text(&team_names + (unsigned int)teams[f.team].name * 0x14,
                0x165, f.y + 0x20, 0);
            text_colour = 0xdc;
            f.local_158 = f.local_20c[f.local_20c[0] + 1];
            f.local_8 = f.local_20c[f.local_20c[0] + 2];
            if (cars[f.car].lap <
                cars[focus_car].lap) {
                LoadStringA(app_instance, 0x12e0, &text_buffer, 0xff);
                f.str_30c = &text_buffer;
                sprintf(f.text_7, f.str_30c,
                    (unsigned int)cars[focus_car].lap -
                    (unsigned int)cars[f.car].lap);
            }
            else {
                if ((&f.local_158)[0] > f.local_8) {
                    f.local_8 = f.local_158 - f.local_8;
                }
                else {
                    f.local_8 = f.local_8 - f.local_158;
                }
                f.local_2ac[0] = f.local_8 / 360000;
                f.local_16c = f.local_2ac[0];
                f.local_8 = f.local_8 - f.local_2ac[0] * 360000;
                f.local_2ac[0] = f.local_8 / 6000;
                f.local_15c = f.local_2ac[0];
                f.local_8 = f.local_8 - f.local_2ac[0] * 6000;
                f.local_2ac[0] = f.local_8 / 100;
                f.local_160 = f.local_2ac[0];
                f.local_8 = f.local_8 - f.local_2ac[0] * 100;
                f.local_168 = f.local_8;
                sprintf(f.text_7, s__d___2d___2d_0071c2b4, f.local_15c, f.local_160, f.local_168);
            }
            f.x = draw_text(f.text_7, f.x + 10, f.y + 0x20, 0);
            text_colour = 0xb;
            LoadStringA(app_instance, 0x233e, &text_buffer, 0xff);
            f.str_310 = &text_buffer;
            f.x = draw_text(f.str_310, f.x + 0x11, f.y + 0x20, 0);
            text_colour = 0xdc;
            f.number = car_number(f.car);
            draw_number(f.number, f.x, f.y + 0x20, 0);
            draw_picture(teams[f.team].livery, 0x165, f.y + 0x30, 0x80, 0x1e, graphics_buffer);
        }
    }
}
