// MATCH: exact
// Oracle function at virtual address 0x0047f9b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern int page_choice_2;
extern unsigned char DAT_0069ed20;
extern char DAT_0069ed3e;
extern char DAT_0069edb6;
extern char DAT_0069edd4;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern char title_buffer;
extern int app_instance;
extern char DAT_00718738;
extern char DAT_00718740;
extern char DAT_00718748;
extern char DAT_0071874c;
extern char DAT_00718750;
extern char DAT_00718754;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_page_background(char param_1);
int draw_money(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
unsigned char * prefixed_money_text(unsigned int param_1, unsigned int param_2);
unsigned int FUN_004e4810(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int sprintf();

void draw_sponsor_contracts_page(void)
{
    struct {
        int tail;
        int rowtext;
        int head5;
        int head4;
        int head3;
        int head2;
        int head1;
        int oils;
        int local_fc;
        unsigned int local_f8;
        int iVar1;
        char local_f0[232];
        unsigned int local_8;
    } s;

    s.local_fc = 0;
    s.local_f8 = page_choice_2;
    s.local_8 = 0;
    draw_page_background(0x46);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x25e5, &title_buffer, 0xff);
    s.oils = (int)&title_buffer;
    LoadStringA(app_instance, 0x3b3c, &text_buffer, 0xff);
    s.head1 = (int)&text_buffer;
    FUN_004e4810(s.head1, s.oils, 0x5f, 100);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1fab, &text_buffer, 0xff);
    s.head2 = (int)&text_buffer;
    draw_text(s.head2, 100, 0x86, 0);
    LoadStringA(app_instance, 0x1fac, &text_buffer, 0xff);
    s.head3 = (int)&text_buffer;
    draw_text(s.head3, 200, 0x86, 0);
    LoadStringA(app_instance, 0x1fad, &text_buffer, 0xff);
    s.head4 = (int)&text_buffer;
    draw_text(s.head4, 0x129, 0x86, 0);
    LoadStringA(app_instance, 0x1fae, &text_buffer, 0xff);
    s.head5 = (int)&text_buffer;
    draw_text(s.head5, 0x18d, 0x86, 0);
    for (; (s.local_fc < 10 && (s.local_f8 < 0x16)); s.local_fc = s.local_fc + 1, s.local_f8 = s.local_f8 + 1) {
        s.iVar1 = s.local_fc * 0x14 + 0x9b;
        if ((&DAT_0069ed20)[player_team * 0xe78 + s.local_f8] == 0xff) {
            text_colour = 0xb;
            LoadStringA(app_instance, 8000, &text_buffer, 0xff);
            s.rowtext = (int)&text_buffer;
            draw_text(s.rowtext, 100, s.iVar1, 0);
            draw_text(&DAT_00718738, 0x129, s.iVar1, 0);
            draw_text(&DAT_00718740, 0x18d, s.iVar1, 0);
        }
        else {
            text_colour = 0xdc;
            draw_text((&PTR_s_Alonso_Oil_0071e380)
                [(unsigned char)(&DAT_0069ed20)[player_team * 0xe78 + s.local_f8]], 100, s.iVar1, 0);
            draw_money(&DAT_00718748,
                ((unsigned int *)(&DAT_0069ed3e + player_team * 0xe78))[s.local_f8] /
                (unsigned int)(unsigned char)(&DAT_0069edd4)[player_team * 0xe78 + s.local_f8], 0x129, s.iVar1, 0);
            sprintf(s.local_f0, &DAT_0071874c, (unsigned int)(unsigned char)(&DAT_0069edb6)[player_team * 0xe78 + s.local_f8]);
            draw_text(s.local_f0, 0x18d, s.iVar1, 0);
        }
        sprintf(s.local_f0, &DAT_00718750, (char)s.local_f8 + 0x41);
        draw_text(s.local_f0, 200, s.iVar1, 0);
    }
    text_colour = 0xb;
    for (s.local_f8 = 0; s.local_f8 < 0x16; s.local_f8 = s.local_f8 + 1) {
        if ((&DAT_0069ed20)[player_team * 0xe78 + s.local_f8] != 0xff) {
            s.local_8 = s.local_8 + (((int *)((int)&DAT_0069ed3e + player_team * 0xe78))[s.local_f8] *
                (unsigned int)teams[player_team].sponsor_races_left[s.local_f8]) /
                (unsigned int)teams[player_team].sponsor_races[s.local_f8];
        }
    }
    LoadStringA(app_instance, 0x1f4a, &text_buffer, 0xff);
    s.tail = (int)&text_buffer;
    sprintf(s.local_f0, s.tail, prefixed_money_text(&DAT_00718754, s.local_8));
    draw_text(s.local_f0, 100, 0x176, 0);
}
