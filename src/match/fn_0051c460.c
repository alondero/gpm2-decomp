// MATCH: exact
// Oracle function at virtual address 0x0051c460.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "car.h"
#include "team.h"

extern int unused_0;
extern int DAT_00638ba8;
extern short focus_car;
extern char car_incident;
extern char DAT_00651254;
extern char DAT_00651256;
extern char DAT_00651258;
extern char DAT_0065125a;
extern char DAT_0065125c;
extern short DAT_0066d24e;
extern char team_names;
extern char DAT_0069eb30;
extern unsigned char DAT_0069eb33;
extern char text_buffer;
extern char text_colour;
extern int graphics_buffer;
extern int app_instance;
extern int scratch_buffer;
extern char s___2d___2d___3d_0071c280[];
extern char s__d___2d___2d_0071c2a4[];
extern char s__d___2d___2d_0071c2b4[];
extern char s__d___2d___2d___3d_0071c290[];
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned char * driver_name(int param_1);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_aligned_text();
int FUN_004a0a20(int param_1);
char * last_name(char *param_1);
int * FUN_00522750(int *param_1, int param_2, int param_3);
unsigned int FUN_00522ac0(int param_1, int param_2, char *param_3, unsigned char param_4);
int FUN_00527180(int param_1);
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
        unsigned char *local_2e0;
        unsigned char *local_2dc;
        unsigned char *local_2d8;
        unsigned char *local_2d4;
        unsigned char *local_2d0;
        unsigned char *local_2cc;
        int local_2c8;
        unsigned int local_2c4;
        int local_2c0;
        int local_2bc;
        int local_2b8;
        int local_2b4;
        int local_2b0;
        int local_2ac[40];
        int local_20c[40];
        int local_16c;
        int local_168;
        unsigned int local_164;
        int local_160;
        int local_15c;
        int local_158;
        struct time_value local_150;
        int local_148;
        char local_144[152];
        int local_ac;
        int local_a8;
        int aiStack_a4[39];
        int local_8;
    } f;

    for (f.local_2b0 = 0; f.local_2b0 < 0x27; f.local_2b0 = f.local_2b0 + 1) {
        f.local_2ac[f.local_2b0 + 1] = f.local_2b0;
        if (8 <= cars[f.local_2b0].status) {
            f.local_20c[f.local_2b0 + 1] = -3;
            f.aiStack_a4[f.local_2b0] = -3;
        }
        else {
            f.local_20c[f.local_2b0 + 1] =
                (((*(short *)(&DAT_00651258 + f.local_2b0 * 0xe) * 6000 +
                (int)*(short *)(&DAT_0065125c + f.local_2b0 * 0xe) / 100) * 1 +
                *(short *)(&DAT_0065125a + f.local_2b0 * 0xe) * 100) * 1 +
                *(short *)(&DAT_00651256 + f.local_2b0 * 0xe) * 360000) * 1;
            f.aiStack_a4[f.local_2b0] = (int)*(short *)(&DAT_00651254 + f.local_2b0 * 0xe);
        }
    }
    for (f.local_2b0 = 0; f.local_2b0 < 0x26; f.local_2b0 = f.local_2b0 + 1) {
        for (f.local_2b4 = 0; f.local_2b4 < 0x26; f.local_2b4 = f.local_2b4 + 1) {
            if (f.aiStack_a4[f.local_2b4] < f.aiStack_a4[f.local_2b4 + 1]) {
                f.local_2ac[0] = f.local_20c[f.local_2b4 + 2];
                f.local_20c[f.local_2b4 + 2] = f.local_20c[f.local_2b4 + 1];
                f.local_20c[f.local_2b4 + 1] = f.local_2ac[0];
                f.local_16c = f.aiStack_a4[f.local_2b4 + 1];
                f.aiStack_a4[f.local_2b4 + 1] = f.aiStack_a4[f.local_2b4];
                f.aiStack_a4[f.local_2b4] = f.local_16c;
                f.local_16c = f.local_2ac[f.local_2b4 + 2];
                f.local_2ac[f.local_2b4 + 2] = f.local_2ac[f.local_2b4 + 1];
                f.local_2ac[f.local_2b4 + 1] = f.local_16c;
                continue;
            }
            if ((f.aiStack_a4[f.local_2b4 + 1] == f.aiStack_a4[f.local_2b4]) &&
                (f.local_20c[f.local_2b4 + 2] < f.local_20c[f.local_2b4 + 1])) {
                f.local_2ac[0] = f.local_20c[f.local_2b4 + 2];
                f.local_20c[f.local_2b4 + 2] = f.local_20c[f.local_2b4 + 1];
                f.local_20c[f.local_2b4 + 1] = f.local_2ac[0];
                f.local_16c = f.aiStack_a4[f.local_2b4 + 1];
                f.aiStack_a4[f.local_2b4 + 1] = f.aiStack_a4[f.local_2b4];
                f.aiStack_a4[f.local_2b4] = f.local_16c;
                f.local_16c = f.local_2ac[f.local_2b4 + 2];
                f.local_2ac[f.local_2b4 + 2] = f.local_2ac[f.local_2b4 + 1];
                f.local_2ac[f.local_2b4 + 1] = f.local_16c;
                continue;
            }
        }
    }
    LoadStringA(app_instance, 0x233b, &text_buffer, 0xff);
    f.local_2cc = &text_buffer;
    f.local_2c8 = draw_aligned_text(f.local_2cc, 0x20, 0x14, 10, 0, 0);
    draw_aligned_text(driver_name((int)cars[focus_car].driver),
        f.local_2c8, 0x14, 10, 0, 0);
    LoadStringA(app_instance, 0x233b, &text_buffer, 0xff);
    f.local_2d0 = &text_buffer;
    f.local_2c8 = draw_aligned_text(f.local_2d0, 0x1e, 0x12, 0xdc, 0, 0);
    draw_aligned_text(driver_name((int)cars[focus_car].driver),
        f.local_2c8, 0x12, 0xe0, 0, 0);
    LoadStringA(app_instance, 0x233c, &text_buffer, 0xff);
    f.local_2d4 = &text_buffer;
    draw_aligned_text(f.local_2d4, 0x20, 0x48, 10, 0, 0);
    LoadStringA(app_instance, 0x233c, &text_buffer, 0xff);
    f.local_2d8 = &text_buffer;
    draw_aligned_text(f.local_2d8, 0x1e, 0x46, 0xe0, 0, 0);
    LoadStringA(app_instance, 0x233d, &text_buffer, 0xff);
    f.local_2dc = &text_buffer;
    draw_aligned_text(f.local_2dc, 0x142, 0x48, 10, 0, 0);
    LoadStringA(app_instance, 0x233d, &text_buffer, 0xff);
    f.local_2e0 = &text_buffer;
    draw_aligned_text(f.local_2e0, 0x140, 0x46, 0xe0, 0, 0);
    f.local_ac = (int)cars[focus_car].driver;
    f.local_2c4 = last_name(driver_name(f.local_ac));
    f.local_2bc = (int)cars[focus_car].team;
    f.local_148 = (int)cars[focus_car].position + (int)DAT_0066d24e;
    f.local_2c0 = f.local_148;
    for (f.local_2b8 = 0; f.local_2b8 < 0x1a; f.local_2b8 = f.local_2b8 + 1) {
        if (f.local_2ac[f.local_2b8 + 1] == (int)focus_car) break;
    }
    f.local_20c[0] = f.local_2b8;
    f.local_a8 = 200;
    draw_picture(f.local_2c0, 0x1e, f.local_a8, 0x21, 0x21, scratch_buffer);
    f.local_2c8 = draw_aligned_text(f.local_2c4, 0x43, f.local_a8, 0xdc, 0, 0);
    text_colour = 0xb;
    f.local_2c8 = draw_text(&team_names + (unsigned int)teams[f.local_2bc].name * 0x14,
        0x43, f.local_a8 + 0x20, 0);
    text_colour = 0xdc;
    f.local_150 = *(struct time_value *)FUN_00522750((int *)f.local_2ec, (int)focus_car, (int)focus_car);
    sprintf(f.local_144, s___2d___2d___3d_0071c280, (int)f.local_150.minutes, (int)f.local_150.seconds,
        (int)f.local_150.milliseconds);
    f.local_2c8 = draw_text(f.local_144, f.local_2c8 + 10, f.local_a8 + 0x20, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x233e, &text_buffer, 0xff);
    f.str_2ec = &text_buffer;
    f.local_2c8 = draw_text(f.str_2ec, f.local_2c8 + 0x11, f.local_a8 + 0x20, 0);
    text_colour = 0xdc;
    f.local_164 = FUN_00527180((int)focus_car);
    draw_number(f.local_164, f.local_2c8, f.local_a8 + 0x20, 0);
    draw_picture(teams[f.local_2bc].livery, 0x43, f.local_a8 + 0x30, 0x80, 0x1e, graphics_buffer);
    f.local_a8 = 200;
    draw_picture(f.local_20c[0], 0x140, f.local_a8, 0x21, 0x21, scratch_buffer);
    f.local_2c8 = draw_aligned_text(f.local_2c4, 0x165, f.local_a8, 0xdc, 0, 0);
    text_colour = 0xb;
    f.local_2c8 = draw_text(&team_names + (unsigned int)teams[f.local_2bc].name * 0x14,
        0x165, f.local_a8 + 0x20, 0);
    text_colour = 0xdc;
    sprintf(f.local_144, s__d___2d___2d___3d_0071c290, (int)*(short *)(&DAT_00651256 + focus_car * 0xe)
        , (int)*(short *)(&DAT_00651258 + focus_car * 0xe),
        (int)*(short *)(&DAT_0065125a + focus_car * 0xe),
        (int)*(short *)(&DAT_0065125c + focus_car * 0xe));
    f.local_2c8 = draw_text(f.local_144, f.local_2c8 + 10, f.local_a8 + 0x20, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x233e, &text_buffer, 0xff);
    f.str_2f0 = &text_buffer;
    f.local_2c8 = draw_text(f.str_2f0, f.local_2c8 + 0x11, f.local_a8 + 0x20, 0);
    text_colour = 0xdc;
    draw_number(f.local_164, f.local_2c8, f.local_a8 + 0x20, 0);
    draw_picture(teams[f.local_2bc].livery, 0x165, f.local_a8 + 0x30, 0x80, 0x1e, graphics_buffer);
    if (0 < f.local_2c0) {
        f.local_2b8 = FUN_004a0a20((f.local_2c0 - 1) - (int)DAT_0066d24e);
        f.local_ac = (int)cars[f.local_2b8].driver;
        f.local_2c4 = last_name(driver_name(f.local_ac));
        f.local_2bc = (int)cars[f.local_2b8].team;
        f.local_148 = (int)cars[f.local_2b8].position;
        f.local_a8 = 100;
        draw_picture((int)(&DAT_0066d24e)[0] + f.local_148, 0x1e, f.local_a8, 0x21, 0x21, scratch_buffer);
        f.local_2c8 = draw_aligned_text(f.local_2c4, 0x43, f.local_a8, 0xdc, 0, 0);
        text_colour = 0xb;
        f.local_2c8 = draw_text(&team_names + (unsigned int)teams[f.local_2bc].name * 0x14,
            0x43, f.local_a8 + 0x20, 0);
        text_colour = 0xdc;
        if (*(unsigned char *)((0 + focus_car) * 0x606 + 0x21 + DAT_00638ba8) <
            *(unsigned char *)(f.local_2b8 * 0x606 + 0x21 + DAT_00638ba8)) {
            LoadStringA(app_instance, 0x12e0, &text_buffer, 0xff);
            f.str_2f4 = &text_buffer;
            sprintf(f.local_144, f.str_2f4,
                (unsigned int)cars[f.local_2b8].lap -
                (unsigned int)cars[focus_car].lap);
        }
        else {
            FUN_00522ac0((int)focus_car, f.local_2b8, f.local_144, 1);
        }
        f.local_2c8 = draw_text(f.local_144, f.local_2c8 + 10, f.local_a8 + 0x20, 0);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x233e, &text_buffer, 0xff);
        f.str_2f8 = &text_buffer;
        f.local_2c8 = draw_text(f.str_2f8, f.local_2c8 + 0x11, f.local_a8 + 0x20, 0);
        text_colour = 0xdc;
        f.local_164 = FUN_00527180(f.local_2b8);
        draw_number(f.local_164, f.local_2c8, f.local_a8 + 0x20, 0);
        draw_picture(teams[f.local_2bc].livery, 0x43, f.local_a8 + 0x30, 0x80, 0x1e, graphics_buffer);
    }
    if (0 < f.local_20c[0]) {
        f.local_2b8 = f.local_2ac[f.local_20c[0]];
        f.local_ac = (int)cars[f.local_2b8].driver;
        f.local_2c4 = last_name(driver_name(f.local_ac));
        f.local_2bc = (int)cars[f.local_2b8].team;
        f.local_148 = f.local_20c[0] - 1;
        f.local_a8 = 100;
        draw_picture(f.local_148, 0x140, f.local_a8, 0x21, 0x21, scratch_buffer);
        f.local_2c8 = draw_aligned_text(f.local_2c4, 0x165, f.local_a8, 0xdc, 0, 0);
        text_colour = 0xb;
        f.local_2c8 = draw_text(&team_names + (unsigned int)teams[f.local_2bc].name * 0x14,
            0x165, f.local_a8 + 0x20, 0);
        text_colour = 0xdc;
        f.local_158 = f.local_20c[f.local_20c[0] + 1];
        f.local_8 = f.local_20c[f.local_20c[0]];
        if (*(unsigned char *)((0 + focus_car) * 0x606 + 0x21 + DAT_00638ba8) <
            *(unsigned char *)(f.local_2b8 * 0x606 + 0x21 + DAT_00638ba8)) {
            LoadStringA(app_instance, 0x12e0, &text_buffer, 0xff);
            f.str_2fc = &text_buffer;
            sprintf(f.local_144, f.str_2fc,
                (unsigned int)cars[f.local_2b8].lap -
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
            sprintf(f.local_144, s__d___2d___2d_0071c2a4, f.local_15c, f.local_160, f.local_168);
        }
        f.local_2c8 = draw_text(f.local_144, f.local_2c8 + 10, f.local_a8 + 0x20, 0);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x233e, &text_buffer, 0xff);
        f.str_300 = &text_buffer;
        f.local_2c8 = draw_text(f.str_300, f.local_2c8 + 0x11, f.local_a8 + 0x20, 0);
        text_colour = 0xdc;
        f.local_164 = FUN_00527180(f.local_2b8);
        draw_number(f.local_164, f.local_2c8, f.local_a8 + 0x20, 0);
        draw_picture(teams[f.local_2bc].livery, 0x165, f.local_a8 + 0x30, 0x80, 0x1e, graphics_buffer);
    }
    if (f.local_2c0 < 0x19) {
        f.local_2b8 = FUN_004a0a20((f.local_2c0 + 1) - (int)DAT_0066d24e);
        if ((&car_incident)[f.local_2b8] == 0) {
            f.local_ac = (int)cars[f.local_2b8].driver;
            f.local_2c4 = last_name(driver_name(f.local_ac));
            f.local_2bc = (int)cars[f.local_2b8].team;
            f.local_148 = (int)cars[f.local_2b8].position;
            f.local_a8 = 300;
            draw_picture((int)(&DAT_0066d24e)[0] + f.local_148, 0x1e, f.local_a8, 0x21, 0x21, scratch_buffer);
            f.local_2c8 = draw_aligned_text(f.local_2c4, 0x43, f.local_a8, 0xdc, 0, 0);
            text_colour = 0xb;
            f.local_2c8 = draw_text(&team_names + (unsigned int)teams[f.local_2bc].name * 0x14,
                0x43, f.local_a8 + 0x20, 0);
            text_colour = 0xdc;
            if (*(unsigned char *)(f.local_2b8 * 0x606 + 0x21 + DAT_00638ba8) <
                *(unsigned char *)((0 + focus_car) * 0x606 + 0x21 + DAT_00638ba8)) {
                LoadStringA(app_instance, 0x12e0, &text_buffer, 0xff);
                f.str_304 = &text_buffer;
                sprintf(f.local_144, f.str_304,
                    (unsigned int)cars[focus_car].lap -
                    (unsigned int)cars[f.local_2b8].lap);
            }
            else {
                FUN_00522ac0((int)focus_car, f.local_2b8, f.local_144, 1);
            }
            f.local_2c8 = draw_text(f.local_144, f.local_2c8 + 10, f.local_a8 + 0x20, 0);
            text_colour = 0xb;
            LoadStringA(app_instance, 0x233e, &text_buffer, 0xff);
            f.str_308 = &text_buffer;
            f.local_2c8 = draw_text(f.str_308, f.local_2c8 + 0x11, f.local_a8 + 0x20, 0);
            text_colour = 0xdc;
            f.local_164 = FUN_00527180(f.local_2b8);
            draw_number(f.local_164, f.local_2c8, f.local_a8 + 0x20, 0);
            draw_picture(teams[f.local_2bc].livery, 0x43, f.local_a8 + 0x30, 0x80, 0x1e, graphics_buffer);
        }
    }
    if (f.local_20c[0] < 0x19) {
        f.local_2b8 = f.local_2ac[f.local_20c[0] + 2];
        if ((&car_incident)[f.local_2b8] == 0) {
            f.local_ac = (int)cars[f.local_2b8].driver;
            f.local_2c4 = last_name(driver_name(f.local_ac));
            f.local_2bc = (int)cars[f.local_2b8].team;
            f.local_148 = f.local_20c[0] + 1;
            f.local_a8 = 300;
            draw_picture(f.local_148, 0x140, f.local_a8, 0x21, 0x21, scratch_buffer);
            f.local_2c8 = draw_aligned_text(f.local_2c4, 0x165, f.local_a8, 0xdc, 0, 0);
            text_colour = 0xb;
            f.local_2c8 = draw_text(&team_names + (unsigned int)teams[f.local_2bc].name * 0x14,
                0x165, f.local_a8 + 0x20, 0);
            text_colour = 0xdc;
            f.local_158 = f.local_20c[f.local_20c[0] + 1];
            f.local_8 = f.local_20c[f.local_20c[0] + 2];
            if (*(unsigned char *)(f.local_2b8 * 0x606 + 0x21 + DAT_00638ba8) <
                *(unsigned char *)((0 + focus_car) * 0x606 + 0x21 + DAT_00638ba8)) {
                LoadStringA(app_instance, 0x12e0, &text_buffer, 0xff);
                f.str_30c = &text_buffer;
                sprintf(f.local_144, f.str_30c,
                    (unsigned int)cars[focus_car].lap -
                    (unsigned int)cars[f.local_2b8].lap);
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
                sprintf(f.local_144, s__d___2d___2d_0071c2b4, f.local_15c, f.local_160, f.local_168);
            }
            f.local_2c8 = draw_text(f.local_144, f.local_2c8 + 10, f.local_a8 + 0x20, 0);
            text_colour = 0xb;
            LoadStringA(app_instance, 0x233e, &text_buffer, 0xff);
            f.str_310 = &text_buffer;
            f.local_2c8 = draw_text(f.str_310, f.local_2c8 + 0x11, f.local_a8 + 0x20, 0);
            text_colour = 0xdc;
            f.local_164 = FUN_00527180(f.local_2b8);
            draw_number(f.local_164, f.local_2c8, f.local_a8 + 0x20, 0);
            draw_picture(teams[f.local_2bc].livery, 0x165, f.local_a8 + 0x30, 0x80, 0x1e, graphics_buffer);
        }
    }
}
