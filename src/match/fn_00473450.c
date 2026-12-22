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

void FUN_00473450(void)
{
    struct {
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int text_8;
        int text_9;
        int x;
        char text[152];
        int y;
        int temp;
        int width;
    } f;

    f.x = 0x32;
    f.y = 0x5a;
    f.temp = 0xaa;
    f.width = 0xaa;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2256, &text_buffer, 0xff);
    f.text_9 = (int)&text_buffer;
    draw_text(f.text_9, f.x, f.y, 0);
    text_colour = 0xb;
    draw_money(&DAT_00717da0, teams[player_team].loan, f.temp, f.y, 0);
    text_colour = 0xdc;
    f.y = f.y + 0xe;
    LoadStringA(app_instance, 0x2257, &text_buffer, 0xff);
    f.text_8 = (int)&text_buffer;
    draw_text(f.text_8, f.x, f.y, 0);
    text_colour = 0xb;
    sprintf(f.text, &DAT_00717da4, 0x25, (unsigned int)teams[player_team].loan_rate);
    draw_text(f.text, f.temp, f.y, 0);
    text_colour = 0xdc;
    f.y = f.y + 0xe;
    LoadStringA(app_instance, 0x2258, &text_buffer, 0xff);
    f.text_7 = (int)&text_buffer;
    draw_text(f.text_7, f.x, f.y, 0);
    text_colour = 0xb;
    draw_money(&DAT_00717dac, teams[player_team].loan_interest, f.temp, f.y, 0);
    text_colour = 100;
    f.y = f.y + 0xe;
    LoadStringA(app_instance, 0x2259, &text_buffer, 0xff);
    f.text_6 = (int)&text_buffer;
    draw_text(f.text_6, f.x, f.y, 0);
    text_colour = 0xb;
    draw_money(&DAT_00717db0, teams[player_team].field_9c4, f.temp, f.y, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x225a, &text_buffer, 0xff);
    f.text_5 = (int)&text_buffer;
    f.temp = draw_text(f.text_5, f.x, 0x93, 0);
    f.temp = f.temp + 10;
    text_colour = 0xb;
    draw_number(teams[player_team].loan_races_left, f.temp, 0x93, 0);
    text_colour = 100;
    f.y = f.y + 0x2a;
    LoadStringA(app_instance, 0x225b, &text_buffer, 0xff);
    f.text_4 = (int)&text_buffer;
    draw_text(f.text_4, f.x, f.y, 0);
    text_colour = 0xb;
    draw_money(&DAT_00717db4, teams[player_team].loan_instalment, f.width, f.y, 0);
    text_colour = 0xdc;
    f.y = f.y + 0xe;
    LoadStringA(app_instance, 0x225c, &text_buffer, 0xff);
    f.text_3 = (int)&text_buffer;
    draw_text(f.text_3, f.x, f.y, 0);
    text_colour = 0xb;
    draw_money(&DAT_00717db8,
        teams[player_team].loan -
        teams[player_team].loan_remaining, f.width, f.y, 0);
    text_colour = 0xdc;
    f.y = f.y + 0xe;
    LoadStringA(app_instance, 0x225d, &text_buffer, 0xff);
    f.text_2 = (int)&text_buffer;
    draw_text(f.text_2, f.x, f.y, 0);
    text_colour = 0xb;
    draw_money(&DAT_00717dbc, teams[player_team].loan_remaining, f.width, f.y, 0);
}
