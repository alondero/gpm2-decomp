// MATCH: exact
// Oracle function at virtual address 0x005300e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "team.h"

extern char fastest_pit_times;
extern short pit_time_count;
extern char team_names;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
int draw_text();
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
unsigned char * driver_name(int driver);
int load_backdrop(char *name, unsigned int flags);
int draw_race_flag(void);
int sprintf();

void draw_fastest_pit_times_page(void)
{
    int the_row;
    int f;
    char *the_record;
    char this_text[100];
    int e;

    load_backdrop("lastpit.pcx", 4);
    draw_race_flag();
    text_colour = 10;
    draw_centred_text(load_text(0x3b14), 0x140, 0x3f, 9);
    text_colour = 0xe0;
    draw_centred_text(load_text(0x3b14), 0x140, 0x3d, 9);
    text_colour = 0xdc;
    draw_text(load_text(0x1b99), 7, 0x88, 0);
    draw_text(load_text(0x1b99), 0x145, 0x88, 0);
    draw_text(load_text(0x1b9a), 0x8e, 0x88, 0);
    draw_text(load_text(0x1b9a), 0x1cc, 0x88, 0);
    draw_text(load_text(0x1b9b), 0xe4, 0x88, 0);
    draw_text(load_text(0x1b9b), 0x223, 0x88, 0);
    draw_text(load_text(0x1b9c), 0x125, 0x88, 0);
    draw_text(load_text(0x1b9c), 0x263, 0x88, 0);
    text_colour = 0xb;
    the_record = &fastest_pit_times;
    text_colour = 0xb;
    for (the_row = 0; the_row < ((int)pit_time_count); the_row = the_row + 1) {
        e = the_row < 0xd ? 7 : 0x145;
        f = (the_row < 0xd ? the_row << 4 : (the_row - 0xd) << 4) + 0x98;
        sprintf(this_text, "%d.", the_row + 1);
        draw_text(this_text, e, f, 0);
        draw_text(driver_name((int)*(short *)(the_record + 2)), e + 0x16, f, 0);
        draw_text(&team_names +
            (unsigned int)teams[*(short *)(the_record + 4)].name * 0x14,
            e + 0x87, f, 0);
        sprintf(this_text, "%d.%d", (int)*(short *)(the_record + 10), (int)*(short *)(the_record + 0xc));
        draw_text(this_text, e + 0xdf, f, 0);
        sprintf(this_text, "%d", (int)*(short *)(the_record + 0xe));
        draw_text(this_text, e + 0x11f, f, 0);
        the_record = the_record + 0x1a;
    }

row_done:
    ;
}
