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
int dim_control();
int find_control();
int draw_driver_comments();

void pit_repair_panel_action(void)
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
        draw_driver_comments(1);
        dim_control(find_control(0xc), 1);
        DAT_0067d828 = 1;
    }
}
