// MATCH: exact
// Oracle function at virtual address 0x0047a5e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned char DAT_0067dc07;
extern unsigned int DAT_0067dc08;
extern unsigned int page_choice_1;
extern unsigned char team_names;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned int app_instance;
extern unsigned char DAT_00718670;
extern unsigned char *sponsor_names;
int draw_text(unsigned char *text, int x, int y, int font);
char * trim_name(char *name, char *trimmed);
int draw_sponsor_zones_page(void);
int restore_area(int x, int y, int width, int height);
char * prefixed_money_text(int prefix, int amount);
int sprintf();

void draw_sponsor_deal_page(void)
{
    int saved_mode_6;
    int format4_2;
    char this_text[100];
    int format3_2;
    int i;
    unsigned char the_team[32];
    int format2_2;
    int format1_2;

    i = 0xea;
    saved_mode_6 = page_choice_1;
    page_choice_1 = (unsigned int)DAT_0067dc07;
    draw_sponsor_zones_page();
    page_choice_1 = saved_mode_6;
    restore_area(0xd6, 0x136, 0xfa, 0x6b);
    trim_name((&sponsor_names)[DAT_0067dc07], the_team);
    LoadStringA(app_instance, 0x1888, &text_buffer, 0xff);
    format1_2 = (int)&text_buffer;
    sprintf(this_text, format1_2, the_team);
    draw_text(this_text, i, 0x13a, 0);
    LoadStringA(app_instance, 0x1889, &text_buffer, 0xff);
    format2_2 = (int)&text_buffer;
    sprintf(this_text, format2_2,
        prefixed_money_text((int)&DAT_00718670, DAT_0067dc08),
        &team_names + (unsigned int)teams[player_team].name * 0x14);
    draw_text(this_text, i, 0x14a, 0);
    LoadStringA(app_instance, 0x188a, &text_buffer, 0xff);
    format3_2 = (int)&text_buffer;
    sprintf(this_text, format3_2);
    draw_text(this_text, i, 0x15a, 0);
    LoadStringA(app_instance, 0x188b, &text_buffer, 0xff);
    format4_2 = (int)&text_buffer;
    sprintf(this_text, format4_2);
    draw_text(this_text, i, 0x168, 0);
}
