// MATCH: exact
// Oracle function at virtual address 0x004e9160.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int page_choice_2;
extern int page_choice_3;
extern unsigned char team_names;
extern short race_index;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb5a;
extern unsigned int sponsor_order;
extern unsigned int DAT_006b7434;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern short current_year;
extern unsigned char DAT_0071b074;
extern unsigned char DAT_0071b078;
extern char s___2d__0071b06c[];
int draw_text();
int draw_centred_text();
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int load_helmet(unsigned int driver);
int sprintf();
int strcpy();

void draw_drivers_championship_page(void)
{
    int index_3;
    char *slot6_4;
    unsigned int same_high_4;
    char *slot5_4;
    char *slot3_3;
    char *slot1_2;
    unsigned int the_driver;
    int the_limit;
    int i;
    char *slot0_2;
    int j;
    unsigned int high_3;
    char the_text[100];
    int row_l;
    char *slot7_5;
    char *slot2_3;
    char *slot4_4;

    index_3 = 0;
    row_l = 0;
    draw_page_background(0x23);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1bbc, &text_buffer, 0xff);
    slot0_2 = &text_buffer;
    sprintf(the_text, slot0_2, (int)current_year);
    draw_aligned_text(the_text, 0x27, 0x37, 10, 0, 0);
    draw_aligned_text(the_text, 0x25, 0x35, 0xe0, 0, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    slot1_2 = &text_buffer;
    draw_text(slot1_2, 0xac, 100, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    slot2_3 = &text_buffer;
    draw_text(slot2_3, 0x14f, 100, 0);
    LoadStringA(app_instance, 0x1197, &text_buffer, 0xff);
    slot3_3 = &text_buffer;
    draw_text(slot3_3, 0x1b8, 100, 0);
    text_colour = 0xb;
    the_limit = page_choice_3 <= page_choice_2 + 0x10 ? page_choice_3 : page_choice_2 + 0x10;
    for (index_3 = page_choice_2; index_3 < the_limit; index_3 = index_3 + 1) {
        the_driver = (unsigned int)(unsigned short)(&sponsor_order)[index_3];
        high_3 = (unsigned int)(unsigned short)((&sponsor_order)[index_3] >> 0x10);
        i = 0xac;
        j = row_l * 0x10 + 0x74;
        if ((same_high_4 == 0) || (page_choice_2 == index_3)) {
            sprintf(the_text, s___2d__0071b06c, high_3 + 1);
        }
        else {
            strcpy(the_text, &DAT_0071b074);
        }
        same_high_4 = (unsigned int)((unsigned int)(unsigned short)((&DAT_006b7434)[index_3] >> 0x10) == high_3);
        if ((drivers[the_driver].team < 0xe) &&
            (teams[(unsigned int)drivers[the_driver].team].control == 1)) {
            text_colour = 0xdc;
        }
        else {
            text_colour = 0xb;
        }
        draw_text(the_text, i, j, 0);
        draw_text(driver_name(the_driver), 0xc3, j, 0);
        if (drivers[the_driver].team == 14) {
            LoadStringA(app_instance, 0x22f9, &text_buffer, 0xff);
            slot4_4 = &text_buffer;
            draw_text(slot4_4, 0x14f, j, 0);
        }
        else {
            draw_text(&team_names +
                (unsigned int)teams[(unsigned int)drivers[the_driver].team].name
                * 0x14, 0x14f, j, 0);
        }
        sprintf(the_text, &DAT_0071b078, (unsigned int)drivers[the_driver].season_points);
        draw_text(the_text, 0x1c2, j, 0);
        row_l = row_l + 1;
    }
    if (race_index != 0) {
        the_driver = (unsigned int)(unsigned short)sponsor_order;
        row_l = the_driver;
        load_helmet(the_driver);
        draw_picture(0, 0x48, 0x8c, 0x40, 0x40, scratch_buffer);
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x2770, &text_buffer, 0xff);
        slot5_4 = &text_buffer;
        draw_centred_text(slot5_4, 0x66, 0xd2, 3);
        draw_centred_text(driver_name(the_driver), 0x66, 0xe6, 0);
        the_driver = (unsigned int)(unsigned short)DAT_006b7434;
        load_helmet(the_driver);
        draw_picture(0, 0x204, 0x8c, 0x40, 0x40, scratch_buffer);
        text_colour = 0xdc;
        if (drivers[row_l].season_points == drivers[the_driver].season_points) {
            LoadStringA(app_instance, 0x277f, &text_buffer, 0xff);
            slot6_4 = &text_buffer;
            draw_centred_text(slot6_4, 0x224, 0xd2, 3);
        }
        else {
            LoadStringA(app_instance, 0x2771, &text_buffer, 0xff);
            slot7_5 = &text_buffer;
            draw_centred_text(slot7_5, 0x224, 0xd2, 3);
        }
        draw_centred_text(driver_name(the_driver), 0x224, 0xe6, 0);
    }
}
