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

extern char DAT_00680f70;
extern int page_choice_1;
extern char DAT_006b47ae;
extern char DAT_006b47fa;
extern char DAT_006b9560;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int graphics_buffer;
extern int app_instance;
extern int scratch_buffer;
extern char DAT_00715080;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned char * driver_name(int param_1);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_page_background(char param_1);
int save_screen(void);
int find_driver(unsigned int param_1, unsigned int param_2);
int FUN_004a7e80(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_004a8dd0(int param_1, int param_2, unsigned int *param_3);
unsigned int FUN_004ce400(unsigned int param_1, unsigned int param_2, int param_3);
char * last_name(char *param_1);
int strcpy();
int strrchr();

void draw_seat_and_car_page(void)
{
    struct frame {
        int stringptr;
        int row;
        int x;
        int pit;
        char *split;
        char *name;
        int total;
        int status;
        int iconx;
        int rowcopy;
        int target;
        char text[52];
        int driver;
        int modeflag;
        int scan;
        unsigned int out[1];
    } f;

    f.iconx = 0x8b;
    f.x = 0x10;
    f.modeflag = 0;
    if (DAT_00715080 != ']') {
        f.modeflag = 1;
    }
    draw_page_background(0x5d);
    if (f.modeflag != 0) {
        for (f.row = 0; f.row < 3; f.row = f.row + 1) {
            if (*(short *)((&DAT_006b47fa + ((player_team * 0x1b0) + 0) + f.row * 0x90)) >= 0) {
                FUN_004a7e80((int)player_team, f.row, f.row, 0x7fff);
            }
        }
        for (f.row = 0; f.row < 3; f.row = f.row + 1) {
            if (*(short *)((&DAT_006b47fa + ((player_team * 0x1b0) + 0) + f.row * 0x90)) >= 0) {
                if (!((unsigned int)teams[player_team].absent == 0 &&
                    (FUN_004a8dd0((int)player_team, f.row, f.out) != 0))) {
                    f.status = 3;
                }
                else {
                    f.target = 0;
                    f.total = 0;
                    for (f.pit = 0; f.pit < 0x13; f.pit = f.pit + 1) {
                        if (FUN_004ce400(page_choice_1, f.row, f.pit) != 0) {
                            f.target = f.target + 100;
                            f.total = f.total + ((short *)((int)(&DAT_006b47ae) + f.row * 0x90 + page_choice_1 * 0x1b0))[f.pit];
                        }
                    }
                    if ((f.total + 0) == f.target) {
                        f.status = 0;
                    }
                    else if (f.total < f.target / 2) {
                        f.status = 2;
                    }
                    else {
                        f.status = 1;
                    }
                }
            PIT_DRAW:
                draw_picture(f.status, f.row * 0xd7 + 10, 0x14d, 0x28, 0x2c, graphics_buffer + 15000);
            }
        SECOND_ROW_DONE:
            ;
        }
        save_screen();
    }
    for (f.row = 0; f.row < 3; f.row = f.row + 1) {
        f.driver = find_driver((int)player_team, f.row);
        if (f.driver != 0) {
            f.driver = f.driver - 1;
            f.rowcopy = f.row;
            draw_picture(f.rowcopy, f.x, 0xfd, 0x21, 0x21, scratch_buffer);
            for (f.scan = 0; f.scan < 3; f.scan = f.scan + 1) {
                if (*(int *)(&DAT_00680f70 + f.scan * 4) == f.driver) break;
            }
            draw_picture(f.scan, f.iconx, 0xdd, 0x40, 0x40, graphics_buffer);
            if ((char)drivers[f.driver].absence_races != 0) {
                draw_picture(0, f.iconx + 0xc, 0xeb, 0x28, 0x24, &DAT_006b9560);
            }
            text_colour = 0xb;
            strcpy(f.text, (char *)driver_name(f.driver));
            f.name = last_name(f.text);
            draw_text(f.name, page_controls[f.row + 3].right + 5, 0x1b2, 0);
            f.split = strrchr(f.text, 0x20);
            if (f.split != (char *)0x0) {
                *f.split = 0;
                draw_text(f.text, page_controls[f.row + 3].right + 5, 0x1a2, 0);
            }
        }
        else {
            LoadStringA(app_instance, 0x1c01, &text_buffer, 0xff);
            f.stringptr = (int)&text_buffer;
            draw_text(f.stringptr, f.x + 0x46, 0x1a5, 0);
        }
        f.iconx = f.iconx + 0xd7;
        f.x = f.x + 0xd7;
    }
}
