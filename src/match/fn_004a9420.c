// MATCH: exact
// Oracle function at virtual address 0x004a9420.

#include "result.h"
#include "control.h"
#include "car.h"
#include "team.h"

extern char weather_now;
extern unsigned char session_type;
extern char shown_grid_slots[];
extern char team_names[];
extern short qualifying_count;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int icon_bar_pictures;
extern int draw_text();
extern int text_width();
extern int driver_name();
extern int draw_picture();
extern int mark_qualifiers();
extern int draw_qualifying_times_page();
extern int slowest_allowed_time();
extern int time_is_longer();
extern int car_is_running();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcpy();
struct block_26 { char bytes[26]; };

void draw_session_times_page(void)
{
    int text_8;
    int format_b;
    int format_2;
    int local_3;
    int local_2;
    int local_1;
    char this_result[28];
    int grid_slot_4;
    int y;
    int x;
    char local_200[8];
    struct {
        short other_minutes;
        short other_seconds;
    } the_record;
    short this_other_fraction;
    char unused_14[20];
    char local_9[208];
    int local_8;
    char text_9[252];
    int car_2;
    int this_count;
    int local_12;

    grid_slot_4 = 0;
    local_8 = (int)local_9;
    local_12 = 1;
    mark_qualifiers();
    if (qualifying_count != 0) {
        *(struct block_26 *)local_200 = *(struct block_26 *)(slowest_allowed_time((int)this_result));
    }
    page_controls[1].value = 0;
    draw_qualifying_times_page();
    for (grid_slot_4 = 0; grid_slot_4 < 0x1a; grid_slot_4++) {
        for (car_2 = 0; car_2 < 0x27; car_2++) {
            *(int *)(shown_grid_slots + car_2 * 4) = 0;
        }
    }
    this_count = 0;
    for (grid_slot_4 = 0; grid_slot_4 < 0x1a; grid_slot_4++) {
        if (this_count >= 0xd) {
            x = 0x144;
        }
        else {
            x = 7;
        }
        if (this_count >= 0xd) {
            local_1 = this_count - 0xd << 4;
        }
        else {
            local_1 = this_count << 4;
        }
        y = local_1 + 0x98;
        for (car_2 = 0; car_2 < 0x27; car_2++) {
            if (cars[car_2].grid_slot == grid_slot_4 && *(int *)(shown_grid_slots + car_2 * 4) == 0) {
                if (cars[car_2].status == 2 || cars[car_2].status == 0x16) {
                    local_2 = 1;
                }
                else {
                    local_2 = 0;
                }
                if (local_2 != 0) {
                    *(int *)(shown_grid_slots + car_2 * 4) = 1;
                    break;
                }
            }
        }
        if (car_2 >= 0x27) {
            for (car_2 = 0; car_2 < 0x27; car_2++) {
                if (*(int *)(shown_grid_slots + car_2 * 4) == 0 && car_is_running(car_2) != 0 && cars[car_2].status < 8) {
                    *(int *)(shown_grid_slots + car_2 * 4) = 1;
                    break;
                }
            }
        }
        if (car_2 < 0x27) {
            if (this_count >= 0xd) {
                x = 0x144;
            }
            else {
                x = 7;
            }
            if (this_count >= 0xd) {
                local_3 = this_count - 0xd << 4;
            }
            else {
                local_3 = this_count << 4;
            }
            y = local_3 + 0x98;
            text_colour = 0xb;
            if (cars[car_2].qualifying_minutes != 0x270f) {
                if (time_is_longer(0, qualifying_times[grid_slot_4].minutes, qualifying_times[grid_slot_4].seconds, qualifying_times[grid_slot_4].fraction, 0, the_record.other_minutes, the_record.other_seconds, this_other_fraction) != 0) {
                    qualifying_times[grid_slot_4].qualified = 2;
                    text_colour = 0x64;
                }
                else {
                    qualifying_times[grid_slot_4].qualified = 1;
                }
            }
            if (text_colour == 0xb) {
                if (teams[cars[car_2].team].control == 1) {
                    text_colour = 0xdc;
                }
                else {
                    text_colour = 0xb;
                }
            }
            if (cars[car_2].qualifying_minutes != 0x270f) {
                sprintf((int)text_9, "%.2d.", grid_slot_4 + 1);
            }
            else {
                strcpy((int)text_9, "--");
            }
            draw_text((int)text_9, x, y, 0);
            draw_text(driver_name(cars[car_2].driver), x + 0x16, y, 0);
            draw_text((int)(team_names + teams[cars[car_2].team].name * 0x14), x + 0x8a, y, 0);
            if (cars[car_2].qualifying_minutes == 0x270f) {
                if (cars[car_2].best_lap_is_new == 1) {
                    LoadStringA(app_instance, 0x1c87, (int)text_buffer, 0xff);
                    format_2 = (int)text_buffer;
                    sprintf((int)text_9, format_2);
                }
                else {
                    strcpy((int)text_9, "--------");
                }
            }
            else {
                sprintf((int)text_9, "%.2d:%.2d.%.3d", qualifying_times[grid_slot_4].minutes, qualifying_times[grid_slot_4].seconds, qualifying_times[grid_slot_4].fraction);
                if (text_colour == 0x64) {
                    page_controls[1].value = 1;
                }
            }
            draw_text((int)text_9, x + 0xe0, y, 0);
            if (session_type == 5) {
                if (cars[car_2].qualifying_minutes != 0x270f) {
                    if (cars[car_2].best_lap_number < 1 || cars[car_2].best_lap_number > 0xb) {
                        cars[car_2].best_lap_number = rand() * 2 / 0x7fff + 3;
                    }
                    sprintf((int)text_9, "%d", cars[car_2].best_lap_number);
                    *(char *)(local_8 + 2) = cars[car_2].best_lap_number;
                }
                else {
                    sprintf((int)text_9, "--");
                }
                draw_text((int)text_9, x + 0x128 - text_width((int)text_9, 0), y, 0);
            }
            this_count++;
            local_8 += 8;
            local_12++;
        }
    }
    if (qualifying_count != 0) {
        LoadStringA(app_instance, 0x2670, (int)text_buffer, 0xff);
        format_b = (int)text_buffer;
        sprintf((int)text_9, format_b, the_record.other_minutes, the_record.other_seconds, this_other_fraction);
        text_colour = 0xdc;
        draw_text((int)text_9, 8, 0x178, 0);
    }
    text_colour = 0xdc;
    draw_picture(weather_now + 0x4e, 0x140, 0x176, 0x14, 0x14, icon_bar_pictures);
    LoadStringA(app_instance, weather_now + 0x267b, (int)text_buffer, 0xff);
    text_8 = (int)text_buffer;
    draw_text(text_8, 0x159, 0x178, 0);
}
