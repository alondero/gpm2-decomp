// MATCH: exact
// Oracle function at virtual address 0x004def90.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern int page_choice_1;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_0071a8f8;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int FUN_004037f0(int param_1, unsigned int x, unsigned int y, unsigned int font);
int draw_text(int text, unsigned int x, unsigned int y, unsigned int font);
int driver_name_from_byte(int param_1);
int draw_page_background(char background);
int FUN_004111c0(int team, int param_2);
int sprintf();

void draw_achievement_page(void)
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
        int text_10;
        int text_11;
        int unused;
        int y;
        unsigned char present;
        char pad[3];
        char text[8];
    } f;

    f.unused = 0;
    f.y = 0x8d;
    f.present = 1;
    draw_page_background(0x29);
    sprintf(f.text, &DAT_0071a8f8, page_choice_1 + 0x7cc);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b08, &text_buffer, 0xff);
    f.text_11 = (int)&text_buffer;
    draw_text(f.text_11, 0x3c, 0x3c, 4);
    text_colour = 10;
    draw_text((int)f.text, 0xac, 0x7d, 9);
    text_colour = 0xe0;
    draw_text((int)f.text, 0xaa, 0x7b, 9);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x134, &text_buffer, 0xff);
    f.text_10 = (int)&text_buffer;
    draw_text(f.text_10, 0xf4, 0x79, 0);
    LoadStringA(app_instance, 0x135, &text_buffer, 0xff);
    f.text_9 = (int)&text_buffer;
    draw_text(f.text_9, 0x165, 0x79, 0);
    LoadStringA(app_instance, 0x136, &text_buffer, 0xff);
    f.text_8 = (int)&text_buffer;
    draw_text(f.text_8, 0x1d5, 0x79, 0);
    text_colour = 0xb;
    draw_text(driver_name_from_byte((int)teams[player_team].history[page_choice_1].seats[0].driver),
        0xf4, f.y, 0);
    draw_text(driver_name_from_byte((int)teams[player_team].history[page_choice_1].seats[1].driver),
        0x165, f.y, 0);
    if (teams[player_team].history[page_choice_1].seats[2].driver == 0xff) {
        LoadStringA(app_instance, 0x1036, &text_buffer, 0xff);
        f.text_7 = (int)&text_buffer;
        draw_text(f.text_7, 0x1d5, f.y, 0);
        f.present = 0;
    }
    else {
        draw_text(driver_name_from_byte((int)teams[player_team].history[page_choice_1].seats[2].driver),
            0x1d5, f.y, 0);
    }
    f.y = f.y + 0x10;
    LoadStringA(app_instance, 0x1037, &text_buffer, 0xff);
    f.text_6 = (int)&text_buffer;
    draw_text(f.text_6, 0x40, f.y, 0);
    draw_number((int)(short)teams[player_team].history[page_choice_1].seats[0].points, 0xf4, f.y, 0);
    draw_number((int)(short)teams[player_team].history[page_choice_1].seats[1].points, 0x165, f.y, 0);
    if (f.present != 0) {
        draw_number((int)(short)teams[player_team].history[page_choice_1].seats[2].points, 0x1d5, f.y, 0);
    }
    f.y = f.y + 0x10;
    LoadStringA(app_instance, 0x1038, &text_buffer, 0xff);
    f.text_5 = (int)&text_buffer;
    draw_text(f.text_5, 0x40, f.y, 0);
    draw_number((short)teams[player_team].history[page_choice_1].seats[0].position + 1, 0xf4, f.y, 0);
    draw_number((short)teams[player_team].history[page_choice_1].seats[1].position + 1, 0x165, f.y, 0);
    if (f.present != 0) {
        draw_number((short)teams[player_team].history[page_choice_1].seats[2].position + 1, 0x1d5, f.y, 0);
    }
    f.y = f.y + 0x10;
    LoadStringA(app_instance, 0x1039, &text_buffer, 0xff);
    f.text_4 = (int)&text_buffer;
    draw_text(f.text_4, 0x40, f.y, 0);
    draw_number((int)(short)teams[player_team].history[page_choice_1].seats[0].wins, 0xf4, f.y, 0);
    draw_number((int)(short)teams[player_team].history[page_choice_1].seats[1].wins, 0x165, f.y, 0);
    if (f.present != 0) {
        draw_number((int)(short)teams[player_team].history[page_choice_1].seats[2].wins, 0x1d5, f.y, 0);
    }
    f.y = f.y + 0x20;
    LoadStringA(app_instance, 0x103a, &text_buffer, 0xff);
    f.text_3 = (int)&text_buffer;
    draw_text(f.text_3, 0x40, f.y, 0);
    FUN_004037f0(FUN_004111c0((int)player_team, page_choice_1), 0xf4, f.y, 0);
    f.y = f.y + 0x10;
    LoadStringA(app_instance, 0x103b, &text_buffer, 0xff);
    f.text_2 = (int)&text_buffer;
    draw_text(f.text_2, 0x40, f.y, 0);
    draw_number((short)teams[player_team].history[page_choice_1].position + 1, 0xf4, f.y, 0);
}
