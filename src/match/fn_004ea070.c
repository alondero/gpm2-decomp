// MATCH: exact
// Oracle function at virtual address 0x004ea070.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int page_choice_1;
extern int page_choice_2[];
extern int page_choice_3[];
extern unsigned char races_in_season;
extern char team_names;
extern short race_index;
extern int DAT_006b7430;
extern unsigned int DAT_006b7434;
extern unsigned char text_buffer;
extern char text_colour;
extern int app_instance;
extern short current_year;
extern char DAT_0071b0c8;
extern char DAT_0071b0d4;
extern char DAT_0071b0d8;
extern char DAT_0071b0dc;
extern char DAT_0071b0e0;
extern char s___2d__0071b0cc[];
int draw_text();
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int text_width();
unsigned char * driver_name(int param_1);
int draw_page_background(char param_1);
int draw_aligned_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int sprintf();
int strcpy();

void draw_drivers_points_page(void)
{
#pragma pack(push, 1)
    struct {
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int rowcount;
        int row;
        int y;
        int same;
        int xconst;
        unsigned char temp;
        unsigned char pad[3];
        int dead;
        int position;
        char text [100];
        unsigned int local_c;
        int local_8;
    } fr;
#pragma pack(pop)

    fr.rowcount = 0;
    fr.same = 0;
    if (races_in_season == 0x10) {
        draw_page_background(0x3b);
    }
    else {
        draw_page_background(0x53);
    }
    text_colour = 0xb;
    if (page_choice_1 == 0) {
        LoadStringA(app_instance, 0x1bbf, &text_buffer, 0xff);
        fr.slot0 = &text_buffer;
        sprintf(fr.text, fr.slot0, (int)current_year);
    }
    else {
        LoadStringA(app_instance, 0x1bc0, &text_buffer, 0xff);
        fr.slot1 = &text_buffer;
        sprintf(fr.text, fr.slot1, (int)current_year);
    }
    draw_aligned_text(fr.text, 0x27, 0x37, 10, 0, 0);
    draw_aligned_text(fr.text, 0x25, 0x35, 0xe0, 0, 0);
    fr.xconst = 0x41;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    fr.slot2 = &text_buffer;
    draw_text(fr.slot2, fr.xconst, 100, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    fr.slot3 = &text_buffer;
    draw_text(fr.slot3, 0xc9, 100, 0);
    if (page_choice_1 == 0) {
        LoadStringA(app_instance, 0x1bc1, &text_buffer, 0xff);
        fr.slot4 = &text_buffer;
        draw_centred_text(fr.slot4, 0x1b6, 0x5e, 0);
    }
    else {
        LoadStringA(app_instance, 0x1bc2, &text_buffer, 0xff);
        fr.slot5 = &text_buffer;
        draw_centred_text(fr.slot5, 0x1b6, 0x5e, 0);
    }
    text_colour = 0xb;
    for (fr.row = 1; fr.row < (int)(races_in_season + 1); fr.row = fr.row + 1) {
        sprintf(fr.text, &DAT_0071b0c8, fr.row);
        draw_text(fr.text, (fr.row * 0x10 + 0x137) - text_width(fr.text, 0), 0x6a, 0);
    }
    for (fr.row = page_choice_2[0]; (fr.row < page_choice_2[0] + 0x10) && (page_choice_3[0] > fr.row);
        fr.row = fr.row + 1) {
        fr.local_c = (unsigned int)*(unsigned short *)(&DAT_006b7430 + fr.row);
        fr.position = (unsigned int)(unsigned short)((unsigned int)(&DAT_006b7430)[fr.row] >> 0x10);
        fr.y = fr.rowcount * 0x10 + 0x78;
        if ((fr.same == 0) || (fr.row == (page_choice_2[0] + 0))) {
            sprintf(fr.text, s___2d__0071b0cc, fr.position + 1);
        }
        else {
            strcpy(fr.text, &DAT_0071b0d4);
        }
        fr.same = (unsigned int)(unsigned short)((&DAT_006b7434)[fr.row] >> 0x10) == fr.position;
        if ((drivers[fr.local_c].team < 0xe) &&
            (teams[(unsigned int)drivers[fr.local_c].team].control == 1)) {
            text_colour = 0xdc;
        }
        else {
            text_colour = 0xb;
        }
        draw_text(fr.text, fr.xconst, fr.y, 0);
        draw_text(driver_name(fr.local_c), fr.xconst + 0x16, fr.y, 0);
        draw_text(&team_names +
            (unsigned int)teams[(unsigned int)drivers[fr.local_c].team].name *
            0x14, 0xc9, fr.y, 0);
        for (fr.dead = 0, fr.local_8 = 0; fr.local_8 < (int)(unsigned int)races_in_season; fr.local_8 = fr.local_8 + 1) {
            if ((int)race_index <= fr.local_8) {
                strcpy(fr.text, &DAT_0071b0d8);
            }
            else {
                if (page_choice_1 == 0) {
                    fr.temp = drivers[fr.local_c].race_points[fr.local_8];
                }
                else {
                    fr.temp = drivers[fr.local_c].result[fr.local_8] + 1;
                }
                sprintf(fr.text, &DAT_0071b0dc, (unsigned int)fr.temp);
                fr.temp = drivers[fr.local_c].result[fr.local_8] + 1;
                if ((fr.temp == 0) || (fr.temp == 0x100)) {
                    strcpy(fr.text, &DAT_0071b0e0);
                }
            }
            draw_text(fr.text, (fr.local_8 * 0x10 + 0x147) - text_width(fr.text, 0), fr.y, 0);
        }
        fr.rowcount = fr.rowcount + 1;
    }
}
