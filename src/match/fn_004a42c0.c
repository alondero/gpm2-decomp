// MATCH: exact
// Oracle function at virtual address 0x004a42c0.

#include "track.h"

extern int network_player;
extern int network_mode;
extern char last_grand_prix[];
extern char advice_number;
extern char flag_picture[];
extern int page_choice_1;
extern int page_choice_2;
extern char season_tracks[];
extern short race_index;
extern char DAT_006ac440[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_00718ab4[];
extern char DAT_00718ad4[];
extern char DAT_00718ae4[];
extern char DAT_00718af4[];
extern char DAT_00718afc[];
extern char DAT_00718b04[];
extern char DAT_00718b14[];
extern char DAT_00718b1c[];
extern char country_names[];
extern int load_file_block(int, int, int, short);
extern int draw_text();
extern int draw_panel_text();
extern int draw_picture();
extern int draw_page_background();
extern int draw_two_colour_text();
extern int draw_race_phases();
extern int draw_text_file();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();
extern int strncmp();

void draw_race_announcement_page(void)
{
    int text_h;
    int local_7;
    int text_8;
    int text_g;
    int text_7;
    int text_f;
    int text_6;
    int text_e;
    int text_5;
    int text_d;
    int text_4;
    int text_c;
    int text_3;
    int text_b;
    int the_text;
    int text_2;
    int text_a;
    int text_17;
    int text;
    int this_text;
    int c;
    int r;
    int b;
    int x_2;
    char text_9[100];

    c = 0;
    load_file_block((int)DAT_00718ab4, (int)flag_picture, 0x800, current_track.country);
    draw_page_background(0x31);
    draw_picture(0, 0x140, 0x41, 0x40, 0x20, (int)flag_picture);
    text_colour = 0xb;
    if (page_choice_1 == 0) {
        LoadStringA(app_instance, 0x1c0f, (int)text_buffer, 0xff);
        this_text = (int)text_buffer;
        draw_text(this_text, 0x24, 0x3f, 4);
    }
    else {
        if (page_choice_1 == 1) {
            text_colour = 0xdc;
            LoadStringA(app_instance, 0x1c10, (int)text_buffer, 0xff);
            text = (int)text_buffer;
            draw_text(text, 0x24, 0x3f, 4);
            LoadStringA(app_instance, 0x1c11, (int)text_buffer, 0xff);
            text_17 = (int)text_buffer;
            draw_text(text_17, 0x24, 0xcb, 6);
            sprintf((int)text_9, "cirkit%d.txt", *(short *)(season_tracks + race_index * 2));
            advice_number = 0;
            draw_text_file((int)text_9, 0x24, 0xe3, 0, 0xdc);
        }
        else {
            if (page_choice_1 == 2) {
                text_colour = 0xdc;
                LoadStringA(app_instance, 0x23aa, (int)text_buffer, 0xff);
                text_a = (int)text_buffer;
                draw_text(text_a, 0x24, 0x3f, 6);
                LoadStringA(app_instance, 0x1c11, (int)text_buffer, 0xff);
                text_2 = (int)text_buffer;
                draw_text(text_2, 0x24, 0xcb, 6);
                sprintf((int)text_9, (int)DAT_00718ad4, page_choice_2);
                advice_number = 0;
                draw_text_file((int)text_9, 0x24, 0xe3, 0, 0xdc);
            }
        }
    }
    text_colour = 0xb;
    r = 0x56;
    LoadStringA(app_instance, 0x1c12, (int)text_buffer, 0xff);
    the_text = (int)text_buffer;
    draw_two_colour_text(the_text, (int)DAT_006ac440, 0xdc, 0xb, 0x24, r, 0);
    strcpy((int)last_grand_prix, (int)DAT_006ac440);
    r += 0x12;
    LoadStringA(app_instance, 0x1c13, (int)text_buffer, 0xff);
    text_b = (int)text_buffer;
    draw_two_colour_text(text_b, *(int *)(country_names + current_track.country * 4), 0xdc, 0xb, 0x24, r, 0);
    r += 0x12;
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    text_3 = (int)text_buffer;
    if (strncmp((int)(current_track.qualifying_record_driver), text_3, 0xa) != 0 && current_track.qualifying_record_minutes != 0x270f) {
        sprintf((int)text_9, (int)DAT_00718ae4, current_track.qualifying_record_minutes, current_track.qualifying_record_seconds, current_track.qualifying_record_fraction);
    }
    else {
        sprintf((int)text_9, (int)DAT_00718af4);
    }
    LoadStringA(app_instance, 0x3b00, (int)text_buffer, 0xff);
    text_c = (int)text_buffer;
    b = draw_two_colour_text(text_c, (int)text_9, 0xdc, 0xb, 0x24, r, 0) + 2;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c16, (int)text_buffer, 0xff);
    text_4 = (int)text_buffer;
    x_2 = draw_text(text_4, b, r, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    text_d = (int)text_buffer;
    if (strncmp((int)(current_track.qualifying_record_driver), text_d, 0xa) != 0) {
        draw_text((int)(current_track.qualifying_record_driver), x_2, r, 0);
    }
    else {
        draw_text((int)DAT_00718afc, x_2, r, 0);
    }
    r += 0x12;
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    text_5 = (int)text_buffer;
    if (strncmp((int)(current_track.lap_record_driver), text_5, 0xa) != 0 && current_track.qualifying_record_minutes != 0x270f) {
        sprintf((int)text_9, (int)DAT_00718b04, current_track.lap_record_minutes, current_track.lap_record_seconds, current_track.lap_record_fraction);
    }
    else {
        sprintf((int)text_9, (int)DAT_00718b14);
    }
    LoadStringA(app_instance, 0x1c15, (int)text_buffer, 0xff);
    text_e = (int)text_buffer;
    b = draw_two_colour_text(text_e, (int)text_9, 0xdc, 0xb, 0x24, r, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c16, (int)text_buffer, 0xff);
    text_6 = (int)text_buffer;
    x_2 = draw_text(text_6, b, r, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    text_f = (int)text_buffer;
    if (strncmp((int)(current_track.lap_record_driver), text_f, 0xa) != 0) {
        draw_text((int)(current_track.lap_record_driver), x_2, r, 0);
    }
    else {
        draw_text((int)DAT_00718b1c, x_2, r, 0);
    }
    r += 0x12;
    LoadStringA(app_instance, 0x1c17, (int)text_buffer, 0xff);
    text_7 = (int)text_buffer;
    draw_two_colour_text(text_7, (int)(current_track.last_winner), 0xdc, 0xb, 0x24, r, 0);
    r += 0x12;
    LoadStringA(app_instance, 0x1c18, (int)text_buffer, 0xff);
    text_g = (int)text_buffer;
    draw_two_colour_text(text_g, (int)(current_track.last_winning_team), 0xdc, 0xb, 0x24, r, 0);
    if (network_mode != 0 && network_player != 0 && page_choice_1 == 0) {
        draw_race_phases(0);
    }
    else {
        if (page_choice_1 == 0) {
            LoadStringA(app_instance, 0x1c19, (int)text_buffer, 0xff);
            text_8 = (int)text_buffer;
            draw_text(text_8, 0x24, 0xcb, 6);
            for (; c < 5; c++) {
                if (c >= 3) {
                    local_7 = (c - 3) * 0x30 + 0xdc;
                }
                else {
                    local_7 = c * 0x30 + 0xdc;
                }
                LoadStringA(app_instance, c + 0x262, (int)text_buffer, 0xff);
                text_h = (int)text_buffer;
                draw_panel_text(text_h, ((c < 3) - 1 & 0xaf) + 0x23, local_7 + 8, 0, 0xdc);
            }
        }
    }
}
