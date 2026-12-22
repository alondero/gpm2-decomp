// MATCH: exact
// Oracle function at virtual address 0x00442b50.

#include "track.h"

extern short page_context;
extern unsigned char chosen_circuit;
extern char season_tracks[];
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_007168d8[];
extern char DAT_007171a0[];
extern char DAT_007171a8[];
extern char DAT_007171b8[];
extern char DAT_007171c0[];
extern char DAT_007171c8[];
extern char DAT_007171cc[];
extern char DAT_007171d0[];
extern char DAT_007171d4[];
extern char country_names[];
extern int cost_of_testing();
extern int draw_shaded_text();
extern int show_area();
extern int draw_shaded_money();
extern int prefixed_money_text();
extern int prefixed_money_text_2();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();
extern int strncmp();

void draw_circuit_details(int redraw)
{
    int format_2;
    int text_7;
    int text_6;
    int text_5;
    int text_4;
    int amount_6;
    int k;
    int j;
    int amount_5;
    int local_2;
    int local_1;
    int the_track;
    char text[132];

    the_track = chosen_circuit;
    local_1 = the_track % 5 * 0x51 + 0x21;
    local_2 = (the_track / 5 & 3) * 0x64 + 0x32;
    amount_5 = 0;
    k = 0x66;
    text_colour = 0xb;
    k += 0x20;
    draw_shaded_text((int)(tracks[the_track].name), 0x1f4, k, 0x6a, 0x700);
    k += 0x20;
    draw_shaded_text(*(int *)(country_names + tracks[the_track].country * 4), 0x1f4, k, 0x6a, 0x700);
    k += 0x20;
    draw_shaded_text((int)(tracks[the_track].last_winner), 0x1f4, k, 0x6a, 0x700);
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    text_4 = (int)text_buffer;
    if (strncmp((int)(tracks[the_track].qualifying_record_driver), text_4, 0xa) != 0) {
        sprintf((int)text, "%.2d:%.2d:%.3d", tracks[the_track].qualifying_record_minutes, tracks[the_track].qualifying_record_seconds, tracks[the_track].qualifying_record_fraction);
    }
    else {
        strcpy((int)text, "----");
    }
    k += 0x20;
    draw_shaded_text((int)text, 0x1f4, k, 0x6a, 0x700);
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    text_5 = (int)text_buffer;
    if (strncmp((int)(tracks[the_track].lap_record_driver), text_5, 0xa) != 0) {
        k += 0x10;
        draw_shaded_text((int)(tracks[the_track].qualifying_record_driver), 0x1f4, k, 0x6a, 0x700);
    }
    else {
        k += 0x10;
        draw_shaded_text((int)DAT_007171a0, 0x1f4, k, 0x6a, 0x700);
    }
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    text_6 = (int)text_buffer;
    if (strncmp((int)(tracks[the_track].lap_record_driver), text_6, 0xa) != 0) {
        sprintf((int)text, (int)DAT_007171a8, tracks[the_track].lap_record_minutes, tracks[the_track].lap_record_seconds, tracks[the_track].lap_record_fraction);
    }
    else {
        strcpy((int)text, (int)DAT_007171b8);
    }
    k += 0x20;
    draw_shaded_text((int)text, 0x1f4, k, 0x6a, 0x700);
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    text_7 = (int)text_buffer;
    if (strncmp((int)(tracks[the_track].lap_record_driver), text_7, 0xa) != 0) {
        k += 0x10;
        draw_shaded_text((int)(tracks[the_track].lap_record_driver), 0x1f4, k, 0x6a, 0x700);
    }
    else {
        k += 0x10;
        draw_shaded_text((int)DAT_007171c0, 0x1f4, k, 0x6a, 0x700);
    }
    if (page_context == 0) {
        for (j = 0; j < 0x10; j++) {
            amount_5 = (int)((unsigned int)(*(int *)(DAT_007168d8 + (((short *)season_tracks)[j] << 2) + tracks[the_track].country * 0x54)) + amount_5);
        }
        k += 0x30;
        draw_shaded_money((int)DAT_007171c8, amount_5, 0x1f4, k, 0x6a, 0x700);
    }
    else {
        amount_6 = cost_of_testing(player_team, chosen_circuit);
        LoadStringA(app_instance, 0x129a, (int)text_buffer, 0xff);
        format_2 = (int)text_buffer;
        sprintf((int)text, format_2, prefixed_money_text((int)DAT_007171d0, amount_6), prefixed_money_text_2((int)DAT_007171cc, 0x7d0));
        k += 0x20;
        draw_shaded_money((int)DAT_007171d4, amount_6, 0x1f4, k, 0x6a, 0x700);
    }
    if (redraw != 0) {
        show_area(0x1d6, 0x37, 0x96, 0x172);
    }
}
