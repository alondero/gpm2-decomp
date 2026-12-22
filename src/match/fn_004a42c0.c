// MATCH: exact
// Oracle function at virtual address 0x004a42c0.

#include "track.h"

extern int network_player;
extern int network_mode;
extern char DAT_005b0af0[];
extern char DAT_005c80fa;
extern char DAT_0066d410[];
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
extern int FUN_004a4260();
extern int FUN_004a4af0();
extern int FUN_004e0fa0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();
extern int strncmp();

void draw_race_announcement_page(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int local_c0;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int text_8;
        int text_9;
        int text_10;
        int text_11;
        int text_12;
        int text_13;
        int text_14;
        int text_15;
        int text_16;
        int text_17;
        int text_18;
        int text_19;
        int i;
        int y;
        int x;
        int x_2;
        char text_20[100];
    } _f;
#pragma pack(pop)

    _f.i = 0;
    load_file_block((int)DAT_00718ab4, (int)DAT_0066d410, 0x800, current_track.country);
    draw_page_background(0x31);
    draw_picture(0, 0x140, 0x41, 0x40, 0x20, (int)DAT_0066d410);
    text_colour = 0xb;
    if (page_choice_1 == 0) {
        LoadStringA(app_instance, 0x1c0f, (int)text_buffer, 0xff);
        _f.text_19 = (int)text_buffer;
        draw_text(_f.text_19, 0x24, 0x3f, 4);
    }
    else {
        if (page_choice_1 == 1) {
            text_colour = 0xdc;
            LoadStringA(app_instance, 0x1c10, (int)text_buffer, 0xff);
            _f.text_18 = (int)text_buffer;
            draw_text(_f.text_18, 0x24, 0x3f, 4);
            LoadStringA(app_instance, 0x1c11, (int)text_buffer, 0xff);
            _f.text_17 = (int)text_buffer;
            draw_text(_f.text_17, 0x24, 0xcb, 6);
            sprintf((int)_f.text_20, "cirkit%d.txt", *(short *)(season_tracks + race_index * 2));
            DAT_005c80fa = 0;
            FUN_004e0fa0((int)_f.text_20, 0x24, 0xe3, 0, 0xdc);
        }
        else {
            if (page_choice_1 == 2) {
                text_colour = 0xdc;
                LoadStringA(app_instance, 0x23aa, (int)text_buffer, 0xff);
                _f.text_16 = (int)text_buffer;
                draw_text(_f.text_16, 0x24, 0x3f, 6);
                LoadStringA(app_instance, 0x1c11, (int)text_buffer, 0xff);
                _f.text_15 = (int)text_buffer;
                draw_text(_f.text_15, 0x24, 0xcb, 6);
                sprintf((int)_f.text_20, (int)DAT_00718ad4, page_choice_2);
                DAT_005c80fa = 0;
                FUN_004e0fa0((int)_f.text_20, 0x24, 0xe3, 0, 0xdc);
            }
        }
    }
    text_colour = 0xb;
    _f.y = 0x56;
    LoadStringA(app_instance, 0x1c12, (int)text_buffer, 0xff);
    _f.text_14 = (int)text_buffer;
    FUN_004a4260(_f.text_14, (int)DAT_006ac440, 0xdc, 0xb, 0x24, _f.y, 0);
    strcpy((int)DAT_005b0af0, (int)DAT_006ac440);
    _f.y += 0x12;
    LoadStringA(app_instance, 0x1c13, (int)text_buffer, 0xff);
    _f.text_13 = (int)text_buffer;
    FUN_004a4260(_f.text_13, *(int *)(country_names + current_track.country * 4), 0xdc, 0xb, 0x24, _f.y, 0);
    _f.y += 0x12;
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    _f.text_12 = (int)text_buffer;
    if (strncmp((int)(current_track.qualifying_record_driver), _f.text_12, 0xa) != 0 && current_track.qualifying_record_minutes != 0x270f) {
        sprintf((int)_f.text_20, (int)DAT_00718ae4, current_track.qualifying_record_minutes, current_track.qualifying_record_seconds, current_track.qualifying_record_fraction);
    }
    else {
        sprintf((int)_f.text_20, (int)DAT_00718af4);
    }
    LoadStringA(app_instance, 0x3b00, (int)text_buffer, 0xff);
    _f.text_11 = (int)text_buffer;
    _f.x = FUN_004a4260(_f.text_11, (int)_f.text_20, 0xdc, 0xb, 0x24, _f.y, 0) + 2;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c16, (int)text_buffer, 0xff);
    _f.text_10 = (int)text_buffer;
    _f.x_2 = draw_text(_f.text_10, _f.x, _f.y, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    _f.text_9 = (int)text_buffer;
    if (strncmp((int)(current_track.qualifying_record_driver), _f.text_9, 0xa) != 0) {
        draw_text((int)(current_track.qualifying_record_driver), _f.x_2, _f.y, 0);
    }
    else {
        draw_text((int)DAT_00718afc, _f.x_2, _f.y, 0);
    }
    _f.y += 0x12;
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    _f.text_8 = (int)text_buffer;
    if (strncmp((int)(current_track.lap_record_driver), _f.text_8, 0xa) != 0 && current_track.qualifying_record_minutes != 0x270f) {
        sprintf((int)_f.text_20, (int)DAT_00718b04, current_track.lap_record_minutes, current_track.lap_record_seconds, current_track.lap_record_fraction);
    }
    else {
        sprintf((int)_f.text_20, (int)DAT_00718b14);
    }
    LoadStringA(app_instance, 0x1c15, (int)text_buffer, 0xff);
    _f.text_7 = (int)text_buffer;
    _f.x = FUN_004a4260(_f.text_7, (int)_f.text_20, 0xdc, 0xb, 0x24, _f.y, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c16, (int)text_buffer, 0xff);
    _f.text_6 = (int)text_buffer;
    _f.x_2 = draw_text(_f.text_6, _f.x, _f.y, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    _f.text_5 = (int)text_buffer;
    if (strncmp((int)(current_track.lap_record_driver), _f.text_5, 0xa) != 0) {
        draw_text((int)(current_track.lap_record_driver), _f.x_2, _f.y, 0);
    }
    else {
        draw_text((int)DAT_00718b1c, _f.x_2, _f.y, 0);
    }
    _f.y += 0x12;
    LoadStringA(app_instance, 0x1c17, (int)text_buffer, 0xff);
    _f.text_4 = (int)text_buffer;
    FUN_004a4260(_f.text_4, (int)(current_track.last_winner), 0xdc, 0xb, 0x24, _f.y, 0);
    _f.y += 0x12;
    LoadStringA(app_instance, 0x1c18, (int)text_buffer, 0xff);
    _f.text_3 = (int)text_buffer;
    FUN_004a4260(_f.text_3, (int)(current_track.last_winning_team), 0xdc, 0xb, 0x24, _f.y, 0);
    if (network_mode != 0 && network_player != 0 && page_choice_1 == 0) {
        FUN_004a4af0(0);
    }
    else {
        if (page_choice_1 == 0) {
            LoadStringA(app_instance, 0x1c19, (int)text_buffer, 0xff);
            _f.text_2 = (int)text_buffer;
            draw_text(_f.text_2, 0x24, 0xcb, 6);
            for (; _f.i < 5; _f.i++) {
                if (_f.i >= 3) {
                    _f.local_c0 = (_f.i - 3) * 0x30 + 0xdc;
                }
                else {
                    _f.local_c0 = _f.i * 0x30 + 0xdc;
                }
                LoadStringA(app_instance, _f.i + 0x262, (int)text_buffer, 0xff);
                _f.text = (int)text_buffer;
                draw_panel_text(_f.text, ((_f.i < 3) - 1 & 0xaf) + 0x23, _f.local_c0 + 8, 0, 0xdc);
            }
        }
    }
}
