// MATCH: exact
// Oracle function at virtual address 0x0043f590.

#include "driver.h"

extern unsigned int DAT_0069c998;
extern unsigned char DAT_006dd500;
extern unsigned int DAT_00713cf0;
extern unsigned int panel_control;
int FUN_0043e580(void);
int FUN_0046f700(int param_1, int param_2);
int atoi();

void FUN_0043f590(void)
{
    struct {
        int loop;
        int value;
    } s;

    s.loop = 0;
    if (panel_control == -1) {
        FUN_0046f700(2, 8);
    }
    else if (panel_control == 0) {
        for (; s.loop < 7; s.loop = s.loop + 1) {
            s.value = atoi(&DAT_006dd500 + (s.loop + 2) * 5 * 10);
            switch(s.loop) {
            case 0:
                drivers[DAT_0069c998].races = (unsigned short)s.value;
                *(unsigned short *)(DAT_00713cf0 + 0x20) = (unsigned short)s.value;
                break;
            case 1:
                drivers[DAT_0069c998].wins = (unsigned short)s.value;
                *(unsigned short *)(DAT_00713cf0 + 0x22) = (unsigned short)s.value;
                break;
            case 2:
                drivers[DAT_0069c998].points = (unsigned short)s.value;
                *(unsigned short *)(DAT_00713cf0 + 0x24) = (unsigned short)s.value;
                break;
            case 3:
                drivers[DAT_0069c998].poles = (unsigned short)s.value;
                *(unsigned short *)(DAT_00713cf0 + 0x26) = (unsigned short)s.value;
                break;
            case 4:
                drivers[DAT_0069c998].fastest_laps = (unsigned short)s.value;
                *(unsigned short *)(DAT_00713cf0 + 0x28) = (unsigned short)s.value;
                break;
            case 5:
                drivers[DAT_0069c998].points_finishes = (unsigned short)s.value;
                *(unsigned short *)(DAT_00713cf0 + 0x2a) = (unsigned short)s.value;
                break;
            case 6:
                drivers[DAT_0069c998].championships = (unsigned char)s.value;
                *(unsigned char *)(DAT_00713cf0 + 100) = (unsigned char)s.value;
                break;
            }
        }
        if (((int)(unsigned int)drivers[DAT_0069c998].races + 0) <
            (int)(unsigned int)drivers[DAT_0069c998].wins) {
            drivers[DAT_0069c998].wins =
                drivers[DAT_0069c998].races;
        }
    }
    if ((panel_control == 0) || (panel_control == 1)) {
        FUN_0043e580();
    }
}
