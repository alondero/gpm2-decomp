// MATCH: exact
// Oracle function at virtual address 0x0045b1e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_0069f16c;
extern char DAT_006b2250;
extern char DAT_006b2254;
extern int panel_y;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int panel_x;
extern int app_instance;
extern char DAT_00717998;
extern unsigned char s_str_00718770[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004568d0(int param_1);
int FUN_0045b510(int param_1, int param_2, int param_3);
unsigned char * FUN_0045b630(int param_1, int param_2, unsigned int param_3, int param_4, unsigned int *param_5);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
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
        int iVar2;
        int val;
        int width;
        int sVar1;
        unsigned char local_5c [4];
        char *local_58;
        unsigned char local_54;
        char pad [39];
        char local_2c [40];
    } _f;
#pragma pack(pop)

    _f.width = 0x15c;
    FUN_00427b70(panel_x + 0x1e, 0x15d, 0x109, 0x10, 0x3f);
    LoadStringA(app_instance, 0x1a4c, &text_buffer, 0xff);
    _f.text = &text_buffer;
    draw_panel_text(_f.text, 0x14, 0x17f - panel_y, 0, 0xb);
    switch (param_1) {
    case 0:
        LoadStringA(app_instance, 0x1a4d, &text_buffer, 0xff);
        _f.text2 = &text_buffer;
        strcpy(_f.local_2c, _f.text2);
        _f.local_54 = 0;
        break;
    default:
        _f.local_58 = (char *)FUN_0045b630(DAT_0069c994, DAT_0069c998, DAT_0069c99c, param_1 - 2, _f.local_5c);
        if (*_f.local_58 != '-') {
            _f.iVar2 = param_1 - 2;
            param_1 = (unsigned int)(unsigned char)*(&(&DAT_0069f16c)[(DAT_0069c994 * 926 << 2) + _f.iVar2] + DAT_0069c99c * 0x10);
            text_colour = 0xe0;
            _f.val = *(int *)(&DAT_006b2250 + (DAT_0069c99c * 0x10 + param_1) * 6);
            if (_f.val == 0) {
                LoadStringA(app_instance, 900, &text_buffer, 0xff);
                _f.format1 = &text_buffer;
                draw_text(_f.format1, panel_x + 0x82, _f.width, 0);
            }
            else {
                FUN_004a61e0(&DAT_00717998, _f.val, panel_x + 0x82, _f.width, 0);
            }
            _f.sVar1 = (int)*(short *)(&DAT_006b2254 + (DAT_0069c99c * 0x10 + param_1) * 6);
            if (DAT_0069c99c == 10) {
                LoadStringA(app_instance, 0x26cd, &text_buffer, 0xff);
                _f.format2 = &text_buffer;
                sprintf(_f.local_2c, _f.format2, FUN_004568d0((unsigned char)s_str_00718770[param_1]), _f.sVar1);
            }
            else {
                LoadStringA(app_instance, 0x1ae1, &text_buffer, 0xff);
                _f.format3 = &text_buffer;
                sprintf(_f.local_2c, _f.format3, FUN_0045b510((int)player_team, DAT_0069c99c, _f.iVar2), _f.sVar1);
            }
            draw_text(_f.local_2c, panel_x + 0xba, _f.width, 0);
        }
        strcpy(_f.local_2c, FUN_0045b630(DAT_0069c994, DAT_0069c998, DAT_0069c99c, param_1, _f.local_5c));
    }
    text_colour = 0x19;
    draw_text(_f.local_2c, panel_x + 0x1e, _f.width, 0);
    show_area(panel_x + 0x1e, _f.width, 0x109, 0x14);
}
