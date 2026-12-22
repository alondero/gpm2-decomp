// MATCH: exact
// Oracle function at virtual address 0x004da0b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "mail.h"
#include "team.h"

extern int unused_0;
extern unsigned char DAT_005beb9e;
extern unsigned int page_choice_3;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_0071a88c;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
extern unsigned char *manager_names;
extern unsigned char *PTR_s_Roger_Entwhistle_0071e588;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
char * trim_name(char *name, char *trimmed);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
int sprintf();

void FUN_004da0b0(int team)
{
    struct {
        int format;
        int text_2;
        int format_2;
        int text_3;
        int format_3;
        unsigned char temp[32];
        int row;
        char text[252];
    } f;

    f.row = 0x7c;
    LoadStringA(app_instance, 0xfe8, &text_buffer, 0xff);
    f.format_3 = (int)&text_buffer;
    sprintf(f.text, f.format_3, trim_name((&manager_names)[teams[team].manager], f.temp));
    draw_text(f.text, 0x78, f.row, 0);
    f.row = f.row + 0x10;
    LoadStringA(app_instance, 0xbea, &text_buffer, 0xff);
    f.text_3 = (int)&text_buffer;
    draw_text(f.text_3, 0x78, 100, 0);
    LoadStringA(app_instance, 0xbeb, &text_buffer, 0xff);
    f.format_2 = (int)&text_buffer;
    sprintf(f.text, f.format_2,
        (&PTR_s_Alonso_Oil_0071e380)
        [mail[team][page_choice_3].values[0]]);
    draw_text(f.text, 0x78, 0x57, 0);
    f.row = f.row + 0x10;
    LoadStringA(app_instance, 0xbec, &text_buffer, 0xff);
    f.text_2 = (int)&text_buffer;
    draw_text(f.text_2, 0x78, f.row, 0);
    LoadStringA(app_instance, 0xbed, &text_buffer, 0xff);
    f.format = (int)&text_buffer;
    sprintf(f.text, f.format,
        prefixed_money_text(&DAT_0071a88c,
        mail[team][page_choice_3].values[2]),
        (unsigned int)*(unsigned short *)(&DAT_005beb9e + page_choice_3 * 0x2a + team * 0xb7c));
    f.row = f.row + 0x10;
    draw_text(f.text, 0x78, f.row, 0);
    f.row = f.row + 0x10;
    draw_coloured_panel_text((&PTR_s_Roger_Entwhistle_0071e588)
        [mail[team][page_choice_3].values[0]], 0x122, f.row + 0x20, 0xb);
    text_colour = 0xb;
    draw_text((&PTR_s_Roger_Entwhistle_0071e588)
        [mail[team][page_choice_3].values[0]], 0x122,
        f.row + 0x32, 0);
}
