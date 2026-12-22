// MATCH: exact
// Oracle function at virtual address 0x00517040.

#include "staff.h"

extern int pit_repair_time;
extern int pit_repair_changed;
extern int page_choice_1;
extern int page_choice_2;
extern unsigned char DAT_006b47ae[];
extern int panel_control;
extern unsigned char damaged_components[];
extern unsigned short repair_times[];
extern int chosen_repair;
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
            damaged_components[chosen_repair] * 2 + page_choice_2 * 144) = 100;
        pit_repair_changed = 1;
        changed = pit_repair_changed;
        pit_repair_time = repair_times[chosen_repair] +
            (9 - (char)mechanics[find_mechanic(page_choice_1)].ability) * 1000;
    }
    close_panel(0);
    if (changed != 0) {
        chosen_repair = -1;
        draw_driver_comments(1);
        dim_control(find_control(0xc), 1);
        pit_repair_changed = 1;
    }
}
