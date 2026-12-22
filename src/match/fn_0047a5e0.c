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
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
char * trim_name(char *param_1, char *param_2);
int draw_sponsor_zones_page(void);
int restore_area(int param_1, int param_2, int param_3, int param_4);
char * prefixed_money_text(int param_1, int param_2);
int sprintf();

void draw_sponsor_deal_page(void)
{
    struct {
        int format4;
        int format3;
        int format2;
        int format1;
        int x;
        unsigned char team[32];
        int saved_mode;
        char text[100];
    } f;

    f.x = 0xea;
    f.saved_mode = page_choice_1;
    page_choice_1 = (unsigned int)DAT_0067dc07;
    draw_sponsor_zones_page();
    page_choice_1 = f.saved_mode;
    restore_area(0xd6, 0x136, 0xfa, 0x6b);
    trim_name((&PTR_s_Alonso_Oil_0071e380)[DAT_0067dc07], f.team);
    LoadStringA(app_instance, 0x1888, &text_buffer, 0xff);
    f.format1 = (int)&text_buffer;
    sprintf(f.text, f.format1, f.team);
    draw_text(f.text, f.x, 0x13a, 0);
    LoadStringA(app_instance, 0x1889, &text_buffer, 0xff);
    f.format2 = (int)&text_buffer;
    sprintf(f.text, f.format2,
        prefixed_money_text((int)&DAT_00718670, DAT_0067dc08),
        &team_names + (unsigned int)teams[player_team].name * 0x14);
    draw_text(f.text, f.x, 0x14a, 0);
    LoadStringA(app_instance, 0x188a, &text_buffer, 0xff);
    f.format3 = (int)&text_buffer;
    sprintf(f.text, f.format3);
    draw_text(f.text, f.x, 0x15a, 0);
    LoadStringA(app_instance, 0x188b, &text_buffer, 0xff);
    f.format4 = (int)&text_buffer;
    sprintf(f.text, f.format4);
    draw_text(f.text, f.x, 0x168, 0);
}
