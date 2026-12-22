// MATCH: exact
// Oracle function at virtual address 0x00527690.

#include "popup.h"
#include "engine.h"
#include "car.h"
#include "chassis.h"
#include "team.h"

extern char DAT_00661140[];
extern int car_out_shown;
extern char engine_names[];
extern char DAT_006b47ae[];
extern char DAT_006b4808[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_0071c504[];
extern char component_names[];
extern int draw_text();
extern int driver_name();
extern int load_backdrop();
extern int trim_name();
extern int part_can_be_changed();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strchr();
extern int strcpy();

void draw_car_out_panel(void)
{
    int format_a;
    char other_name[200];
    int format_2;
    int the_format;
    int format_6;
    int format_5;
    int format_k;
    int format_i;
    int car_2;
    int format_9;
    int local_9;
    int driver_a;
    int format_l;
    int format_j;
    int seat_3;
    char trimmed_4[52];
    char text_j[200];
    int team_2;
    int this_format;
    int the_kind;
    int format;
    int format_8;
    int the_component;
    int format_n;
    int format_7;
    int format_m;

    car_2 = cars_out[car_out_shown].car;
    the_kind = cars_out[car_out_shown].kind;
    local_9 = cars_out[car_out_shown].value;
    if (car_2 >= 0) {
        driver_a = cars[car_2].driver;
        team_2 = cars[car_2].team;
        seat_3 = cars[car_2].seat;
    }
    strcpy((int)other_name, "outrace.pcx");
    switch (the_kind) {
    case 0x1c:
        strcpy((int)other_name, (int)DAT_0071c504);
        break;
    case 0x19:
        LoadStringA(app_instance, 0x26d8, (int)text_buffer, 0xff);
        format_5 = (int)text_buffer;
        sprintf((int)text_j, format_5, driver_name(driver_a));
        break;
    case 0x18:
        LoadStringA(app_instance, 0x26e4, (int)text_buffer, 0xff);
        the_format = (int)text_buffer;
        sprintf((int)text_j, the_format, driver_name(driver_a), driver_name(driver_a));
        break;
    case 0x1a:
        LoadStringA(app_instance, 0x26e5, (int)text_buffer, 0xff);
        format = (int)text_buffer;
        sprintf((int)text_j, format, driver_name(driver_a));
        break;
    case 0x17:
        LoadStringA(app_instance, 0x26d9, (int)text_buffer, 0xff);
        format_6 = (int)text_buffer;
        sprintf((int)text_j, format_6, driver_name(driver_a), driver_name(driver_a));
        break;
    case 0x15:
        trim_name((int)(engine_names + engines[teams[team_2].engine].name * 0x14), (int)trimmed_4);
        if (engines[teams[team_2].engine].price == 0) {
            LoadStringA(app_instance, 0x26d6, (int)text_buffer, 0xff);
            format_7 = (int)text_buffer;
            sprintf((int)text_j, format_7, driver_name(driver_a), (int)trimmed_4);
        }
        else {
            LoadStringA(app_instance, 0x26d7, (int)text_buffer, 0xff);
            format_8 = (int)text_buffer;
            sprintf((int)text_j, format_8, driver_name(driver_a), (int)trimmed_4);
            *(char *)(DAT_006b4808 + (team_2 + 0) * 0x1b0 + seat_3 * 0x90) = 0;
        }
        break;
    case 0x1b:
        strcpy((int)text_j, (int)DAT_00661140);
        break;
    default:
        LoadStringA(app_instance, 0x26de, (int)text_buffer, 0xff);
        this_format = (int)text_buffer;
        sprintf((int)text_j, this_format, driver_name(driver_a));
        switch (the_kind) {
        case 0xc:
            LoadStringA(app_instance, 0x26db, (int)text_buffer, 0xff);
            format_9 = (int)text_buffer;
            sprintf(strchr((int)text_j, 0), format_9, driver_name(driver_a));
            break;
        case 0xa:
        case 0xb:
            LoadStringA(app_instance, 0x26dc, (int)text_buffer, 0xff);
            format_i = (int)text_buffer;
            sprintf(strchr((int)text_j, 0), format_i, driver_name(driver_a));
            break;
        case 3:
        case 6:
            LoadStringA(app_instance, 0x26df, (int)text_buffer, 0xff);
            format_j = (int)text_buffer;
            sprintf(strchr((int)text_j, 0), format_j, driver_name(driver_a));
            break;
        case 2:
            LoadStringA(app_instance, 0x26e0, (int)text_buffer, 0xff);
            format_k = (int)text_buffer;
            sprintf(strchr((int)text_j, 0), format_k, driver_name(driver_a));
            break;
        case 1:
            LoadStringA(app_instance, 0x26e1, (int)text_buffer, 0xff);
            format_l = (int)text_buffer;
            sprintf(strchr((int)text_j, 0), format_l, driver_name(driver_a));
            break;
        case 0xd:
            LoadStringA(app_instance, 0x26e3, (int)text_buffer, 0xff);
            format_m = (int)text_buffer;
            sprintf(strchr((int)text_j, 0), format_m, driver_name(driver_a));
            break;
        case 0xe:
            LoadStringA(app_instance, 0x26e2, (int)text_buffer, 0xff);
            format_n = (int)text_buffer;
            sprintf(strchr((int)text_j, 0), format_n, driver_name(driver_a));
            break;
        case 0x11:
            LoadStringA(app_instance, 0x276f, (int)text_buffer, 0xff);
            format_a = (int)text_buffer;
            sprintf(strchr((int)text_j, 0), format_a);
            break;
        default:
            switch (the_kind) {
            case 0xf:
                the_component = 4;
                break;
            case 9:
                the_component = 2;
                break;
            case 7:
                the_component = 0;
                break;
            case 5:
                the_component = 3;
                break;
            case 8:
                the_component = 7;
                break;
            case 4:
                for (the_component = 0; the_component < 0x13; the_component++) {
                    if (part_can_be_changed(team_2, seat_3, the_component) != 0 && *(short *)(DAT_006b47ae + (team_2 + 0) * 0x1b0 + seat_3 * 0x90 + the_component * 2) == 0) {
                        break;
                    }
                }
                break;
            }
            LoadStringA(app_instance, 0x26dd, (int)text_buffer, 0xff);
            format_2 = (int)text_buffer;
            sprintf(strchr((int)text_j, 0), format_2, *(int *)(component_names + the_component * 4));
            break;
        }
    }
    load_backdrop((int)other_name, 0x34);
    text_colour = 0xb;
    draw_text((int)text_j, 0xb4, 0xd9, 0);
}
