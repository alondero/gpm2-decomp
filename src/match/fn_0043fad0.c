// MATCH: exact
// Oracle function at virtual address 0x0043fad0.

#include "driver.h"

extern unsigned int page_choice_2;
extern unsigned char panel_text;
extern unsigned int scratch_buffer;
extern unsigned int panel_control;
int show_customise_driver_panel(void);
int FUN_0046f700(int param_1, int param_2);
int atol();

void driver_salary_panel_action(void)
{
    struct {
        int local_c;
        long lVar1;
    } s;

    s.local_c = 0;
    if (panel_control == -1) {
        FUN_0046f700(2, 4);
    }
    else if (panel_control == 0) {
        for (; s.local_c < 3; s.local_c = s.local_c + 1) {
            s.lVar1 = atol(&panel_text + (s.local_c + 2) * 50);
            switch (s.local_c) {
            case 0:
                drivers[page_choice_2].salary = s.lVar1;
                drivers[page_choice_2].asking_price =
                    drivers[page_choice_2].salary;
                *(unsigned int *)(scratch_buffer + 0x2c) = drivers[page_choice_2].asking_price;
                *(unsigned int *)(scratch_buffer + 4) = drivers[page_choice_2].salary;
                break;
            case 1:
                drivers[page_choice_2].race_bonus = s.lVar1;
                *(long *)(scratch_buffer + 0x18) = s.lVar1;
                break;
            case 2:
                drivers[page_choice_2].championship_bonus = s.lVar1;
                *(long *)(scratch_buffer + 0x1c) = s.lVar1;
                break;
            }
        }
    }
    if ((panel_control == 0) || (panel_control == 1)) {
        show_customise_driver_panel();
    }
}
