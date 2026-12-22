// MATCH: exact
// Oracle function at virtual address 0x00475b50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int DAT_00692fd4;
extern int DAT_00693014;
extern int DAT_0069c994;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int graphics_buffer;
extern int app_instance;
extern unsigned char *PTR_s_Active_Suspension_0071e6f8;
extern int _DAT_00692fd0;
extern int _DAT_00693010;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00475ec0(int param_1, int param_2, unsigned char param_3);
int FUN_00476520(int param_1);

void FUN_00475b50(void)
{
#pragma pack(push, 1)
    struct {
        char * slot7;
        char * slot6;
        char * slot3;
        char * slot2;
        char * slot5;
        char * slot4;
        char * slot1;
        char * slot0;
        int local_c;
        int iVar1;
    } _f;
#pragma pack(pop)

    text_colour = 0xb;
    switch (DAT_0069c994) {
    case 0:
        FUN_0040bd30(0x14);
        LoadStringA(app_instance, 0x17f2, &text_buffer, 0xff);
        _f.slot0 = &text_buffer;
        draw_text(_f.slot0, 0x1e, 0x40, 6);
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x17f3, &text_buffer, 0xff);
        _f.slot1 = &text_buffer;
        _f.iVar1 = draw_text(_f.slot1, 0x1e, 0x5a, 0);
        DAT_00692fd4 = 0xf;
        DAT_00693014 = 0x13;
        break;
    case 2:
        FUN_0040bd30(0x15);
        LoadStringA(app_instance, 0x17f4, &text_buffer, 0xff);
        _f.slot4 = &text_buffer;
        draw_text(_f.slot4, 0x1e, 0x40, 6);
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x17f5, &text_buffer, 0xff);
        _f.slot5 = &text_buffer;
        _f.iVar1 = draw_text(_f.slot5, 0x1e, 0x5a, 0);
        DAT_00692fd4 = 0x13;
        DAT_00693014 = 0x11;
        break;
    case 1:
        FUN_0040bd30(0x16);
        LoadStringA(app_instance, 0x17f6, &text_buffer, 0xff);
        _f.slot2 = &text_buffer;
        draw_text(_f.slot2, 0x1e, 0x40, 6);
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x17f7, &text_buffer, 0xff);
        _f.slot3 = &text_buffer;
        _f.iVar1 = draw_text(_f.slot3, 0x1e, 0x5a, 0);
        DAT_00692fd4 = 0x11;
        DAT_00693014 = 0xf;
        break;
    }
    _DAT_00692fd0 = DAT_00692fd4 - 1;
    _DAT_00693010 = DAT_00693014 - 1;
    LoadStringA(app_instance, 0x17f8, &text_buffer, 0xff);
    _f.slot6 = &text_buffer;
    draw_text(_f.slot6, 0x1e, 0x6a, 0);
    LoadStringA(app_instance, 0x17f9, &text_buffer, 0xff);
    _f.slot7 = &text_buffer;
    draw_text(_f.slot7, 0x1e, 0x7a, 0);
    for (_f.local_c = 0; _f.local_c < teams[player_team].line_share[DAT_0069c994].active_lines
        ; _f.local_c = _f.local_c + 1) {
        FUN_00475ec0(_f.local_c, 0, 0);
        text_colour = 100;
        draw_text((&PTR_s_Active_Suspension_0071e6f8)[_f.local_c], 0x32, _f.local_c * 0x14 + 0x82, 0);
        draw_picture(teams[player_team].line_progress[_f.local_c] / 0xb, 0x1e,
            _f.local_c * 0x14 + 0x7e, 0x10, 0x10, graphics_buffer);
    }
    FUN_00476520(0);
}
