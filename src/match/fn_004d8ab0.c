// MATCH: exact
// Oracle function at virtual address 0x004d8ab0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "mail.h"
#include "window.h"
#include "driver.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern unsigned int page_choice_3;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char *sponsor_names;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
int find_driver(unsigned int team, unsigned int seat);
int sprintf();
int strcpy();

void draw_personnel_mail(int team)
{
    unsigned int this_flags;
    int row_4;
    char this_text[300];
    unsigned int contract_races_left_9;
    int index_9;

    row_4 = 0x6e;
    draw_text(load_text(0xa14), 0x78, 100, 0);
    sprintf(this_text, load_text(0xa15),
        (&sponsor_names)
        [*(int *)mail[team][page_choice_3].values]);
    draw_text(this_text, 0x78, 0x57, 0);
    row_4 = row_4 + 0x14;
    draw_text(load_text(0x8fd), 0x78, row_4, 0);
    this_flags = *(unsigned int *)&mail[team][page_choice_3].values[1];
    if ((this_flags & 1) != 0) {
        row_4 = row_4 + 0x10;
        draw_text(load_text(0x66), 0x96, row_4, 0);
    }
    if ((this_flags & 2) != 0) {
        row_4 = row_4 + 0x10;
        draw_text(load_text(0x67), 0x96, row_4, 0);
    }
    if ((this_flags & 4) != 0) {
        row_4 = row_4 + 0x10;
        draw_text(load_text(0x68), 0x96, row_4, 0);
    }
    if ((this_flags & 8) != 0) {
        row_4 = row_4 + 0x10;
        draw_text(load_text(0x69), 0x96, row_4, 0);
    }
    if ((this_flags & 0x10) != 0) {
        row_4 = row_4 + 0x10;
        draw_text(load_text(0x134), 0x96, row_4, 0);
        contract_races_left_9 = (unsigned int)drivers[find_driver(team, 0) - 1].contract_races_left;
        sprintf(this_text, load_text(0xa16), contract_races_left_9);
        if (contract_races_left_9 == 1) {
            strcpy(this_text, load_text(0x8fc));
        }
        draw_text(this_text, 0x10e, row_4, 0);
    }
    if ((this_flags & 0x20) != 0) {
        row_4 = row_4 + 0x10;
        draw_text(load_text(0x135), 0x96, row_4, 0);
        contract_races_left_9 = (unsigned int)drivers[find_driver(team, 1) - 1].contract_races_left;
        sprintf(this_text, load_text(0xa16), contract_races_left_9);
        if (contract_races_left_9 == 1) {
            strcpy(this_text, load_text(0x8fc));
        }
        draw_text(this_text, 0x10e, row_4, 0);
    }
    if ((this_flags & 0x40) != 0) {
        row_4 = row_4 + 0x10;
        draw_text(load_text(0x136), 0x96, row_4, 0);
        index_9 = find_driver(team, 2) - 1;
        if (index_9 >= 0) {
            contract_races_left_9 = (unsigned int)drivers[index_9].contract_races_left;
            sprintf(this_text, load_text(0xa16), contract_races_left_9);
            if (contract_races_left_9 == 1) {
                strcpy(this_text, load_text(0x8fc));
            }
            draw_text(this_text, 0x10e, row_4, 0);
        }
    }
    row_4 = row_4 + 0x10;
    draw_text(load_text(0x8fe), 0x78, row_4, 0);
    draw_coloured_panel_text(load_text(0xa18), 0x122, row_4 + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(load_text(0xa18), 0x122, row_4 + 0x32, 0);
}
