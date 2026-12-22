// MATCH: exact
// Oracle function at virtual address 0x00481270.

#include "course.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int network_player;
extern int network_mode;
extern char track_map_pixels[];
extern char zone_colours[];
extern short start_line_width;
extern short track_points;
extern short race_view_on;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char track_path[];
extern char track_path_y[];
extern int track_picture;
extern char team_logo[];
extern char page_background;
extern int draw_half_size_picture();
extern int load_backdrop();
extern int restore_screen();
extern int refresh_weather_button();
extern int load_track_picture();
extern int draw_race_buttons();
extern int update_race_panel();
extern int draw_cars_on_track();
extern int FUN_004a1840();
extern int send_car_places();
extern int memset();

void draw_track_map(int show)
{
    int local_28;
    int local_20;
    int local_24;
    struct {
        int local_1c;
        int count;
        int count_2;
        int local_10;
        unsigned char local_c;
        char local_b;
        char local_a;
        char local_9;
        char local_8;
        char pad_1[3];
        int local_4;
    } packet_2;

    local_28 = 0;
    packet_2.count = 0;
    packet_2.local_c = 0xb4;
    packet_2.local_b = 0xb8;
    packet_2.local_a = 0xbb;
    packet_2.local_9 = 0xbf;
    packet_2.local_8 = 0xc2;
    if (page_background != 0x12) {
        load_track_picture(show);
        packet_2.local_4 = 0;
        packet_2.count_2 = packet_2.local_4;
        packet_2.local_10 = packet_2.count_2;
        packet_2.local_1c = packet_2.local_c;
        memset((int)zone_colours, packet_2.local_1c, 0x12c);
        memset((int)track_map_pixels, 0, 0x9c40);
        for (local_28 = 2; track_points > local_28; local_28 += 2) {
            local_20 = *(unsigned char *)(*(short *)(track_path_y + local_28 * 2) * 0x280 + *(short *)(track_path + local_28 * 2) + track_picture);
            if (local_20 >= 0x69 && local_20 <= 0x6d) {
                local_20 -= 0x69;
                packet_2.local_1c = *(unsigned char *)((char *)&packet_2.local_c + local_20);
            }
            else {
                if (local_20 == 0x70) {
                    *(int *)(track_map_pixels + packet_2.local_10 * 4) = 0x70;
                }
                else {
                    *(int *)(track_map_pixels + packet_2.local_10 * 4) = 0;
                }
            }
            packet_2.count_2++;
            if (start_line_width <= packet_2.count_2) {
                packet_2.count_2 = 0;
                local_24 = (course.points[local_28 >> 1].speed - 0x7d0) / 0x1388;
                local_24 = (local_24 < 4 ? local_24 : 4) > 0 ? (local_24 < 4 ? local_24 : 4) : 0;
                *(char *)(zone_colours + packet_2.count) = *(char *)((char *)&packet_2.local_c + local_24);
                packet_2.count++;
            }
            local_24 = (course.points[local_28 >> 1].speed - 0x7d0) / 0x1388;
            local_24 = (local_24 < 4 ? local_24 : 4) > 0 ? (local_24 < 4 ? local_24 : 4) : 0;
            if (packet_2.local_4 != local_24) {
                *(int *)(track_map_pixels + packet_2.local_10 * 4) = local_24;
                packet_2.local_4 = local_24;
            }
            packet_2.local_10 += 2;
        }
    }
    else {
        restore_screen();
        if (show != 0) {
            load_backdrop("dumrace.pcx", 0x104);
        }
    }
    if (network_mode != 0 && network_player == 0 && ((session_type != 5 && race_view_on != 0) || session_type == 5)) {
        send_car_places(1, 0xfe, 0);
    }
    if (show == 0) {
    }
    else {
        FUN_004a1840();
        draw_race_buttons(0xff, 0);
        update_race_panel(0xffff, 0);
        refresh_weather_button(0);
        if ((race_flags & 8) != 0) {
            draw_half_size_picture(0, 0x52, 0x1a9, 0x20, 0x20, (int)team_logo);
        }
        if (network_mode != 0) {
            if (network_player == 0) {
                draw_cars_on_track(0, 0);
            }
            else {
                draw_cars_on_track(0, 0);
            }
        }
        else {
            draw_cars_on_track(0, 0);
        }
    }
}
