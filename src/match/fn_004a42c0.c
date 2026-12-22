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
        int local_c4;
        int local_c0;
        int local_bc;
        int local_b8;
        int local_b4;
        int local_b0;
        int local_ac;
        int local_a8;
        int local_a4;
        int local_a0;
        int local_9c;
        int local_98;
        int local_94;
        int local_90;
        int local_8c;
        int local_88;
        int local_84;
        int local_80;
        int local_7c;
        int local_78;
        int local_74;
        int local_70;
        int local_6c;
        int local_68;
        char local_64[100];
    } _f;
#pragma pack(pop)

    _f.local_74 = 0;
    load_file_block((int)DAT_00718ab4, (int)DAT_0066d410, 0x800, current_track.country);
    draw_page_background(0x31);
    draw_picture(0, 0x140, 0x41, 0x40, 0x20, (int)DAT_0066d410);
    text_colour = 0xb;
    if (page_choice_1 == 0) {
        LoadStringA(app_instance, 0x1c0f, (int)text_buffer, 0xff);
        _f.local_78 = (int)text_buffer;
        draw_text(_f.local_78, 0x24, 0x3f, 4);
    }
    else {
        if (page_choice_1 == 1) {
            text_colour = 0xdc;
            LoadStringA(app_instance, 0x1c10, (int)text_buffer, 0xff);
            _f.local_7c = (int)text_buffer;
            draw_text(_f.local_7c, 0x24, 0x3f, 4);
            LoadStringA(app_instance, 0x1c11, (int)text_buffer, 0xff);
            _f.local_80 = (int)text_buffer;
            draw_text(_f.local_80, 0x24, 0xcb, 6);
            sprintf((int)_f.local_64, "cirkit%d.txt", *(short *)(season_tracks + race_index * 2));
            DAT_005c80fa = 0;
            FUN_004e0fa0((int)_f.local_64, 0x24, 0xe3, 0, 0xdc);
        }
        else {
            if (page_choice_1 == 2) {
                text_colour = 0xdc;
                LoadStringA(app_instance, 0x23aa, (int)text_buffer, 0xff);
                _f.local_84 = (int)text_buffer;
                draw_text(_f.local_84, 0x24, 0x3f, 6);
                LoadStringA(app_instance, 0x1c11, (int)text_buffer, 0xff);
                _f.local_88 = (int)text_buffer;
                draw_text(_f.local_88, 0x24, 0xcb, 6);
                sprintf((int)_f.local_64, (int)DAT_00718ad4, page_choice_2);
                DAT_005c80fa = 0;
                FUN_004e0fa0((int)_f.local_64, 0x24, 0xe3, 0, 0xdc);
            }
        }
    }
    text_colour = 0xb;
    _f.local_70 = 0x56;
    LoadStringA(app_instance, 0x1c12, (int)text_buffer, 0xff);
    _f.local_8c = (int)text_buffer;
    FUN_004a4260(_f.local_8c, (int)DAT_006ac440, 0xdc, 0xb, 0x24, _f.local_70, 0);
    strcpy((int)DAT_005b0af0, (int)DAT_006ac440);
    _f.local_70 += 0x12;
    LoadStringA(app_instance, 0x1c13, (int)text_buffer, 0xff);
    _f.local_90 = (int)text_buffer;
    FUN_004a4260(_f.local_90, *(int *)(country_names + current_track.country * 4), 0xdc, 0xb, 0x24, _f.local_70, 0);
    _f.local_70 += 0x12;
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    _f.local_94 = (int)text_buffer;
    if (strncmp((int)(current_track.qualifying_record_driver), _f.local_94, 0xa) != 0 && current_track.qualifying_record_minutes != 0x270f) {
        sprintf((int)_f.local_64, (int)DAT_00718ae4, current_track.qualifying_record_minutes, current_track.qualifying_record_seconds, current_track.qualifying_record_fraction);
    }
    else {
        sprintf((int)_f.local_64, (int)DAT_00718af4);
    }
    LoadStringA(app_instance, 0x3b00, (int)text_buffer, 0xff);
    _f.local_98 = (int)text_buffer;
    _f.local_6c = FUN_004a4260(_f.local_98, (int)_f.local_64, 0xdc, 0xb, 0x24, _f.local_70, 0) + 2;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c16, (int)text_buffer, 0xff);
    _f.local_9c = (int)text_buffer;
    _f.local_68 = draw_text(_f.local_9c, _f.local_6c, _f.local_70, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    _f.local_a0 = (int)text_buffer;
    if (strncmp((int)(current_track.qualifying_record_driver), _f.local_a0, 0xa) != 0) {
        draw_text((int)(current_track.qualifying_record_driver), _f.local_68, _f.local_70, 0);
    }
    else {
        draw_text((int)DAT_00718afc, _f.local_68, _f.local_70, 0);
    }
    _f.local_70 += 0x12;
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    _f.local_a4 = (int)text_buffer;
    if (strncmp((int)(current_track.lap_record_driver), _f.local_a4, 0xa) != 0 && current_track.qualifying_record_minutes != 0x270f) {
        sprintf((int)_f.local_64, (int)DAT_00718b04, current_track.lap_record_minutes, current_track.lap_record_seconds, current_track.lap_record_fraction);
    }
    else {
        sprintf((int)_f.local_64, (int)DAT_00718b14);
    }
    LoadStringA(app_instance, 0x1c15, (int)text_buffer, 0xff);
    _f.local_a8 = (int)text_buffer;
    _f.local_6c = FUN_004a4260(_f.local_a8, (int)_f.local_64, 0xdc, 0xb, 0x24, _f.local_70, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c16, (int)text_buffer, 0xff);
    _f.local_ac = (int)text_buffer;
    _f.local_68 = draw_text(_f.local_ac, _f.local_6c, _f.local_70, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    _f.local_b0 = (int)text_buffer;
    if (strncmp((int)(current_track.lap_record_driver), _f.local_b0, 0xa) != 0) {
        draw_text((int)(current_track.lap_record_driver), _f.local_68, _f.local_70, 0);
    }
    else {
        draw_text((int)DAT_00718b1c, _f.local_68, _f.local_70, 0);
    }
    _f.local_70 += 0x12;
    LoadStringA(app_instance, 0x1c17, (int)text_buffer, 0xff);
    _f.local_b4 = (int)text_buffer;
    FUN_004a4260(_f.local_b4, (int)(current_track.last_winner), 0xdc, 0xb, 0x24, _f.local_70, 0);
    _f.local_70 += 0x12;
    LoadStringA(app_instance, 0x1c18, (int)text_buffer, 0xff);
    _f.local_b8 = (int)text_buffer;
    FUN_004a4260(_f.local_b8, (int)(current_track.last_winning_team), 0xdc, 0xb, 0x24, _f.local_70, 0);
    if (network_mode != 0 && network_player != 0 && page_choice_1 == 0) {
        FUN_004a4af0(0);
    }
    else {
        if (page_choice_1 == 0) {
            LoadStringA(app_instance, 0x1c19, (int)text_buffer, 0xff);
            _f.local_bc = (int)text_buffer;
            draw_text(_f.local_bc, 0x24, 0xcb, 6);
            for (; _f.local_74 < 5; _f.local_74++) {
                if (_f.local_74 >= 3) {
                    _f.local_c0 = (_f.local_74 - 3) * 0x30 + 0xdc;
                }
                else {
                    _f.local_c0 = _f.local_74 * 0x30 + 0xdc;
                }
                LoadStringA(app_instance, _f.local_74 + 0x262, (int)text_buffer, 0xff);
                _f.local_c4 = (int)text_buffer;
                draw_panel_text(_f.local_c4, ((_f.local_74 < 3) - 1 & 0xaf) + 0x23, _f.local_c0 + 8, 0, 0xdc);
            }
        }
    }
}
