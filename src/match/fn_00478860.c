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
int draw_text(unsigned char *text, int x, int y, int font);
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int upper_case(unsigned char *text);
int FUN_00475ec0(int param_1, int role, unsigned char param_3);
int FUN_00476390(int role, int redraw);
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
        int i;
        unsigned int local_e4;
        unsigned int j;
        int y;
        int x;
        int iVar1;
        char text [200];
        unsigned int local_8;
    } fr;

    draw_page_background(0x14);
    strcpy(fr.text, (&PTR_s_Active_Suspension_0071e6f8)[page_choice_2]);
    upper_case(fr.text);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x17ed, &text_buffer, 0xff);
    fr.slot0 = &text_buffer;
    fr.x = draw_text(fr.slot0, 0x28, 0x32, 4) + 10;
    draw_text(fr.text, fr.x, 0x32, 6);
    text_colour = 0xdc;
    if (teams[player_team].line_progress[page_choice_2] == 'd') {
        LoadStringA(app_instance, 0x26c5, &text_buffer, 0xff);
        fr.slot1 = &text_buffer;
        sprintf(fr.text, fr.slot1);
    }
    else {
        LoadStringA(app_instance, 0x26c2, &text_buffer, 0xff);
        fr.slot2 = &text_buffer;
        sprintf(fr.text, fr.slot2,
            teams[player_team].line_progress[page_choice_2] / 10 + 1);
    }
    draw_text(fr.text, 0x28, 0x52, 0);
    LoadStringA(app_instance, 0x26c7, &text_buffer, 0xff);
    fr.slot3 = &text_buffer;
    draw_text(fr.slot3, 0x82, 0xe1, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x26c3, &text_buffer, 0xff);
    fr.slot4 = &text_buffer;
    draw_text(fr.slot4, 0x82, 0x6e, 0);
    for (fr.i = 0; fr.i < 3; fr.i = fr.i + 1) {
        FUN_00475ec0(page_choice_2, fr.i, 0);
        text_colour = 0xb;
        LoadStringA(app_instance, fr.i + 0x26bf, &text_buffer, 0xff);
        fr.slot5 = &text_buffer;
        draw_text(fr.slot5, 0x28, fr.i * 0x14 + 0x82, 0);
        if (teams[player_team].line_progress[page_choice_2] == 'd') {
            LoadStringA(app_instance, 0x23a5, &text_buffer, 0xff);
            fr.slot6 = &text_buffer;
            draw_centred_text(fr.slot6, 0xb4, fr.i * 0x14 + 0x83, 0);
        }
    }
    fr.x = 0x82;
    fr.y = 0xf2;
    for (fr.i = 0; fr.i < 3; fr.i = fr.i + 1, fr.y = fr.y + 0x14) {
        fr.x = 0x82;
        text_colour = 0xb;
        LoadStringA(app_instance, fr.i + 0x26bf, &text_buffer, 0xff);
        fr.slot7 = &text_buffer;
        draw_text(fr.slot7, 0x28, fr.y + 2, 0);
        fr.local_8 = ((unsigned int *)(&teams[player_team].line_needed[page_choice_2]))[fr.i];
        fr.iVar1 = ((int *)(&teams[player_team].line_done[page_choice_2]))[fr.i];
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
            draw_text(fr.slot8, 0x82, fr.y + 2, 0);
        }
        else if (fr.local_e4 <= 0) {
            LoadStringA(app_instance, 0x26c9, &text_buffer, 0xff);
            fr.slot9 = &text_buffer;
            draw_text(fr.slot9, 0x82, fr.y + 2, 0);
        }
        else {
            fr.local_e4 = fr.local_e4 / 10;
        }
        for (fr.j = 0; (int)fr.j < ((int)fr.local_e4 + 0); fr.j = fr.j + 1) {
            if ((fr.j & 1) != 0) {
                draw_picture(fr.i + 1, fr.x, fr.y, 0x14, 0x14, page_button_pictures);
                fr.x = fr.x + 0x14;
            }
            else {
                draw_picture(fr.i + 4, fr.x, fr.y, 0x14, 0x14, page_button_pictures);
            }
        }
    }
    FUN_00476390(0, 0);
    FUN_00476390(1, 0);
    FUN_00476390(2, 0);
}
