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
    int point;
    int pixel;
    int speed_zone;
    struct {
        int colour;
        int count;
        int count_2;
        int colours_stored;
        unsigned char zone_shades[5];
        char pad_1[3];
        int last_zone;
    } packet_a;

    point = 0;
    packet_a.count = 0;
    packet_a.zone_shades[0] = 0xb4;
    packet_a.zone_shades[1] = 0xb8;
    packet_a.zone_shades[2] = 0xbb;
    packet_a.zone_shades[3] = 0xbf;
    packet_a.zone_shades[4] = 0xc2;
    if (page_background != 0x12) {
        load_track_picture(show);
        packet_a.last_zone = 0;
        packet_a.count_2 = packet_a.last_zone;
        packet_a.colours_stored = packet_a.count_2;
        packet_a.colour = packet_a.zone_shades[0];
        memset((int)zone_colours, packet_a.colour, 0x12c);
        memset((int)track_map_pixels, 0, 0x9c40);
        for (point = 2; track_points > point; point += 2) {
            pixel = *(unsigned char *)(*(short *)(track_path_y + point * 2) * 0x280 + *(short *)(track_path + point * 2) + track_picture);
            if (pixel >= 0x69 && pixel <= 0x6d) {
                pixel -= 0x69;
                packet_a.colour = packet_a.zone_shades[pixel];
            }
            else {
                if (pixel == 0x70) {
                    *(int *)(track_map_pixels + packet_a.colours_stored * 4) = 0x70;
                }
                else {
                    *(int *)(track_map_pixels + packet_a.colours_stored * 4) = 0;
                }
            }
            packet_a.count_2++;
            if (start_line_width <= packet_a.count_2) {
                packet_a.count_2 = 0;
                speed_zone = (course.points[point >> 1].speed - 0x7d0) / 0x1388;
                speed_zone = (speed_zone < 4 ? speed_zone : 4) > 0 ? (speed_zone < 4 ? speed_zone : 4) : 0;
                *(char *)(zone_colours + packet_a.count) = (char)packet_a.zone_shades[speed_zone];
                packet_a.count++;
            }
            speed_zone = (course.points[point >> 1].speed - 0x7d0) / 0x1388;
            speed_zone = (speed_zone < 4 ? speed_zone : 4) > 0 ? (speed_zone < 4 ? speed_zone : 4) : 0;
            if (packet_a.last_zone != speed_zone) {
                *(int *)(track_map_pixels + packet_a.colours_stored * 4) = speed_zone;
                packet_a.last_zone = speed_zone;
            }
            packet_a.colours_stored += 2;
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
