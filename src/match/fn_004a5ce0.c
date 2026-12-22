// MATCH: exact
// Oracle function at virtual address 0x004a5ce0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern unsigned char DAT_006515b0;
extern unsigned char DAT_006515bc;
extern unsigned char DAT_006515c8;
extern unsigned char DAT_006515cc;
extern unsigned char DAT_006515d0;
extern unsigned char DAT_00651610;
extern unsigned int page_choice_1;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_00718b38;
extern unsigned char DAT_00718b3c;
extern unsigned char DAT_00718b48;
extern unsigned char DAT_00718b4c;
extern unsigned char DAT_00718b50;
extern unsigned char DAT_00718b54;
extern unsigned char DAT_00718b58;
extern char s__d____00718b40[];
int redraw_text(unsigned int text, int x, int y, unsigned int width, unsigned int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);
int restore_area(int x, int y, int width, int height);
int FUN_004a6300();
int FUN_004a7600(int param_1);
int FUN_004a76f0(int param_1);
int sprintf();
int strcpy();

void FUN_004a5ce0(int driver, int redraw)
{
#pragma pack(push, 1)
    struct {
        char *ptr_40;
        char *ptr_3c;
        char *ptr_38;
        int y;
        int x;
        unsigned int x_2;
        unsigned int value;
        char text [32];
        int maximum;
    } _f;
#pragma pack(pop)

    _f.x = 0x78;
    if (4 <= driver) {
        if (6 <= driver) {
            _f.y = driver * 0x14 + 0xa0;
        }
        else {
            _f.y = driver * 0x14 + 0x82;
        }
    }
    else {
        _f.y = driver * 0x14 + 100;
    }
    restore_area(_f.x + 0xa0, _f.y, 0x36, 0x10);
    if (driver == 6) {
        _f.value = (unsigned int)(unsigned char)(&DAT_00651610)[page_choice_1 * 0x62];
        _f.maximum = 4;
    }
    else {
        _f.value = (unsigned int)*(short *)(&DAT_006515b0 + driver * 2 + page_choice_1 * 0x62);
        _f.maximum = (int)*(short *)(&DAT_006515bc + driver * 2 + page_choice_1 * 0x62);
    }
    draw_bar(_f.x, _f.y, 100, 0x10, _f.value, _f.maximum, 4);
    text_colour = 0xb;
    if (driver == 6) {
        LoadStringA(app_instance, _f.value + 600, &text_buffer, 0xff);
        _f.ptr_38 = &text_buffer;
        strcpy(_f.text, _f.ptr_38);
        redraw_text(_f.text, _f.x + 0x9b, _f.y, 0x28, 0);
    }
    else if (driver < 5) {
        sprintf(_f.text, &DAT_00718b38,
            (int)*(short *)(&DAT_006515b0 + driver * 2 + page_choice_1 * 0x62));
        _f.x_2 = redraw_text(_f.text, _f.x + 0x9b, _f.y, 0x28, 0);
        text_colour = 100;
        LoadStringA(app_instance, 0x1c1b, &text_buffer, 0xff);
        _f.ptr_3c = &text_buffer;
        _f.x_2 = redraw_text(_f.ptr_3c, _f.x_2, _f.y, 0x28, 0);
        text_colour = 0xb;
        sprintf(_f.text, &DAT_00718b3c,
            (int)*(short *)(&DAT_006515bc + driver * 2 + page_choice_1 * 0x62));
        redraw_text(_f.text, _f.x_2, _f.y, 0x28, 0);
    }
    else if (driver == 5) {
        sprintf(_f.text, s__d____00718b40, (int)*(short *)(&DAT_006515b0 + driver * 2 + page_choice_1 * 0x62));
        redraw_text(_f.text, _f.x + 0x9b, _f.y, 0x28, 0);
    }
    if (driver < 4) {
        FUN_004a6300(&DAT_00718b48,
            (int)*(short *)(&DAT_006515b0 + driver * 2 + page_choice_1 * 0x62) *
            *(int *)(&DAT_006515c8 + page_choice_1 * 0x62), _f.x + 0xd7, _f.y, 0x3c, 0);
    }
    else if (driver == 4) {
        FUN_004a6300(&DAT_00718b4c,
            (int)*(short *)(&DAT_006515b0 + driver * 2 + page_choice_1 * 0x62) *
            *(int *)(&DAT_006515cc + page_choice_1 * 0x62), _f.x + 0xd7, _f.y, 0x3c, 0);
    }
    else if (driver == 5) {
        FUN_004a6300(&DAT_00718b50,
            (int)*(short *)(&DAT_006515b0 + driver * 2 + page_choice_1 * 0x62) *
            *(int *)(&DAT_006515d0 + page_choice_1 * 0x62), _f.x + 0xd7, _f.y, 0x3c, 0);
    }
    else if (driver == 6) {
        FUN_004a6300(&DAT_00718b54, FUN_004a76f0(page_choice_1), _f.x + 0xd7, _f.y, 0x3c, 0);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c1c, &text_buffer, 0xff);
    _f.ptr_40 = &text_buffer;
    _f.x_2 = redraw_text(_f.ptr_40, 0x1e, 0x133, 0x82, 0);
    text_colour = 0xb;
    FUN_004a6300(&DAT_00718b58, FUN_004a7600(page_choice_1), _f.x_2, 0x133, 0x3c, 0);
    if (redraw != 0) {
        show_area(_f.x, _f.y, 0x140, 0x11);
        show_area(_f.x + 0x64, _f.y, 0xdc, 0x28);
        show_area(0x1e, 0x136, 0x6e, 0x11);
    }
}
