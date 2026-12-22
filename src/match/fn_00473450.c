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
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();

void FUN_00473450(void)
{
    struct {
        int cache8;
        int cache7;
        int cache6;
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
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
    f.cache1 = (int)&text_buffer;
    draw_text(f.cache1, f.x, f.y, 0);
    text_colour = 0xb;
    FUN_004a61e0(&DAT_00717da0, teams[player_team].loan, f.temp, f.y, 0);
    text_colour = 0xdc;
    f.y = f.y + 0xe;
    LoadStringA(app_instance, 0x2257, &text_buffer, 0xff);
    f.cache2 = (int)&text_buffer;
    draw_text(f.cache2, f.x, f.y, 0);
    text_colour = 0xb;
    sprintf(f.text, &DAT_00717da4, 0x25, (unsigned int)teams[player_team].loan_rate);
    draw_text(f.text, f.temp, f.y, 0);
    text_colour = 0xdc;
    f.y = f.y + 0xe;
    LoadStringA(app_instance, 0x2258, &text_buffer, 0xff);
    f.cache3 = (int)&text_buffer;
    draw_text(f.cache3, f.x, f.y, 0);
    text_colour = 0xb;
    FUN_004a61e0(&DAT_00717dac, teams[player_team].loan_interest, f.temp, f.y, 0);
    text_colour = 100;
    f.y = f.y + 0xe;
    LoadStringA(app_instance, 0x2259, &text_buffer, 0xff);
    f.cache4 = (int)&text_buffer;
    draw_text(f.cache4, f.x, f.y, 0);
    text_colour = 0xb;
    FUN_004a61e0(&DAT_00717db0, teams[player_team].field_9c4, f.temp, f.y, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x225a, &text_buffer, 0xff);
    f.cache5 = (int)&text_buffer;
    f.temp = draw_text(f.cache5, f.x, 0x93, 0);
    f.temp = f.temp + 10;
    text_colour = 0xb;
    draw_number(teams[player_team].loan_races_left, f.temp, 0x93, 0);
    text_colour = 100;
    f.y = f.y + 0x2a;
    LoadStringA(app_instance, 0x225b, &text_buffer, 0xff);
    f.cache6 = (int)&text_buffer;
    draw_text(f.cache6, f.x, f.y, 0);
    text_colour = 0xb;
    FUN_004a61e0(&DAT_00717db4, teams[player_team].loan_instalment, f.width, f.y, 0);
    text_colour = 0xdc;
    f.y = f.y + 0xe;
    LoadStringA(app_instance, 0x225c, &text_buffer, 0xff);
    f.cache7 = (int)&text_buffer;
    draw_text(f.cache7, f.x, f.y, 0);
    text_colour = 0xb;
    FUN_004a61e0(&DAT_00717db8,
        teams[player_team].loan -
        teams[player_team].loan_remaining, f.width, f.y, 0);
    text_colour = 0xdc;
    f.y = f.y + 0xe;
    LoadStringA(app_instance, 0x225d, &text_buffer, 0xff);
    f.cache8 = (int)&text_buffer;
    draw_text(f.cache8, f.x, f.y, 0);
    text_colour = 0xb;
    FUN_004a61e0(&DAT_00717dbc, teams[player_team].loan_remaining, f.width, f.y, 0);
}
