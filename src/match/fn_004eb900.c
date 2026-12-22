// MATCH: exact
// Oracle function at virtual address 0x004eb900.

#define WIN32_LEAN_AND_MEAN
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strchr
#undef strcpy
#include "result.h"
#include "driver.h"
#include "team.h"

extern char text_buffer;
extern char text_colour;
extern int app_instance;
extern int scratch_buffer;
int draw_centred_text();
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int load_helmet(unsigned int driver);
char * last_name(char *name);
int strchr();
int strcpy();

void draw_drivers_podium_page(void)
{
    int the_xright;
    int text_5;
    int text_6;
    int the_xmiddle;
    int xleft_2;
    int j;
    char *split_2;
    char the_text[100];
    int cache22fa_2;

    xleft_2 = 0x91;
    the_xmiddle = 0x12f;
    the_xright = 0x1cb;
    draw_page_background(0x48);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x22fa, &text_buffer, 0xff);
    cache22fa_2 = (int)&text_buffer;
    draw_centred_text(cache22fa_2, the_xmiddle, 0x11e, 4);
    if ((unsigned int)teams[(unsigned int)drivers[race_results[0].driver].team].control == 1) {
        text_colour = 0xe0;
    }
    else {
        text_colour = 0xb;
    }
    strcpy(the_text, (char *)driver_name((int)race_results[0].driver));
    split_2 = strchr(the_text, 0x20);
    *split_2 = 0;
    split_2 = split_2 + 1;
    draw_centred_text(the_text, the_xmiddle, 0x130, 4);
    draw_centred_text(split_2, the_xmiddle, 0x140, 4);
    load_helmet((int)race_results[0].driver);
    draw_picture(0, 0x10f, 0x16b, 0x40, 0x40, scratch_buffer);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2391, &text_buffer, 0xff);
    text_5 = (int)&text_buffer;
    draw_centred_text(text_5, xleft_2, 0x144, 4);
    LoadStringA(app_instance, 0x2392, &text_buffer, 0xff);
    text_6 = (int)&text_buffer;
    draw_centred_text(text_6, the_xright, 0x155, 4);
    if ((unsigned int)teams[(unsigned int)drivers[race_results[1].driver].team].control == 1) {
        text_colour = 0xe0;
    }
    else {
        text_colour = 0xb;
    }
    strcpy(the_text, (char *)driver_name((int)race_results[1].driver));
    j = 0x156;
    split_2 = strchr(the_text, 0x20);
    if (split_2 != (char *)0x0) {
        *split_2 = 0;
        draw_centred_text(the_text, xleft_2, j, 4);
        *split_2 = ' ';
        j = j + 0x10;
    }
    draw_centred_text((int)last_name(the_text), xleft_2, j, 4);
    load_helmet((int)race_results[1].driver);
    draw_picture(0, 0x71, 0x188, 0x40, 0x40, scratch_buffer);
    if ((unsigned int)teams[(unsigned int)drivers[race_results[2].driver].team].control == 1) {
        text_colour = 0xe0;
    }
    else {
        text_colour = 0xb;
    }
    strcpy(the_text, (char *)driver_name((int)race_results[2].driver));
    j = 0x165;
    split_2 = strchr(the_text, 0x20);
    if (split_2 != (char *)0x0) {
        *split_2 = 0;
        draw_centred_text(the_text, the_xright, j, 4);
        *split_2 = ' ';
        j = j + 0x10;
    }
    draw_centred_text((int)last_name(the_text), the_xright, j, 4);
    load_helmet((int)race_results[2].driver);
    draw_picture(0, 0x1ab, 0x188, 0x40, 0x40, scratch_buffer);
}
