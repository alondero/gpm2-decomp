// MATCH: exact
// Oracle function at virtual address 0x00517040.

#include "staff.h"

extern int DAT_0054e12c;
extern int DAT_0067d828;
extern int page_choice_1;
extern int page_choice_2;
extern unsigned char DAT_006b47ae[];
extern int panel_control;
extern unsigned char DAT_0071be80[];
extern unsigned short DAT_0071be88[];
extern int DAT_0071be90;
int close_panel();
int find_mechanic();
int FUN_0044fe20();
int find_control();
int FUN_005146b0();

void FUN_00517040(void)
{
    int changed;

    changed = 0;
    if (panel_control == 0) {
        *(short *)((char *)DAT_006b47ae + page_choice_1 * 432 +
            DAT_0071be80[DAT_0071be90] * 2 + page_choice_2 * 144) = 100;
        DAT_0067d828 = 1;
        changed = DAT_0067d828;
        DAT_0054e12c = DAT_0071be88[DAT_0071be90] +
            (9 - (char)mechanics[find_mechanic(page_choice_1)].ability) * 1000;
    }
    close_panel(0);
    if (changed != 0) {
        DAT_0071be90 = -1;
        FUN_005146b0(1);
        FUN_0044fe20(find_control(0xc), 1);
        DAT_0067d828 = 1;
    }
}
