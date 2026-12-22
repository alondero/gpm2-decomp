// MATCH: exact
// Oracle function at virtual address 0x00517fd0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char weather_now;
extern unsigned char DAT_006510d0;
extern char target_weather;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern char s_weat_d_pcx_0071c098[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00407da0(unsigned int param_1, int param_2, unsigned int param_3, int param_4, unsigned int param_5);
int draw_bevel(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, int param_7);
int load_backdrop(char *param_1, unsigned int param_2);
int activate_window(int param_1);
int sprintf();

void draw_tv_report_panel(void)
{
#pragma pack(push, 1)
    struct {
        int iVar1;
        char local_80 [20];
        int local_6c;
        int local_68 [25];
    } _f;
#pragma pack(pop)

    _f.local_68[0] = 0;
    _f.local_68[1] = 0;
    _f.local_68[2] = 1;
    _f.local_68[3] = 1;
    _f.local_68[4] = 1;
    _f.local_68[5] = 0;
    _f.local_68[6] = 0;
    _f.local_68[7] = 1;
    _f.local_68[8] = 1;
    _f.local_68[9] = 1;
    _f.local_68[10] = 3;
    _f.local_68[0xb] = 3;
    _f.local_68[0xc] = 2;
    _f.local_68[0xd] = 2;
    _f.local_68[0xe] = 2;
    _f.local_68[0xf] = 3;
    _f.local_68[0x10] = 3;
    _f.local_68[0x11] = 2;
    _f.local_68[0x12] = 2;
    _f.local_68[0x13] = 2;
    _f.local_68[0x14] = 3;
    _f.local_68[0x15] = 3;
    _f.local_68[0x16] = 2;
    _f.local_68[0x17] = 2;
    _f.local_68[0x18] = 2;
    activate_window(0);
    switch ((int)(unsigned char)DAT_006510d0) {
    case 0x14:
        text_colour = 0xb;
        sprintf(_f.local_80, s_weat_d_pcx_0071c098, target_weather + 1);
        load_backdrop(_f.local_80, 0x34);
        _f.local_6c = 0x102;
        FUN_00407da0(0x9d, _f.local_6c, 0x13d, _f.local_6c + 0x10, 0x19);
        draw_bevel(0x9d, _f.local_6c, 0x13d, _f.local_6c + 0x10, 0xb, 0xb, 0);
        text_colour = 0xb;
        LoadStringA((&app_instance)[0], (_f.local_68 + ((int)weather_now + 0))[(int)target_weather * 5] + 0x26b6, &text_buffer,
            0xff);
        _f.iVar1 = (int)&text_buffer;
        draw_text(_f.iVar1, 0xa0, _f.local_6c + 1, 0);
        break;
    }
}
