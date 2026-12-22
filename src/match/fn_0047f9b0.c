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
extern unsigned char *sponsor_names;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
unsigned int draw_text_pair(unsigned int label, unsigned int text, unsigned int x, unsigned int y);
int sprintf();

void draw_sponsor_contracts_page(void)
{
    int this_tail;
    int the_rowtext;
    int head5_2;
    int head4_2;
    int head3_2;
    int head2_2;
    int head1_2;
    int oils_5;
    int local_2;
    unsigned int j;
    int i;
    char the_text[232];
    unsigned int this_amount;

    local_2 = 0;
    j = page_choice_2;
    this_amount = 0;
    draw_page_background(0x46);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x25e5, &title_buffer, 0xff);
    oils_5 = (int)&title_buffer;
    LoadStringA(app_instance, 0x3b3c, &text_buffer, 0xff);
    head1_2 = (int)&text_buffer;
    draw_text_pair(head1_2, oils_5, 0x5f, 100);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1fab, &text_buffer, 0xff);
    head2_2 = (int)&text_buffer;
    draw_text(head2_2, 100, 0x86, 0);
    LoadStringA(app_instance, 0x1fac, &text_buffer, 0xff);
    head3_2 = (int)&text_buffer;
    draw_text(head3_2, 200, 0x86, 0);
    LoadStringA(app_instance, 0x1fad, &text_buffer, 0xff);
    head4_2 = (int)&text_buffer;
    draw_text(head4_2, 0x129, 0x86, 0);
    LoadStringA(app_instance, 0x1fae, &text_buffer, 0xff);
    head5_2 = (int)&text_buffer;
    draw_text(head5_2, 0x18d, 0x86, 0);
    for (; (local_2 < 10 && (j < 0x16)); local_2 = local_2 + 1, j = j + 1) {
        i = local_2 * 0x14 + 0x9b;
        if ((&DAT_0069ed20)[player_team * 0xe78 + j] == 0xff) {
            text_colour = 0xb;
            LoadStringA(app_instance, 8000, &text_buffer, 0xff);
            the_rowtext = (int)&text_buffer;
            draw_text(the_rowtext, 100, i, 0);
            draw_text(&DAT_00718738, 0x129, i, 0);
            draw_text(&DAT_00718740, 0x18d, i, 0);
        }
        else {
            text_colour = 0xdc;
            draw_text((&sponsor_names)
                [(unsigned char)(&DAT_0069ed20)[player_team * 0xe78 + j]], 100, i, 0);
            draw_money(&DAT_00718748,
                ((unsigned int *)(&DAT_0069ed3e + player_team * 0xe78))[j] /
                (unsigned int)(unsigned char)(&DAT_0069edd4)[player_team * 0xe78 + j], 0x129, i, 0);
            sprintf(the_text, &DAT_0071874c, (unsigned int)(unsigned char)(&DAT_0069edb6)[player_team * 0xe78 + j]);
            draw_text(the_text, 0x18d, i, 0);
        }
        sprintf(the_text, &DAT_00718750, (char)j + 0x41);
        draw_text(the_text, 200, i, 0);
    }
    text_colour = 0xb;
    for (j = 0; j < 0x16; j = j + 1) {
        if ((&DAT_0069ed20)[player_team * 0xe78 + j] != 0xff) {
            this_amount = this_amount + (((int *)((int)&DAT_0069ed3e + player_team * 0xe78))[j] *
                (unsigned int)teams[player_team].sponsor_races_left[j]) /
                (unsigned int)teams[player_team].sponsor_races[j];
        }
    }
    LoadStringA(app_instance, 0x1f4a, &text_buffer, 0xff);
    this_tail = (int)&text_buffer;
    sprintf(the_text, this_tail, prefixed_money_text(&DAT_00718754, this_amount));
    draw_text(the_text, 100, 0x176, 0);
}
