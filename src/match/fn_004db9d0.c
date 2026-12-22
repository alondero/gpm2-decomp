// MATCH: exact
// Oracle function at virtual address 0x004db9d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "mail.h"
#include "track.h"
#include "team.h"

extern int unused_0;
extern unsigned int page_choice_3;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_0071a894;
extern unsigned char *manager_names;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
char * trim_name(char *name, char *trimmed);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
int sprintf();

void FUN_004db9d0(int team)
{
    struct {
        int text;
        int text_2;
        int text_3;
        int format;
        int format_2;
        int text_4;
        int text_5;
        int format_3;
        unsigned char trimmed[52];
        int y;
        char text_6[200];
    } f;

    f.y = 0x7c;
    LoadStringA(app_instance, 0xfe8, &text_buffer, 0xff);
    f.format_3 = (int)&text_buffer;
    sprintf(f.text_6, f.format_3,
        trim_name((&manager_names)[teams[team].manager],
        f.trimmed));
    draw_text(f.text_6, 0x78, f.y, 0);
    f.y = f.y + 0x10;
    LoadStringA(app_instance, 0xfe6, &text_buffer, 0xff);
    f.text_5 = (int)&text_buffer;
    draw_text(f.text_5, 0x78, 100, 0);
    LoadStringA(app_instance, 0xfe7, &text_buffer, 0xff);
    f.text_4 = (int)&text_buffer;
    draw_text(f.text_4, 0x78, 0x57, 0);
    LoadStringA(app_instance, 0xfe9, &text_buffer, 0xff);
    f.format_2 = (int)&text_buffer;
    sprintf(f.text_6, f.format_2,
        prefixed_money_text(&DAT_0071a894,
        mail[team][page_choice_3].values[0]));
    f.y = f.y + 0x10;
    draw_text(f.text_6, 0x78, f.y, 0);
    LoadStringA(app_instance, 0xfea, &text_buffer, 0xff);
    f.format = (int)&text_buffer;
    sprintf(f.text_6, f.format,
        tracks[mail[team][page_choice_3].values[1]].name);
    f.y = f.y + 0x10;
    draw_text(f.text_6, 0x78, f.y, 0);
    LoadStringA(app_instance, 0xfec, &text_buffer, 0xff);
    f.text_3 = (int)&text_buffer;
    draw_coloured_panel_text(f.text_3, 0x122, f.y + 0x20, 0xb);
    text_colour = 0xb;
    LoadStringA(app_instance, 0xfec, &text_buffer, 0xff);
    f.text_2 = (int)&text_buffer;
    draw_text(f.text_2, 0x122, f.y + 0x32, 0);
    f.y = f.y + 0x40;
    LoadStringA(app_instance, 0xfed, &text_buffer, 0xff);
    f.text = (int)&text_buffer;
    draw_text(f.text, 0x78, f.y, 0);
}
