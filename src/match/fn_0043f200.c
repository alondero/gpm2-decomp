// MATCH: exact
// Oracle function at virtual address 0x0043f200.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "driver.h"

extern int page_choice_2;
extern int panel_y;
extern unsigned char text_buffer;
extern int panel_x;
extern int app_instance;
extern int panel_flags;
extern unsigned char DAT_00717100;
extern unsigned char DAT_00717104;
extern unsigned char DAT_00717108;
extern unsigned char DAT_0071710c;
extern unsigned char DAT_00717110;
extern unsigned char DAT_00717114;
extern unsigned char DAT_00717118;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int show_panel(unsigned char param_1);
unsigned char * driver_name(int param_1);
int restore_screen(void);
int FUN_0043f4c0(void);
int FUN_0043f590(void);
int FUN_00449fb0(unsigned char param_1);
int FUN_0046f4f0(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int sprintf();

void FUN_0043f200(void)
{
    char pp [100];
    int mm;
    char *jj;

    mm = 0;
    restore_screen();
    LoadStringA(app_instance, 0x3b32, &text_buffer, 0xff);
    jj = &text_buffer;
    sprintf(pp, jj, driver_name(page_choice_2));
    open_panel(pp, 0x158, 0x12e, 8, FUN_0043f4c0, FUN_0043f590);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    FUN_00449fb0(2);
    for (; mm < 7; mm = mm + 1) {
        switch(mm) {
        case 0:
            sprintf(pp, &DAT_00717100, (unsigned int)drivers[(&page_choice_2)[0]].races);
            break;
        case 1:
            sprintf(pp, &DAT_00717104, (unsigned int)drivers[page_choice_2].wins);
            break;
        case 2:
            sprintf(pp, &DAT_00717108, (unsigned int)drivers[page_choice_2].points);
            break;
        case 3:
            sprintf(pp, &DAT_0071710c, (unsigned int)drivers[page_choice_2].poles);
            break;
        case 4:
            sprintf(pp, &DAT_00717110, (unsigned int)drivers[page_choice_2].fastest_laps);
            break;
        case 5:
            sprintf(pp, &DAT_00717114, (unsigned int)drivers[page_choice_2].points_finishes);
            break;
        case 6:
            sprintf(pp, &DAT_00717118, (unsigned int)drivers[page_choice_2].championships);
            break;
        }
        FUN_0046f4f0(0xa5, mm * 0x19 + 0x3c, 0xf0, mm * 0x19 + 0x50, 0, 4, pp, 0);
    }
    show_panel(0);
}
