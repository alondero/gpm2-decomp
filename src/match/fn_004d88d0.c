// MATCH: exact
// Oracle function at virtual address 0x004d88d0.

#include "mail.h"

extern int page_choice_3;
extern char text_buffer[];
extern int app_instance;
extern int draw_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_number_letter(int team)
{
    char text[100];
    int text_2;
    int the_text;
    int y;
    int format_2;
    int text_3;

    y = 0x91;
    LoadStringA(app_instance, 0xa0a, (int)text_buffer, 0xff);
    the_text = (int)text_buffer;
    draw_text(the_text, 0x78, 0x64, 0);
    y += 0x14;
    LoadStringA(app_instance, 0xa0b, (int)text_buffer, 0xff);
    text_2 = (int)text_buffer;
    draw_text(text_2, 0x78, y, 0);
    y += 0x14;
    LoadStringA(app_instance, 0xa0c, (int)text_buffer, 0xff);
    text_3 = (int)text_buffer;
    draw_text(text_3, 0x78, y, 0);
    LoadStringA(app_instance, 0xa0d, (int)text_buffer, 0xff);
    format_2 = (int)text_buffer;
    sprintf((int)text, format_2, mail[team][page_choice_3].values[0], mail[team][page_choice_3].values[1], mail[team][page_choice_3].values[2], mail[team][page_choice_3].values[3], mail[team][page_choice_3].values[4]);
    y += 0x14;
    draw_text((int)text, 0x78, y, 0);
}
