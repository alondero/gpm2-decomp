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
extern int sponsor_order;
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
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int text_width();
unsigned char * driver_name(int driver);
int draw_page_background(char background);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int sprintf();
int strcpy();

void draw_drivers_points_page(void)
{
    int rowcount_2;
    int the_row;
    int this_dead;
    char *slot3_2;
    int same_6;
    char *slot2_2;
    int f;
    char *slot5_3;
    char *slot1_2;
    int the_position;
    char text_9[100];
    unsigned int driver_a;
    int local_8;
    int the_xconst;
    char *slot4_3;
    unsigned char this_temp;
    char *slot0_2;

    rowcount_2 = 0;
    same_6 = 0;
    if (races_in_season == 0x10) {
        draw_page_background(0x3b);
    }
    else {
        draw_page_background(0x53);
    }
    text_colour = 0xb;
    if (page_choice_1 == 0) {
        LoadStringA(app_instance, 0x1bbf, &text_buffer, 0xff);
        slot0_2 = &text_buffer;
        sprintf(text_9, slot0_2, (int)current_year);
    }
    else {
        LoadStringA(app_instance, 0x1bc0, &text_buffer, 0xff);
        slot1_2 = &text_buffer;
        sprintf(text_9, slot1_2, (int)current_year);
    }
    draw_aligned_text(text_9, 0x27, 0x37, 10, 0, 0);
    draw_aligned_text(text_9, 0x25, 0x35, 0xe0, 0, 0);
    the_xconst = 0x41;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    slot2_2 = &text_buffer;
    draw_text(slot2_2, the_xconst, 100, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    slot3_2 = &text_buffer;
    draw_text(slot3_2, 0xc9, 100, 0);
    if (page_choice_1 == 0) {
        LoadStringA(app_instance, 0x1bc1, &text_buffer, 0xff);
        slot4_3 = &text_buffer;
        draw_centred_text(slot4_3, 0x1b6, 0x5e, 0);
    }
    else {
        LoadStringA(app_instance, 0x1bc2, &text_buffer, 0xff);
        slot5_3 = &text_buffer;
        draw_centred_text(slot5_3, 0x1b6, 0x5e, 0);
    }
    text_colour = 0xb;
    for (the_row = 1; the_row < (int)(races_in_season + 1); the_row = the_row + 1) {
        sprintf(text_9, &DAT_0071b0c8, the_row);
        draw_text(text_9, (the_row * 0x10 + 0x137) - text_width(text_9, 0), 0x6a, 0);
    }
    for (the_row = page_choice_2[0]; (the_row < page_choice_2[0] + 0x10) && (page_choice_3[0] > the_row);
        the_row = the_row + 1) {
        driver_a = (unsigned int)*(unsigned short *)(&sponsor_order + the_row);
        the_position = (unsigned int)(unsigned short)((unsigned int)(&sponsor_order)[the_row] >> 0x10);
        f = rowcount_2 * 0x10 + 0x78;
        if ((same_6 == 0) || (the_row == page_choice_2[0])) {
            sprintf(text_9, s___2d__0071b0cc, the_position + 1);
        }
        else {
            strcpy(text_9, &DAT_0071b0d4);
        }
        same_6 = (unsigned int)(unsigned short)((&DAT_006b7434)[the_row] >> 0x10) == the_position;
        if ((drivers[driver_a].team < 0xe) &&
            (teams[(unsigned int)drivers[driver_a].team].control == 1)) {
            text_colour = 0xdc;
        }
        else {
            text_colour = 0xb;
        }
        draw_text(text_9, the_xconst, f, 0);
        draw_text(driver_name(driver_a), the_xconst + 0x16, f, 0);
        draw_text(&team_names +
            (unsigned int)teams[(unsigned int)drivers[driver_a].team].name *
            0x14, 0xc9, f, 0);
        for (this_dead = 0, local_8 = 0; local_8 < (int)(unsigned int)races_in_season; local_8 = local_8 + 1) {
            if ((int)race_index <= local_8) {
                strcpy(text_9, &DAT_0071b0d8);
            }
            else {
                if (page_choice_1 == 0) {
                    this_temp = drivers[driver_a].race_points[local_8];
                }
                else {
                    this_temp = drivers[driver_a].result[local_8] + 1;
                }
                sprintf(text_9, &DAT_0071b0dc, (unsigned int)this_temp);
                this_temp = drivers[driver_a].result[local_8] + 1;
                if ((this_temp == 0) || (this_temp == 0x100)) {
                    strcpy(text_9, &DAT_0071b0e0);
                }
            }
            draw_text(text_9, (local_8 * 0x10 + 0x147) - text_width(text_9, 0), f, 0);
        }
        rowcount_2 = rowcount_2 + 1;
    }
}
