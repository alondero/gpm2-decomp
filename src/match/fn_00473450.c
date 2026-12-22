// MATCH: exact
// Oracle function at virtual address 0x00473450.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_00717da0;
extern char DAT_00717da4;
extern char DAT_00717dac;
extern char DAT_00717db0;
extern char DAT_00717db4;
extern char DAT_00717db8;
extern char DAT_00717dbc;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();

void draw_loan_details(void)
{
    int the_text;
    int text_5;
    char this_text[152];
    int text_8;
    int text_6;
    int text_4;
    int text_2;
    int c;
    int text_7;
    int this_temp;
    int text_3;
    int i;
    int width_9;

    i = 0x32;
    c = 0x5a;
    this_temp = 0xaa;
    width_9 = 0xaa;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2256, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    draw_text(text_2, i, c, 0);
    text_colour = 0xb;
    draw_money(&DAT_00717da0, teams[player_team].loan, this_temp, c, 0);
    text_colour = 0xdc;
    c = c + 0xe;
    LoadStringA(app_instance, 0x2257, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_text(the_text, i, c, 0);
    text_colour = 0xb;
    sprintf(this_text, &DAT_00717da4, 0x25, (unsigned int)teams[player_team].loan_rate);
    draw_text(this_text, this_temp, c, 0);
    text_colour = 0xdc;
    c = c + 0xe;
    LoadStringA(app_instance, 0x2258, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    draw_text(text_3, i, c, 0);
    text_colour = 0xb;
    draw_money(&DAT_00717dac, teams[player_team].loan_interest, this_temp, c, 0);
    text_colour = 100;
    c = c + 0xe;
    LoadStringA(app_instance, 0x2259, &text_buffer, 0xff);
    text_4 = (int)&text_buffer;
    draw_text(text_4, i, c, 0);
    text_colour = 0xb;
    draw_money(&DAT_00717db0, teams[player_team].total_debt, this_temp, c, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x225a, &text_buffer, 0xff);
    text_5 = (int)&text_buffer;
    this_temp = draw_text(text_5, i, 0x93, 0);
    this_temp = this_temp + 10;
    text_colour = 0xb;
    draw_number(teams[player_team].loan_races_left, this_temp, 0x93, 0);
    text_colour = 100;
    c = c + 0x2a;
    LoadStringA(app_instance, 0x225b, &text_buffer, 0xff);
    text_6 = (int)&text_buffer;
    draw_text(text_6, i, c, 0);
    text_colour = 0xb;
    draw_money(&DAT_00717db4, teams[player_team].loan_instalment, width_9, c, 0);
    text_colour = 0xdc;
    c = c + 0xe;
    LoadStringA(app_instance, 0x225c, &text_buffer, 0xff);
    text_7 = (int)&text_buffer;
    draw_text(text_7, i, c, 0);
    text_colour = 0xb;
    draw_money(&DAT_00717db8,
        teams[player_team].loan -
        teams[player_team].loan_remaining, width_9, c, 0);
    text_colour = 0xdc;
    c = c + 0xe;
    LoadStringA(app_instance, 0x225d, &text_buffer, 0xff);
    text_8 = (int)&text_buffer;
    draw_text(text_8, i, c, 0);
    text_colour = 0xb;
    draw_money(&DAT_00717dbc, teams[player_team].loan_remaining, width_9, c, 0);
}
