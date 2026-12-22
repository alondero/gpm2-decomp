// MATCH: exact
// Oracle function at virtual address 0x004f05b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_004f05b0(int param_1, unsigned int param_2, unsigned int param_3)
{
#pragma pack(push, 1)
    struct {
        char * pcache5;
        char * pcache4;
        char * pcache3;
        char * pcache2;
        char * pcache1;
        char * pcache0;
        unsigned int uVar1;
        char local_d4 [200];
        unsigned int local_c;
        int local_8;
    } _f;
#pragma pack(pop)

    _f.local_c = 0x1e;
    _f.local_8 = 0x148;
    text_colour = 0xb;
    LoadStringA(app_instance, 0x22e4, &text_buffer, 0xff);
    _f.pcache0 = &text_buffer;
    draw_text(_f.pcache0, _f.local_c, _f.local_8, 0);
    text_colour = 0xdc;
    if (param_1 != -1) {
        _f.local_8 = _f.local_8 + 0x10;
        LoadStringA(app_instance, 0x22e6, &text_buffer, 0xff);
        _f.pcache1 = &text_buffer;
        _f.uVar1 = draw_text(_f.pcache1, _f.local_c, _f.local_8, 0);
        text_colour = 0xb;
        draw_text(param_2, _f.uVar1, _f.local_8, 0);
        text_colour = 0xdc;
        _f.local_8 = _f.local_8 + 0x10;
        LoadStringA(app_instance, 0x22e7, &text_buffer, 0xff);
        _f.pcache2 = &text_buffer;
        _f.uVar1 = draw_text(_f.pcache2, _f.local_c, _f.local_8, 0);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x22e8, &text_buffer, 0xff);
        _f.pcache3 = &text_buffer;
        sprintf(_f.local_d4, _f.pcache3, param_3);
        draw_text(_f.local_d4, _f.uVar1, _f.local_8, 0);
    }
    else {
        _f.local_8 = _f.local_8 + 0x10;
        LoadStringA(app_instance, 0x22e6, &text_buffer, 0xff);
        _f.pcache4 = &text_buffer;
        _f.uVar1 = draw_text(_f.pcache4, _f.local_c, _f.local_8, 0);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x22e9, &text_buffer, 0xff);
        _f.pcache5 = &text_buffer;
        draw_text(_f.pcache5, _f.uVar1, _f.local_8, 0);
    }
}
