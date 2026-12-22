// MATCH: exact
// Oracle function at virtual address 0x00478860.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "team.h"

extern int page_choice_2;
extern unsigned char text_buffer;
extern short player_team;
extern char text_colour;
extern int page_button_pictures;
extern int app_instance;
extern unsigned char *PTR_s_Active_Suspension_0071e6f8;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_page_background(char param_1);
int upper_case(unsigned char *param_1);
int FUN_00475ec0(int param_1, int param_2, unsigned char param_3);
int FUN_00476390(int param_1, int param_2);
int sprintf();
int strcpy();

void draw_research_project_page(void)
{
    struct {
        char *slot9;
        char *slot8;
        char *slot7;
        char *slot6;
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int local_e8;
        unsigned int local_e4;
        unsigned int local_e0;
        int local_dc;
        int local_d8;
        int iVar1;
        char local_d0 [200];
        unsigned int local_8;
    } fr;

    draw_page_background(0x14);
    strcpy(fr.local_d0, (&PTR_s_Active_Suspension_0071e6f8)[page_choice_2]);
    upper_case(fr.local_d0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x17ed, &text_buffer, 0xff);
    fr.slot0 = &text_buffer;
    fr.local_d8 = draw_text(fr.slot0, 0x28, 0x32, 4) + 10;
    draw_text(fr.local_d0, fr.local_d8, 0x32, 6);
    text_colour = 0xdc;
    if (teams[player_team].line_progress[page_choice_2] == 'd') {
        LoadStringA(app_instance, 0x26c5, &text_buffer, 0xff);
        fr.slot1 = &text_buffer;
        sprintf(fr.local_d0, fr.slot1);
    }
    else {
        LoadStringA(app_instance, 0x26c2, &text_buffer, 0xff);
        fr.slot2 = &text_buffer;
        sprintf(fr.local_d0, fr.slot2,
            teams[player_team].line_progress[page_choice_2] / 10 + 1);
    }
    draw_text(fr.local_d0, 0x28, 0x52, 0);
    LoadStringA(app_instance, 0x26c7, &text_buffer, 0xff);
    fr.slot3 = &text_buffer;
    draw_text(fr.slot3, 0x82, 0xe1, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x26c3, &text_buffer, 0xff);
    fr.slot4 = &text_buffer;
    draw_text(fr.slot4, 0x82, 0x6e, 0);
    for (fr.local_e8 = 0; fr.local_e8 < 3; fr.local_e8 = fr.local_e8 + 1) {
        FUN_00475ec0(page_choice_2, fr.local_e8, 0);
        text_colour = 0xb;
        LoadStringA(app_instance, fr.local_e8 + 0x26bf, &text_buffer, 0xff);
        fr.slot5 = &text_buffer;
        draw_text(fr.slot5, 0x28, fr.local_e8 * 0x14 + 0x82, 0);
        if (teams[player_team].line_progress[page_choice_2] == 'd') {
            LoadStringA(app_instance, 0x23a5, &text_buffer, 0xff);
            fr.slot6 = &text_buffer;
            draw_centred_text(fr.slot6, 0xb4, fr.local_e8 * 0x14 + 0x83, 0);
        }
    }
    fr.local_d8 = 0x82;
    fr.local_dc = 0xf2;
    for (fr.local_e8 = 0; fr.local_e8 < 3; fr.local_e8 = fr.local_e8 + 1, fr.local_dc = fr.local_dc + 0x14) {
        fr.local_d8 = 0x82;
        text_colour = 0xb;
        LoadStringA(app_instance, fr.local_e8 + 0x26bf, &text_buffer, 0xff);
        fr.slot7 = &text_buffer;
        draw_text(fr.slot7, 0x28, fr.local_dc + 2, 0);
        fr.local_8 = ((unsigned int *)(&teams[player_team].line_needed[page_choice_2]))[fr.local_e8];
        fr.iVar1 = ((int *)(&teams[player_team].line_done[page_choice_2]))[fr.local_e8];
        if (fr.local_8 == 0) {
            fr.local_e4 = 0;
        }
        else {
            fr.local_e4 = (unsigned int)(fr.iVar1 * 100) / fr.local_8;
        }
        fr.local_e4 = fr.local_e4 >= 100 ? 100 : fr.local_e4;
        if (fr.local_e4 == 0) {
            LoadStringA(app_instance, 0x26c8, &text_buffer, 0xff);
            fr.slot8 = &text_buffer;
            draw_text(fr.slot8, 0x82, fr.local_dc + 2, 0);
        }
        else if (fr.local_e4 <= 0) {
            LoadStringA(app_instance, 0x26c9, &text_buffer, 0xff);
            fr.slot9 = &text_buffer;
            draw_text(fr.slot9, 0x82, fr.local_dc + 2, 0);
        }
        else {
            fr.local_e4 = fr.local_e4 / 10;
        }
        for (fr.local_e0 = 0; (int)fr.local_e0 < ((int)fr.local_e4 + 0); fr.local_e0 = fr.local_e0 + 1) {
            if ((fr.local_e0 & 1) != 0) {
                draw_picture(fr.local_e8 + 1, fr.local_d8, fr.local_dc, 0x14, 0x14, page_button_pictures);
                fr.local_d8 = fr.local_d8 + 0x14;
            }
            else {
                draw_picture(fr.local_e8 + 4, fr.local_d8, fr.local_dc, 0x14, 0x14, page_button_pictures);
            }
        }
    }
    FUN_00476390(0, 0);
    FUN_00476390(1, 0);
    FUN_00476390(2, 0);
}
