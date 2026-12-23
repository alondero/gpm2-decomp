// MATCH: exact
// Oracle function at virtual address 0x004e9160.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int page_choice_2;
extern int page_choice_3;
extern unsigned char team_names;
extern short race_index;
extern unsigned int sponsor_order;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern short current_year;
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
    int the_limit;
    unsigned int same_high_4;
    int i;
    unsigned int high_3;
    int index_3;
    int row_l;
    int j;
    char the_text[100];
    unsigned int the_driver;

    index_3 = 0;
    row_l = 0;
    draw_page_background(0x23);
    text_colour = 0xb;
    sprintf(the_text, load_text(0x1bbc), (int)current_year);
    draw_aligned_text(the_text, 0x27, 0x37, 10, 0, 0);
    draw_aligned_text(the_text, 0x25, 0x35, 0xe0, 0, 0);
    text_colour = 0xdc;
    draw_text(load_text(0x1b99), 0xac, 100, 0);
    draw_text(load_text(0x1b9a), 0x14f, 100, 0);
    draw_text(load_text(0x1197), 0x1b8, 100, 0);
    text_colour = 0xb;
    the_limit = page_choice_3 <= page_choice_2 + 0x10 ? page_choice_3 : page_choice_2 + 0x10;
    for (index_3 = page_choice_2; index_3 < the_limit; index_3 = index_3 + 1) {
        the_driver = (unsigned int)(unsigned short)(&sponsor_order)[index_3];
        high_3 = (unsigned int)(unsigned short)((&sponsor_order)[index_3] >> 0x10);
        i = 0xac;
        j = row_l * 0x10 + 0x74;
        if ((same_high_4 == 0) || (page_choice_2 == index_3)) {
            sprintf(the_text, "%.2d.", high_3 + 1);
        }
        else {
            strcpy(the_text, "==.");
        }
        same_high_4 = (unsigned int)((unsigned int)(unsigned short)((&sponsor_order)[index_3 + 1] >> 0x10) == high_3);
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
            draw_text(load_text(0x22f9), 0x14f, j, 0);
        }
        else {
            draw_text(&team_names +
                (unsigned int)teams[(unsigned int)drivers[the_driver].team].name
                * 0x14, 0x14f, j, 0);
        }
        sprintf(the_text, "%d", (unsigned int)drivers[the_driver].season_points);
        draw_text(the_text, 0x1c2, j, 0);
        row_l = row_l + 1;
    }
    if (race_index != 0) {
        the_driver = (unsigned int)(unsigned short)sponsor_order;
        row_l = the_driver;
        load_helmet(the_driver);
        draw_picture(0, 0x48, 0x8c, 0x40, 0x40, scratch_buffer);
        text_colour = 0xdc;
        draw_centred_text(load_text(0x2770), 0x66, 0xd2, 3);
        draw_centred_text(driver_name(the_driver), 0x66, 0xe6, 0);
        the_driver = (unsigned int)(unsigned short)(&sponsor_order)[1];
        load_helmet(the_driver);
        draw_picture(0, 0x204, 0x8c, 0x40, 0x40, scratch_buffer);
        text_colour = 0xdc;
        if (drivers[row_l].season_points == drivers[the_driver].season_points) {
            draw_centred_text(load_text(0x277f), 0x224, 0xd2, 3);
        }
        else {
            draw_centred_text(load_text(0x2771), 0x224, 0xd2, 3);
        }
        draw_centred_text(driver_name(the_driver), 0x224, 0xe6, 0);
    }
}
