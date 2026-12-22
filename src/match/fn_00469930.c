// MATCH: exact
// Oracle function at virtual address 0x00469930.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#define strrchr strrchr_hidden
#include <windows.h>
#undef strcpy
#undef strrchr
#include "control.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern char seat_page_drivers;
extern int page_choice_1;
extern char DAT_006b47ae;
extern char DAT_006b47fa;
extern char tick_cross_pictures;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int graphics_buffer;
extern int app_instance;
extern int scratch_buffer;
extern char page_background;
int draw_text(unsigned char *text, int x, int y, int font);
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int save_screen(void);
int find_driver(unsigned int team, unsigned int seat);
int draw_team_car(int team, int seat, int place, unsigned int flags);
int car_is_legal(int team, int seat, unsigned int *problems);
unsigned int part_can_be_changed(unsigned int team, unsigned int seat, int component);
char * last_name(char *name);
int strcpy();
int strrchr();

void draw_seat_and_car_page(void)
{
    int this_stringptr;
    int row_n;
    int m;
    int this_pit;
    char *split_5;
    char *the_name;
    int total_4;
    int status_5;
    int iconx_5;
    int the_rowcopy;
    int the_target;
    char the_text[52];
    int the_driver;
    int modeflag_7;
    int this_scan;
    unsigned int out_2[1];

    iconx_5 = 0x8b;
    m = 0x10;
    modeflag_7 = 0;
    if (page_background != ']') {
        modeflag_7 = 1;
    }
    draw_page_background(0x5d);
    if (modeflag_7 != 0) {
        for (row_n = 0; row_n < 3; row_n = row_n + 1) {
            if (*(short *)((&DAT_006b47fa + ((player_team * 0x1b0) + 0) + row_n * 0x90)) >= 0) {
                draw_team_car((int)player_team, row_n, row_n, 0x7fff);
            }
        }
        for (row_n = 0; row_n < 3; row_n = row_n + 1) {
            if (*(short *)((&DAT_006b47fa + ((player_team * 0x1b0) + 0) + row_n * 0x90)) >= 0) {
                if (!((unsigned int)teams[player_team].absent == 0 &&
                    (car_is_legal((int)player_team, row_n, out_2) != 0))) {
                    status_5 = 3;
                }
                else {
                    the_target = 0;
                    total_4 = 0;
                    for (this_pit = 0; this_pit < 0x13; this_pit = this_pit + 1) {
                        if (part_can_be_changed(page_choice_1, row_n, this_pit) != 0) {
                            the_target = the_target + 100;
                            total_4 = total_4 + ((short *)((int)(&DAT_006b47ae) + row_n * 0x90 + page_choice_1 * 0x1b0))[this_pit];
                        }
                    }
                    if (total_4 == the_target) {
                        status_5 = 0;
                    }
                    else if (total_4 < the_target / 2) {
                        status_5 = 2;
                    }
                    else {
                        status_5 = 1;
                    }
                }
            PIT_DRAW:
                draw_picture(status_5, row_n * 0xd7 + 10, 0x14d, 0x28, 0x2c, graphics_buffer + 15000);
            }
        SECOND_ROW_DONE:
            ;
        }
        save_screen();
    }
    for (row_n = 0; row_n < 3; row_n = row_n + 1) {
        the_driver = find_driver((int)player_team, row_n);
        if (the_driver != 0) {
            the_driver = the_driver - 1;
            the_rowcopy = row_n;
            draw_picture(the_rowcopy, m, 0xfd, 0x21, 0x21, scratch_buffer);
            for (this_scan = 0; this_scan < 3; this_scan = this_scan + 1) {
                if (*(int *)(&seat_page_drivers + this_scan * 4) == the_driver) break;
            }
            draw_picture(this_scan, iconx_5, 0xdd, 0x40, 0x40, graphics_buffer);
            if ((char)drivers[the_driver].absence_races != 0) {
                draw_picture(0, iconx_5 + 0xc, 0xeb, 0x28, 0x24, &tick_cross_pictures);
            }
            text_colour = 0xb;
            strcpy(the_text, (char *)driver_name(the_driver));
            the_name = last_name(the_text);
            draw_text(the_name, page_controls[row_n + 3].right + 5, 0x1b2, 0);
            split_5 = strrchr(the_text, 0x20);
            if (split_5 != (char *)0x0) {
                *split_5 = 0;
                draw_text(the_text, page_controls[row_n + 3].right + 5, 0x1a2, 0);
            }
        }
        else {
            LoadStringA(app_instance, 0x1c01, &text_buffer, 0xff);
            this_stringptr = (int)&text_buffer;
            draw_text(this_stringptr, m + 0x46, 0x1a5, 0);
        }
        iconx_5 = iconx_5 + 0xd7;
        m = m + 0xd7;
    }
}
