// MATCH: exact
// Oracle function at virtual address 0x00516dd0.

#include "staff.h"

extern int page_choice_1;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char damaged_components[];
extern char repair_times[];
extern int chosen_repair;
extern char component_names[];
extern int draw_panel_text();
extern int find_mechanic();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcpy();

void draw_pit_repair_panel(void)
{
    int ability_2;
    int format_8;
    int the_text;
    char this_text[100];
    int this_format;
    int local_6c;
    int text;

    ability_2 = mechanics[find_mechanic(page_choice_1)].ability >> 1;
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1cb9, (int)text_buffer, 0xff);
    format_8 = (int)text_buffer;
    sprintf((int)this_text, format_8, *(int *)(component_names + *(unsigned char *)(damaged_components + chosen_repair) * 4));
    draw_panel_text((int)this_text, 0x23, 0x1e, 0, 0xb);
    switch (ability_2) {
    case 0:
        LoadStringA(app_instance, 0x899, (int)text_buffer, 0xff);
        text = (int)text_buffer;
        strcpy((int)this_text, text);
        break;
    case 1:
        local_6c = *(unsigned short *)(repair_times + chosen_repair * 2) * rand() / 0x7fff;
        break;
    case 2:
        local_6c = *(unsigned short *)(repair_times + chosen_repair * 2) - 0x64 + rand() * 0xc8 / 0x7fff;
        break;
    case 3:
        local_6c = *(unsigned short *)(repair_times + chosen_repair * 2) - 0x32 + rand() * 0x64 / 0x7fff;
        break;
    default:
        local_6c = *(unsigned short *)(repair_times + chosen_repair * 2);
        break;
    }
    if (local_6c <= 0) {
        local_6c = -local_6c;
    }
    if (local_6c < 0x64) {
        local_6c = 0x64;
    }
    if (ability_2 != 0) {
        LoadStringA(app_instance, 0x89a, (int)text_buffer, 0xff);
        this_format = (int)text_buffer;
        sprintf((int)this_text, this_format, local_6c / 0xa);
    }
    draw_panel_text((int)this_text, 0x23, 0x2e, 0, 0xb);
    LoadStringA(app_instance, 0x1cba, (int)text_buffer, 0xff);
    the_text = (int)text_buffer;
    draw_panel_text(the_text, 0x23, 0x3c, 0, 0x64);
}
