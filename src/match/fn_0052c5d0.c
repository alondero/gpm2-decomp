// MATCH: exact
// Oracle function at virtual address 0x0052c5d0.

#include "control.h"
#include "car.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern char draw_two_cars_page[];
extern short focus_car;
extern char DAT_00662c80[];
extern short cars_finished;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char shown_cars[];
extern short two_cars_view_on;
extern short two_cars_first_place;
extern char two_cars_row_cars[];
extern char slider_pictures[];
extern int page_draw;
extern char team_names[];
extern char text_buffer[];
extern char text_colour;
extern char ui_mode;
extern int app_instance;
struct block_12 { char bytes[12]; };
extern int draw_number();
extern int draw_text();
extern int text_width();
extern int driver_name();
extern int draw_picture();
extern int show_area();
extern int find_control();
extern int draw_bar();
extern int restore_area();
extern int car_in_place();
extern int car_is_running();
extern int last_name();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_two_cars_panel(int mask, int now)
{
    int format_2;
    int text_8;
    int text_7;
    int text_f;
    int text_6;
    int local_5;
    int text_5;
    int local_4;
    int local_3;
    int this_car;
    int local_28;
    int j;
    int local_2;
    int this_other_car;
    char the_text[12];
    int y;
    int i;
    int local_1;
    int top_9;
    struct {
        char local_70[2];
        short local_6e;
    } record_a;
    struct {
        short local_6c;
        short local_6a;
    } the_record;
    short local_17;
    int other_car;
    int local_16;
    struct {
        char local_5c[2];
        short local_5a;
    } record_l;
    struct {
        short local_58;
        short local_56;
    } record_k;
    short local_15;
    int driver_4;
    char this_text[52];
    int x_c;
    int x_3;
    int x_2;
    int x_a;
    int local_8;
    int local_12;

    x_c = 0xf;
    x_3 = 0x23;
    x_2 = 0x69;
    x_a = 0xa2;
    local_8 = 0xd8;
    local_3 = 1;
    if (two_cars_view_on == 0) {
    }
    else {
        if (ui_mode != 0xb || page_draw != (int)draw_two_cars_page) {
        }
        else {
            for (j = 0; j < 2; j++) {
                this_car = *(short *)(shown_cars + j * 2);
                if (this_car != -1) {
                    focus_car = this_car;
                    if (focus_car >= 0 && car_is_running(focus_car) != 0) {
                        local_3 = 1;
                    }
                    else {
                        local_3 = 0;
                    }
                    if ((mask & 1) != 0) {
                        local_1 = find_control(0x3c);
                        y = 0x148;
                        i = (j == 0 ? 0xfc : 0x1c2) - 1;
                        restore_area(i - 2, y, 0xb4, 0x19);
                        top_9 = page_controls[local_1].bottom - page_controls[local_1].top;
                        if (local_3 != 0) {
                            draw_picture(0, cars[this_car].pace + i, y, 5, 0x15, (int)slider_pictures);
                            draw_picture(0, cars[this_car].fuel_mix + i + 0x3c, y, 5, 0x15, (int)slider_pictures);
                            draw_picture(0, cars[this_car].tyre_use + i + 0x78, y, 5, 0x15, (int)slider_pictures);
                        }
                        if (now != 0) {
                            show_area(i - 2, y, 0xb4, 0x19);
                        }
                    }
                    y = 0x130;
                    if (j == 0) {
                        i = 0xfc;
                    }
                    else {
                        i = 0x1c2;
                    }
                    text_colour = 0xb;
                    if ((mask & 4) != 0) {
                        driver_4 = cars[focus_car].lap_target > 1 ? cars[focus_car].lap_target : 1;
                        local_1 = cars[focus_car].lap < driver_4 ? cars[focus_car].lap : driver_4;
                        sprintf((int)this_text, "%d/%d", local_1, cars[focus_car].lap_target);
                        restore_area(i, y, 0x35, 0x11);
                        if (local_3 != 0) {
                            draw_bar(i + 0x15, y, 0x20, 0x11, local_1, cars[focus_car].lap_target, 0x1c);
                            draw_text((int)this_text, i + 0x32 - text_width((int)this_text, 0), y + 3, 0);
                        }
                        if (now != 0) {
                            show_area(i, y, 0x35, 0x12);
                        }
                    }
                    i += 0x3c;
                    if ((mask & 0x10) != 0) {
                        if (cars[focus_car].fuel_laps > cars[focus_car].fuel_capacity) {
                            cars[focus_car].fuel_laps = cars[focus_car].fuel_capacity;
                        }
                        local_1 = (cars[focus_car].fuel_laps < 0x64 ? cars[focus_car].fuel_laps : 0x64) > 0 ? (cars[focus_car].fuel_laps < 0x64 ? cars[focus_car].fuel_laps : 0x64) : 0;
                        sprintf((int)this_text, "%d", local_1);
                        restore_area(i, y, 0x35, 0x11);
                        if (local_3 != 0) {
                            draw_bar(i + 0x16, y, 0x1d, 0x11, local_1, cars[focus_car].fuel_capacity, 0x1c);
                            draw_text((int)this_text, i + 0x32 - text_width((int)this_text, 0), y + 3, 0);
                        }
                        if (now != 0) {
                            show_area(i, y, 0x35, 0x12);
                        }
                    }
                    i += 0x3c;
                    if ((mask & 8) != 0) {
                        local_1 = (char)cars[focus_car].tyres[cars[focus_car].tyre_set].condition;
                        local_1 = local_1 < 0x64 ? local_1 : 0x64;
                        sprintf((int)this_text, "%d%%", local_1);
                        restore_area(i, y, 0x35, 0x11);
                        if (local_3 != 0) {
                            draw_bar(i + 0x13, y, 0x21, 0x11, local_1, 0x64, 0x1c);
                            draw_text((int)this_text, i + 0x32 - text_width((int)this_text, 0), y + 3, 0);
                        }
                        if (now != 0) {
                            show_area(i, y, 0x35, 0x12);
                        }
                    }
                    if ((mask & 0x40) != 0) {
                        y = 0x11d;
                        if (j == 0) {
                            i = 0x196;
                        }
                        else {
                            i = 0x257;
                        }
                        text_colour = 0xb;
                        restore_area(i - 2, y, 0x14, 0x10);
                        if (cars[focus_car].state == 0x8e || cars[focus_car].state == 0x82) {
                            draw_text("R", i, y, 0);
                        }
                        else {
                            if (session_type < 4 || (race_flags & 8) != 0) {
                                draw_text("--", i, y, 0);
                            }
                            else {
                                if (cars[focus_car].state == 0x87) {
                                    draw_text("F", i, y, 0);
                                }
                                else {
                                    if (cars[focus_car].state == 0x84 || cars[focus_car].state == 0x85 || cars[focus_car].state == 0x86) {
                                        draw_text("P", i, y, 0);
                                    }
                                    else {
                                        local_1 = cars[focus_car].position + cars_finished;
                                        if (local_1 < 9) {
                                            draw_number(local_1 + 1, i + 2, y, 0);
                                        }
                                        else {
                                            draw_number(local_1 + 1, i, y, 0);
                                        }
                                    }
                                }
                            }
                        }
                        if (now != 0) {
                            show_area(i - 2, y, 0x14, 0x14);
                        }
                    }
                }
            }
            if ((*(int *)((char *)&mask + 1) & 1) != 0) {
                text_colour = 0xdc;
                y = 0xf;
                for (local_1 = 0; local_1 < 5; local_1++) {
                    LoadStringA(app_instance, local_1 + 0x3ace, (int)text_buffer, 0xff);
                    text_5 = (int)text_buffer;
                    draw_text(text_5, *(int *)((char *)&x_c + local_1 * 4), y, 0);
                }
                if (now != 0) {
                    show_area(x_c, y, 0xc8, 0x10);
                }
            }
            if ((mask & 2) != 0) {
                restore_area(0xb, 0x20, 0xe6, 0x190);
                local_1 = two_cars_first_place;
                y = 0x1d;
                this_other_car = car_in_place(0);
                if (cars[this_other_car].lap != 0) {
                    *(struct block_12 *)record_a.local_70 = *(struct block_12 *)(DAT_00662c80 + this_other_car * 0x438 + (cars[this_other_car].lap - 1) * 0xc);
                }
                else {
                    local_17 = 0;
                    the_record.local_6a = local_17;
                    the_record.local_6c = the_record.local_6a;
                    record_a.local_6e = the_record.local_6c;
                }
                local_28 = 0;
                for (; local_28 < 0x1a; local_28++, local_1++, y += 0xf) {
                    other_car = car_in_place(local_1);
                    if (cars[other_car].position != local_1 || !((local_5 = cars[other_car].status == session_type || cars[other_car].status == session_type + 0x14 ? 1 : 0) != 0)) {
                        break;
                    }
                    driver_4 = cars[other_car].driver;
                    *(short *)(two_cars_row_cars + local_28 * 2) = other_car;
                    if (teams[drivers[driver_4].team].control == 1) {
                        text_colour = 0xdc;
                    }
                    else {
                        if (cars[other_car].state == 0x82) {
                            text_colour = 0x64;
                        }
                        else {
                            text_colour = 0xb;
                        }
                    }
                    draw_text(last_name(driver_name(driver_4)), x_3, y, 0);
                    draw_text((int)(team_names + teams[cars[other_car].team].name * 0x14), x_2, y, 0);
                    sprintf((int)the_text, "%d", cars[other_car].lap);
                    if (cars[other_car].state == 0x82) {
                        LoadStringA(app_instance, 0x1c00, (int)text_buffer, 0xff);
                        text_6 = (int)text_buffer;
                        draw_text(text_6, x_c, y, 0);
                        LoadStringA(app_instance, 0x1c01, (int)text_buffer, 0xff);
                        text_f = (int)text_buffer;
                        draw_text(text_f, x_a, y, 0);
                    }
                    else {
                        draw_number(local_1 + 1, x_c, y, 0);
                        if (cars[other_car].lap != 0) {
                            *(struct block_12 *)record_l.local_5c = *(struct block_12 *)(DAT_00662c80 + other_car * 0x438 + (cars[other_car].lap - 1) * 0xc);
                        }
                        else {
                            local_15 = 0;
                            record_k.local_56 = local_15;
                            record_k.local_58 = record_k.local_56;
                            record_l.local_5a = record_k.local_58;
                        }
                        if ((cars[other_car].laps_since_pit < 0 && cars[other_car].lap > 1) || cars[other_car].state == 0x8d || cars[other_car].state == 0x84 || cars[other_car].state == 0x86 || cars[other_car].state == 0x85) {
                            LoadStringA(app_instance, 0x1c01, (int)text_buffer, 0xff);
                            text_7 = (int)text_buffer;
                            strcpy((int)this_text, text_7);
                            strcpy((int)the_text, "P");
                        }
                        else {
                            if (cars[other_car].state == 0x87) {
                                sprintf((int)this_text, "%.1d.%.2d:%.2d.%.3d", cars[other_car].race_hours, cars[other_car].race_minutes, cars[other_car].race_seconds, cars[other_car].race_fraction);
                            }
                            else {
                                if (local_1 == 0) {
                                    sprintf((int)this_text, "%.1d:%.2d:%.2d.%.3d", record_a.local_6e, the_record.local_6c, the_record.local_6a, local_17);
                                }
                                else {
                                    if ((cars[this_other_car].lap) == cars[other_car].lap) {
                                        local_4 = record_l.local_5a - record_a.local_6e;
                                        local_2 = record_k.local_58 - the_record.local_6c;
                                        local_12 = record_k.local_56 - the_record.local_6a;
                                        local_16 = local_15 - local_17;
                                        while (local_16 < 0) {
                                            local_12--;
                                            local_16 += 0x3e8;
                                        }
                                        while (local_12 < 0) {
                                            local_2--;
                                            local_12 += 0x3c;
                                        }
                                        while (local_2 < 0) {
                                            local_2 += 0x3c;
                                            local_4--;
                                        }
                                        while (local_4 < 0) {
                                            local_4++;
                                        }
                                        if (local_2 > 0x32) {
                                            LoadStringA(app_instance, 0x1c01, (int)text_buffer, 0xff);
                                            text_8 = (int)text_buffer;
                                            strcpy((int)this_text, text_8);
                                            strcpy((int)the_text, "--");
                                        }
                                        else {
                                            draw_text("+", x_a - 5, y, 0);
                                            sprintf((int)this_text, "%.2d:%.2d.%.3d", local_2, local_12, local_16);
                                        }
                                    }
                                    else {
                                        LoadStringA(app_instance, 0x3adc, (int)text_buffer, 0xff);
                                        format_2 = (int)text_buffer;
                                        sprintf((int)this_text, format_2, cars[this_other_car].lap - cars[other_car].lap);
                                    }
                                }
                            }
                        }
                        draw_text((int)this_text, x_a, y, 0);
                        draw_text((int)the_text, local_8 + 4, y, 0);
                    }
                }
                if (now != 0) {
                    show_area(0xb, 0x20, 0xe8, 0x190);
                }
            }
        }
    }
}
