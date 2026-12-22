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
int FUN_004433b0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_bar(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, unsigned char param_7);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int FUN_004a6300();
int FUN_004a7600(int param_1);
int FUN_004a76f0(int param_1);
int sprintf();
int strcpy();

void FUN_004a5ce0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        char *ptr_40;
        char *ptr_3c;
        char *ptr_38;
        int local_38;
        int local_30;
        unsigned int uVar1;
        unsigned int local_2c;
        char local_28 [32];
        int local_8;
    } _f;
#pragma pack(pop)

    _f.local_30 = 0x78;
    if (4 <= param_1) {
        if (6 <= param_1) {
            _f.local_38 = param_1 * 0x14 + 0xa0;
        }
        else {
            _f.local_38 = param_1 * 0x14 + 0x82;
        }
    }
    else {
        _f.local_38 = param_1 * 0x14 + 100;
    }
    restore_area(_f.local_30 + 0xa0, _f.local_38, 0x36, 0x10);
    if (param_1 == 6) {
        _f.local_2c = (unsigned int)(unsigned char)(&DAT_00651610)[page_choice_1 * 0x62];
        _f.local_8 = 4;
    }
    else {
        _f.local_2c = (unsigned int)*(short *)(&DAT_006515b0 + param_1 * 2 + page_choice_1 * 0x62);
        _f.local_8 = (int)*(short *)(&DAT_006515bc + param_1 * 2 + page_choice_1 * 0x62);
    }
    draw_bar(_f.local_30, _f.local_38, 100, 0x10, _f.local_2c, _f.local_8, 4);
    text_colour = 0xb;
    if (param_1 == 6) {
        LoadStringA(app_instance, _f.local_2c + 600, &text_buffer, 0xff);
        _f.ptr_38 = &text_buffer;
        strcpy(_f.local_28, _f.ptr_38);
        FUN_004433b0(_f.local_28, _f.local_30 + 0x9b, _f.local_38, 0x28, 0);
    }
    else if (param_1 < 5) {
        sprintf(_f.local_28, &DAT_00718b38,
            (int)*(short *)(&DAT_006515b0 + param_1 * 2 + page_choice_1 * 0x62));
        _f.uVar1 = FUN_004433b0(_f.local_28, _f.local_30 + 0x9b, _f.local_38, 0x28, 0);
        text_colour = 100;
        LoadStringA(app_instance, 0x1c1b, &text_buffer, 0xff);
        _f.ptr_3c = &text_buffer;
        _f.uVar1 = FUN_004433b0(_f.ptr_3c, _f.uVar1, _f.local_38, 0x28, 0);
        text_colour = 0xb;
        sprintf(_f.local_28, &DAT_00718b3c,
            (int)*(short *)(&DAT_006515bc + param_1 * 2 + page_choice_1 * 0x62));
        FUN_004433b0(_f.local_28, _f.uVar1, _f.local_38, 0x28, 0);
    }
    else if (param_1 == 5) {
        sprintf(_f.local_28, s__d____00718b40, (int)*(short *)(&DAT_006515b0 + param_1 * 2 + page_choice_1 * 0x62));
        FUN_004433b0(_f.local_28, _f.local_30 + 0x9b, _f.local_38, 0x28, 0);
    }
    if (param_1 < 4) {
        FUN_004a6300(&DAT_00718b48,
            (int)*(short *)(&DAT_006515b0 + param_1 * 2 + page_choice_1 * 0x62) *
            *(int *)(&DAT_006515c8 + page_choice_1 * 0x62), _f.local_30 + 0xd7, _f.local_38, 0x3c, 0);
    }
    else if (param_1 == 4) {
        FUN_004a6300(&DAT_00718b4c,
            (int)*(short *)(&DAT_006515b0 + param_1 * 2 + page_choice_1 * 0x62) *
            *(int *)(&DAT_006515cc + page_choice_1 * 0x62), _f.local_30 + 0xd7, _f.local_38, 0x3c, 0);
    }
    else if (param_1 == 5) {
        FUN_004a6300(&DAT_00718b50,
            (int)*(short *)(&DAT_006515b0 + param_1 * 2 + page_choice_1 * 0x62) *
            *(int *)(&DAT_006515d0 + page_choice_1 * 0x62), _f.local_30 + 0xd7, _f.local_38, 0x3c, 0);
    }
    else if (param_1 == 6) {
        FUN_004a6300(&DAT_00718b54, FUN_004a76f0(page_choice_1), _f.local_30 + 0xd7, _f.local_38, 0x3c, 0);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c1c, &text_buffer, 0xff);
    _f.ptr_40 = &text_buffer;
    _f.uVar1 = FUN_004433b0(_f.ptr_40, 0x1e, 0x133, 0x82, 0);
    text_colour = 0xb;
    FUN_004a6300(&DAT_00718b58, FUN_004a7600(page_choice_1), _f.uVar1, 0x133, 0x3c, 0);
    if (param_2 != 0) {
        show_area(_f.local_30, _f.local_38, 0x140, 0x11);
        show_area(_f.local_30 + 0x64, _f.local_38, 0xdc, 0x28);
        show_area(0x1e, 0x136, 0x6e, 0x11);
    }
}
