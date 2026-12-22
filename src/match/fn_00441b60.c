// MATCH: exact
// Oracle function at virtual address 0x00441b60.

#include "staff.h"

extern int unused_0;
extern char DAT_00697430[];
extern int page_choice_2;
extern int page_choice_3;
extern char DAT_0069df01[];
extern int panel_control;
extern int close_panel();
extern int show_customise_engine_panel();
extern int FUN_00441aa0();

void quality_ratings_panel_action(void)
{
    int local_4;

    switch (panel_control) {
    case 0:
        switch (page_choice_2) {
        case 1:
            designers[page_choice_3].ability = *(char *)DAT_00697430;
            break;
        case 2:
            engineers[page_choice_3].ability = *(char *)DAT_00697430;
            break;
        case 3:
            mechanics[page_choice_3].ability = *(char *)DAT_00697430;
            break;
        case 4:
            commercial_managers[page_choice_3].ability = *(char *)DAT_00697430;
            break;
        case 5:
            *(char *)(DAT_0069df01 + (page_choice_3 << 5)) = *(char *)DAT_00697430;
            break;
        }
    case 1:
        close_panel(4);
        show_customise_engine_panel(page_choice_2);
        return;
    default:
        local_4 = *(int *)DAT_00697430;
        *(int *)DAT_00697430 = panel_control - 2;
        if (*(int *)DAT_00697430 != local_4) {
            FUN_00441aa0(panel_control - 2, 1);
            FUN_00441aa0(local_4, 1);
        }
        return;
    }
}
