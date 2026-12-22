// MATCH: exact
// Oracle function at virtual address 0x00517340.

#include "car.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern char DAT_005181a0[];
extern char DAT_0054df40[];
extern int DAT_00647488;
extern unsigned char tv_report;
extern char tv_event_kind[];
extern char tv_event_car[];
extern char tv_event_other_car[];
extern int window_dc;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int memory_dc;
extern char DAT_0071bfec[];
extern char DAT_0071c08c[];
extern int draw_centred_text();
extern int driver_name();
extern int fill_area();
extern int play_commentary();
extern int play_movie();
extern int tv_events_waiting();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
extern int sprintf();
extern int strcmp();
extern int strcpy();

int FUN_00517340(void)
{
    int format_b;
    int format_2;
    int this_format;
    int format_8;
    int format_7;
    int format_6;
    int format;
    char this_text[300];
    int car_4;
    int team_2;
    int other_car_8;
    int b;
    int this_other_team;
    char text_9[200];
    int local_8;

    team_2 = -1;
    this_other_team = -1;
    local_8 = 0;
    do {
        local_8 = 0;
        tv_report = *(char *)(tv_event_kind + (DAT_00647488 << 4));
        car_4 = *(int *)(tv_event_car + (DAT_00647488 << 4));
        other_car_8 = *(int *)(tv_event_other_car + (DAT_00647488 << 4));
        for (b = 0; (DAT_00647488 + 0) > b; b++) {
            if (*(int *)(tv_event_kind + (b << 4)) == tv_report && *(int *)(tv_event_car + (b << 4)) == car_4 && *(int *)(tv_event_other_car + (b << 4)) == other_car_8) {
                local_8 = 1;
            }
        }
        if (local_8 != 0) {
            DAT_00647488++;
            if (tv_events_waiting() <= DAT_00647488) {
                return 0;
            }
        }
    } while (local_8 == 1);
    if (other_car_8 != -1) {
        this_other_team = cars[other_car_8].team;
    }
    if (car_4 != -1) {
        team_2 = cars[car_4].team;
    }
    if (tv_events_waiting() <= DAT_00647488) {
        return 0;
    }
    if (tv_report == 3) {
        tv_report = 1;
    }
    switch (tv_report) {
    case 1:
    case 3:
        sprintf((int)text_9, "flis\\%c%cpal.fli", teams[team_2].livery + 0x41, teams[this_other_team].livery + 0x41);
        break;
    case 0xa:
        sprintf((int)text_9, (int)DAT_0071bfec, teams[team_2].livery + 0x41, teams[this_other_team].livery + 0x41);
        break;
    case 7:
        sprintf((int)text_9, "flis\\pits%cpal.fli", teams[team_2].livery + 0x41);
        break;
    case 8:
        sprintf((int)text_9, "flis\\tens%cpal.fli", teams[team_2].livery + 0x41);
        break;
    case 9:
        sprintf((int)text_9, "flis\\cheq%cpal.fli", teams[team_2].livery + 0x41);
        break;
    case 2:
        sprintf((int)text_9, "flis\\spin%cpal.fli", teams[team_2].livery + 0x41);
        break;
    case 4:
        sprintf((int)text_9, "flis\\engb%cpal.fli", teams[team_2].livery + 0x41);
        break;
    case 6:
        sprintf((int)text_9, "flis\\crsh%cpal.fli", teams[team_2].livery + 0x41);
        break;
    case 5:
        sprintf((int)text_9, "flis\\tyre%cpal.fli", teams[team_2].livery + 0x41);
        break;
    }
    if (strcmp((int)text_9, (int)DAT_0054df40) == 0) {
        return 0;
    }
    if (play_movie((int)text_9, (int)DAT_0071c08c, 0xa, 0x9b, 0x53, 0, (int)DAT_005181a0) == 0) {
        return 0;
    }
    else {
        strcpy((int)DAT_0054df40, (int)text_9);
        switch (tv_report) {
        case 6:
            LoadStringA(app_instance, 0x2420, (int)text_buffer, 0xff);
            format = (int)text_buffer;
            sprintf((int)this_text, format, driver_name(cars[car_4].driver), driver_name(cars[other_car_8].driver));
            break;
        case 1:
            LoadStringA(app_instance, 0x241e, (int)text_buffer, 0xff);
            format_6 = (int)text_buffer;
            sprintf((int)this_text, format_6, driver_name(cars[other_car_8].driver));
            break;
        case 0xa:
            LoadStringA(app_instance, 0x2424, (int)text_buffer, 0xff);
            format_7 = (int)text_buffer;
            sprintf((int)this_text, format_7, driver_name(cars[car_4].driver));
            break;
        case 7:
            LoadStringA(app_instance, 0x2421, (int)text_buffer, 0xff);
            format_8 = (int)text_buffer;
            sprintf((int)this_text, format_8, driver_name(cars[car_4].driver));
            break;
        case 8:
            LoadStringA(app_instance, 0x2422, (int)text_buffer, 0xff);
            this_format = (int)text_buffer;
            sprintf((int)this_text, this_format, driver_name(cars[car_4].driver));
            break;
        case 9:
            LoadStringA(app_instance, 0x2423, (int)text_buffer, 0xff);
            format_2 = (int)text_buffer;
            sprintf((int)this_text, format_2, driver_name(cars[car_4].driver));
            break;
        default:
            LoadStringA(app_instance, 0x241f, (int)text_buffer, 0xff);
            format_b = (int)text_buffer;
            sprintf((int)this_text, format_b, driver_name(cars[car_4].driver));
            break;
        }
        text_colour = 0xb;
        fill_area(0x9e, 0x15e, 0x13b, 0x10, 0xe);
        draw_centred_text((int)this_text, 0x140, 0x160, 0);
        WinGBitBlt(window_dc, 0x7d, 0x15e, 0x17f, 0x14, memory_dc, 0x7d, 0x15e);
        switch (tv_report) {
        case 6:
            play_commentary(0x3c, 1, 1, (char)drivers[cars[car_4].driver].id, (char)drivers[cars[other_car_8].driver].id, 0, 0);
            break;
        case 1:
            play_commentary(0x37, 1, 1, (char)drivers[cars[other_car_8].driver].id, 0, 0, 0);
            break;
        case 0xa:
            play_commentary(0x38, 1, 1, (char)drivers[cars[car_4].driver].id, 0, 0, 0);
            break;
        case 7:
            play_commentary(0x34, 1, 1, (char)drivers[cars[car_4].driver].id, teams[cars[car_4].team].name, 0, 0);
            break;
        case 8:
            play_commentary(0x35, 1, 1, (char)drivers[cars[car_4].driver].id, teams[cars[car_4].team].name, 0, 0);
            break;
        case 9:
            play_commentary(0x36, 1, 1, (char)drivers[cars[car_4].driver].id, 0, 0, 0);
            break;
        case 4:
            play_commentary(0x3a, 1, 1, (char)drivers[cars[car_4].driver].id, 0, 0, 0);
            break;
        case 5:
            play_commentary(0x3b, 1, 1, (char)drivers[cars[car_4].driver].id, 0, 0, 0);
            break;
        default:
            play_commentary(0x39, 1, 1, (char)drivers[cars[car_4].driver].id, 0, 0, 0);
            break;
        }
    }
    DAT_00647488++;
    return 1;
}
