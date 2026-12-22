// MATCH: exact
// Oracle function at virtual address 0x004f05b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int sprintf();

void FUN_004f05b0(int param_1, unsigned int text, unsigned int param_3)
{
#pragma pack(push, 1)
    struct {
        char * text;
        char * text_2;
        char * format;
        char * text_3;
        char * text_4;
        char * text_5;
        unsigned int x;
        char text_6 [200];
        unsigned int x_2;
        int y;
    } _f;
#pragma pack(pop)

    _f.x_2 = 0x1e;
    _f.y = 0x148;
    text_colour = 0xb;
    LoadStringA(app_instance, 0x22e4, &text_buffer, 0xff);
    _f.text_5 = &text_buffer;
    draw_text(_f.text_5, _f.x_2, _f.y, 0);
    text_colour = 0xdc;
    if (param_1 != -1) {
        _f.y = _f.y + 0x10;
        LoadStringA(app_instance, 0x22e6, &text_buffer, 0xff);
        _f.text_4 = &text_buffer;
        _f.x = draw_text(_f.text_4, _f.x_2, _f.y, 0);
        text_colour = 0xb;
        draw_text(text, _f.x, _f.y, 0);
        text_colour = 0xdc;
        _f.y = _f.y + 0x10;
        LoadStringA(app_instance, 0x22e7, &text_buffer, 0xff);
        _f.text_3 = &text_buffer;
        _f.x = draw_text(_f.text_3, _f.x_2, _f.y, 0);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x22e8, &text_buffer, 0xff);
        _f.format = &text_buffer;
        sprintf(_f.text_6, _f.format, param_3);
        draw_text(_f.text_6, _f.x, _f.y, 0);
    }
    else {
        _f.y = _f.y + 0x10;
        LoadStringA(app_instance, 0x22e6, &text_buffer, 0xff);
        _f.text_2 = &text_buffer;
        _f.x = draw_text(_f.text_2, _f.x_2, _f.y, 0);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x22e9, &text_buffer, 0xff);
        _f.text = &text_buffer;
        draw_text(_f.text, _f.x, _f.y, 0);
    }
}
