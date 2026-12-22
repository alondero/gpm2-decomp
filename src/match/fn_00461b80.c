// MATCH: exact
// Oracle function at virtual address 0x00461b80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int unused_0;
extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int graphics_buffer;
extern int app_instance;
extern unsigned char *PTR_s_Electrical_System_0071d330;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_page_background(char param_1);
int FUN_00461de0(int param_1);
int FUN_00461ed0(int param_1);
int FUN_00462050(int param_1, int param_2);

void FUN_00461b80(void)
{
    struct {
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int iVar1;
        int local_14;
        int local_10;
        int iVar3;
        int local_8;
    } fr;

    fr.local_8 = page_choice_1;
    fr.iVar1 = page_choice_2;
    fr.local_14 = 0;
    if (page_choice_1 == 0) {
        draw_page_background(0x45);
    }
    else {
        draw_page_background(0x41);
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b0d, &text_buffer, 0xff);
    fr.slot0 = &text_buffer;
    fr.iVar3 = draw_text(fr.slot0, 0x1e, 0x41, 4);
    LoadStringA(app_instance, 0x1d66, &text_buffer, 0xff);
    fr.slot1 = &text_buffer;
    draw_text(fr.slot1, fr.iVar3 + 8, 0x41, 6);
    for (fr.local_10 = 0; fr.local_10 < (&fr.iVar1)[0]; fr.local_10 = fr.local_10 + 1, fr.local_8 = fr.local_8 + 1) {
        if ((((fr.local_8 != 8) && (fr.local_8 != 9)) && (fr.local_8 != 10)) && (fr.local_8 != 0x10)) {
            FUN_00462050(fr.local_14, 0);
            text_colour = 100;
            draw_text((&PTR_s_Electrical_System_0071d330)[fr.local_8], 0x32, fr.local_14 * 0x14 + 0x91, 0);
            draw_picture(min(teams[player_team].part_stage[fr.local_8], 9), 0x1e, fr.local_14 * 0x14 + 0x8f, 0x10, 0x10, graphics_buffer);
            fr.local_14 = fr.local_14 + 1;
        }
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1d63, &text_buffer, 0xff);
    fr.slot2 = &text_buffer;
    draw_text(fr.slot2, 0x1e, 0x55, 0);
    LoadStringA(app_instance, 0x1d64, &text_buffer, 0xff);
    fr.slot3 = &text_buffer;
    draw_text(fr.slot3, 0x1e, 0x65, 0);
    LoadStringA(app_instance, 0x1d65, &text_buffer, 0xff);
    fr.slot4 = &text_buffer;
    draw_text(fr.slot4, 0x1e, 0x75, 0);
    FUN_00461de0(0);
    FUN_00461ed0(0);
}
