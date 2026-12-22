// MATCH: exact
// Oracle function at virtual address 0x00516dd0.

#include "staff.h"

extern int page_choice_1;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_0071be80[];
extern char DAT_0071be88[];
extern int DAT_0071be90;
extern char component_names[];
extern int draw_panel_text();
extern int find_mechanic();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcpy();

void draw_pit_repair_panel(void)
{
#pragma pack(push, 1)
    struct {
        int local_7c;
        int local_78;
        int local_74;
        int local_70;
        int local_6c;
        char local_68[100];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = (char)mechanics[find_mechanic(page_choice_1)].ability >> 1;
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1cb9, (int)text_buffer, 0xff);
    _f.local_70 = (int)text_buffer;
    sprintf((int)_f.local_68, _f.local_70, *(int *)(component_names + *(unsigned char *)(DAT_0071be80 + DAT_0071be90) * 4));
    draw_panel_text((int)_f.local_68, 0x23, 0x1e, 0, 0xb);
    switch (_f.local_4) {
    case 0:
        LoadStringA(app_instance, 0x899, (int)text_buffer, 0xff);
        _f.local_74 = (int)text_buffer;
        strcpy((int)_f.local_68, _f.local_74);
        break;
    case 1:
        _f.local_6c = *(unsigned short *)(DAT_0071be88 + DAT_0071be90 * 2) * rand() / 0x7fff;
        break;
    case 2:
        _f.local_6c = *(unsigned short *)(DAT_0071be88 + DAT_0071be90 * 2) - 0x64 + rand() * 0xc8 / 0x7fff;
        break;
    case 3:
        _f.local_6c = *(unsigned short *)(DAT_0071be88 + DAT_0071be90 * 2) - 0x32 + rand() * 0x64 / 0x7fff;
        break;
    default:
        _f.local_6c = *(unsigned short *)(DAT_0071be88 + DAT_0071be90 * 2);
        break;
    }
    if (_f.local_6c <= 0) {
        _f.local_6c = -_f.local_6c;
    }
    if (_f.local_6c < 0x64) {
        _f.local_6c = 0x64;
    }
    if (_f.local_4 != 0) {
        LoadStringA(app_instance, 0x89a, (int)text_buffer, 0xff);
        _f.local_78 = (int)text_buffer;
        sprintf((int)_f.local_68, _f.local_78, _f.local_6c / 0xa);
    }
    draw_panel_text((int)_f.local_68, 0x23, 0x2e, 0, 0xb);
    LoadStringA(app_instance, 0x1cba, (int)text_buffer, 0xff);
    _f.local_7c = (int)text_buffer;
    draw_panel_text(_f.local_7c, 0x23, 0x3c, 0, 0x64);
}
