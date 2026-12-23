// MATCH: exact
// Oracle function at virtual address 0x00516dd0.

#include "text.h"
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
    char this_text[100];
    int local_6c;

    ability_2 = mechanics[find_mechanic(page_choice_1)].ability >> 1;
    text_colour = 0xb;
    sprintf((int)this_text, load_text(0x1cb9), *(int *)(component_names + *(unsigned char *)(damaged_components + chosen_repair) * 4));
    draw_panel_text((int)this_text, 0x23, 0x1e, 0, 0xb);
    switch (ability_2) {
    case 0:
        strcpy((int)this_text, load_text(0x899));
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
        sprintf((int)this_text, load_text(0x89a), local_6c / 0xa);
    }
    draw_panel_text((int)this_text, 0x23, 0x2e, 0, 0xb);
    draw_panel_text(load_text(0x1cba), 0x23, 0x3c, 0, 0x64);
}
