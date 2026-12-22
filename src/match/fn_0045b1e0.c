// MATCH: exact
// Oracle function at virtual address 0x0045b1e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "part.h"

extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char DAT_0069f16c;
extern int panel_y;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int panel_x;
extern int app_instance;
extern char DAT_00717998;
extern unsigned char s_str_00718770[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int fill_area(int x, int y, int width, int height, int colour);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int FUN_004568d0(int param_1);
int FUN_0045b510(int team, int component, int other_part);
unsigned char * part_name(int team, int seat, unsigned int component, int param_4, unsigned int *part);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();
int strcpy();

void FUN_0045b1e0(unsigned int param_1)
{
#pragma pack(push, 1)
    struct {
        char *format3;
        char *format2;
        char *format1;
        char *text2;
        char *text;
        int part;
        int val;
        int width;
        int score;
        unsigned char other_part [4];
        char *name;
        unsigned char local_54;
        char pad [39];
        char text_2 [40];
    } _f;
#pragma pack(pop)

    _f.width = 0x15c;
    fill_area(panel_x + 0x1e, 0x15d, 0x109, 0x10, 0x3f);
    LoadStringA(app_instance, 0x1a4c, &text_buffer, 0xff);
    _f.text = &text_buffer;
    draw_panel_text(_f.text, 0x14, 0x17f - panel_y, 0, 0xb);
    switch (param_1) {
    case 0:
        LoadStringA(app_instance, 0x1a4d, &text_buffer, 0xff);
        _f.text2 = &text_buffer;
        strcpy(_f.text_2, _f.text2);
        _f.local_54 = 0;
        break;
    default:
        _f.name = (char *)part_name(page_choice_1, page_choice_2, page_choice_3, param_1 - 2, _f.other_part);
        if (*_f.name != '-') {
            _f.part = param_1 - 2;
            param_1 = (unsigned int)(unsigned char)*(&(&DAT_0069f16c)[(page_choice_1 * 926 << 2) + _f.part] + page_choice_3 * 0x10);
            text_colour = 0xe0;
            _f.val = parts[page_choice_3 * 0x10 + param_1].cost;
            if (_f.val == 0) {
                LoadStringA(app_instance, 900, &text_buffer, 0xff);
                _f.format1 = &text_buffer;
                draw_text(_f.format1, panel_x + 0x82, _f.width, 0);
            }
            else {
                draw_money(&DAT_00717998, _f.val, panel_x + 0x82, _f.width, 0);
            }
            _f.score = (int)parts[page_choice_3 * 0x10 + param_1].score;
            if (page_choice_3 == 10) {
                LoadStringA(app_instance, 0x26cd, &text_buffer, 0xff);
                _f.format2 = &text_buffer;
                sprintf(_f.text_2, _f.format2, FUN_004568d0((unsigned char)s_str_00718770[param_1]), _f.score);
            }
            else {
                LoadStringA(app_instance, 0x1ae1, &text_buffer, 0xff);
                _f.format3 = &text_buffer;
                sprintf(_f.text_2, _f.format3, FUN_0045b510((int)player_team, page_choice_3, _f.part), _f.score);
            }
            draw_text(_f.text_2, panel_x + 0xba, _f.width, 0);
        }
        strcpy(_f.text_2, part_name(page_choice_1, page_choice_2, page_choice_3, param_1, _f.other_part));
    }
    text_colour = 0x19;
    draw_text(_f.text_2, panel_x + 0x1e, _f.width, 0);
    show_area(panel_x + 0x1e, _f.width, 0x109, 0x14);
}
