// MATCH: exact
// Oracle function at virtual address 0x00472930.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_00717d84;
extern char DAT_00717d88;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);

void draw_insurance_costs(void)
{
    int text;
    int the_text;

    unsigned int x_2;

    LoadStringA(app_instance, 0x223b, &text_buffer, 0xff);
    text = (int)&text_buffer;
    x_2 = draw_panel_text(text, 0x22, 0x100, 0, 0xdc);
    text_colour = 0xb;
    draw_money(&DAT_00717d84, 0x3d09, x_2, 0x100, 0);
    LoadStringA(app_instance, 0x223c, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    x_2 = draw_panel_text(the_text, 0x22, 0x112, 0, 0xdc);
    text_colour = 0xb;
    draw_money(&DAT_00717d88, teams[(&player_team)[0]].insurance_cost, x_2, 0x112, 0);
}
