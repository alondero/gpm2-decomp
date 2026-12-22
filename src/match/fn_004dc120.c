// MATCH: exact
// Oracle function at virtual address 0x004dc120.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "mail.h"
#include "team.h"

extern unsigned int page_choice_3;
extern unsigned char commercial_manager_names;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_0071a898;
extern unsigned char DAT_0071a89c;
extern unsigned char *manager_names;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
int find_commercial_manager(int team);
char * trim_name(char *name, char *trimmed);
int FUN_0047e090(int param_1, char *text);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
int sprintf();

void FUN_004dc120(int team)
{
    struct {
        int format;
        int format_2;
        int format_3;
        int format_4;
        int cache100f;
        int text_2;
        int cache100e;
        int cacheinitial;
        unsigned char temp1[32];
        unsigned char pad[68];
        int ptr;
        int row;
        unsigned char temp2[100];
        char text[252];
    } f;

    f.row = 0x7c;
    LoadStringA(app_instance, 0xfe8, &text_buffer, 0xff);
    f.cacheinitial = (int)&text_buffer;
    sprintf(f.text, f.cacheinitial, trim_name((&manager_names)[teams[team].manager], f.temp1));
    draw_text(f.text, 0x78, f.row, 0);
    f.row = f.row + 0x10;
    switch ((unsigned int)mail[team][page_choice_3].values[0]) {
    case 0:
    case 1:
        if (mail[team][page_choice_3].values[0] == 1) {
            LoadStringA(app_instance, 0x100e, &text_buffer, 0xff);
            f.cache100e = (int)&text_buffer;
            draw_text(f.cache100e, 0x78, 100, 0);
        }
        else {
            LoadStringA(app_instance, 0x2411, &text_buffer, 0xff);
            f.text_2 = (int)&text_buffer;
            draw_text(f.text_2, 0x78, 100, 0);
        }
        FUN_0047e090(mail[team][page_choice_3].values[1], f.temp2);
        LoadStringA(app_instance, 0x100f, &text_buffer, 0xff);
        f.cache100f = (int)&text_buffer;
        sprintf(f.text, f.cache100f, f.temp2);
        f.row = f.row + 0x10;
        draw_text(f.text, 0x78, f.row, 0);
        LoadStringA(app_instance, 0x1010, &text_buffer, 0xff);
        f.format_4 = (int)&text_buffer;
        sprintf(f.text, f.format_4,
            mail[team][page_choice_3].values[3]);
        f.row = f.row + 0x10;
        draw_text(f.text, 0x78, f.row, 0);
        if (mail[team][page_choice_3].values[0] == 1) {
            LoadStringA(app_instance, 0x1011, &text_buffer, 0xff);
            f.format_3 = (int)&text_buffer;
            sprintf(f.text, f.format_3,
                prefixed_money_text(&DAT_0071a898,
                mail[team][page_choice_3].values[2]));
        }
        else {
            LoadStringA(app_instance, 0x1015, &text_buffer, 0xff);
            f.format_2 = (int)&text_buffer;
            sprintf(f.text, f.format_2,
                prefixed_money_text(&DAT_0071a89c,
                mail[team][page_choice_3].values[2]));
        }
        f.row = f.row + 0x10;
        draw_text(f.text, 0x78, f.row, 0);
        f.ptr = (int)(&commercial_manager_names + find_commercial_manager(team) * 0x14);
        LoadStringA(app_instance, 0x1012, &text_buffer, 0xff);
        f.format = (int)&text_buffer;
        sprintf(f.text, f.format, f.ptr);
        draw_text(f.text, 0x78, 0x57, 0);
        f.row = f.row + 0x20;
        break;
    }
    draw_coloured_panel_text(f.ptr, 0x122, f.row + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(f.ptr, 0x122, f.row + 0x32, 0);
}
