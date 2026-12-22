// MATCH: exact
// Oracle function at virtual address 0x004ded40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

#pragma pack(push, 1)
typedef struct { unsigned char b[148]; } _copy_148;
#pragma pack(pop)
extern int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006ac440;
extern unsigned char DAT_006b65f0;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int FUN_00409dc0(char param_1);
int FUN_00450ad0(void);
int FUN_004a3d80(void);
int FUN_004d71a0();

void FUN_004ded40(void)
{
    int local_8;

    switch (active_control) {
    case 0:
        FUN_00409dc0(0);
        break;
    case 1:
        FUN_004d71a0();
        break;
    default:
        if (ui_mode == '\n') {
            local_8 = panel_controls[panel_control].value;
        }
        else {
            local_8 = page_controls[active_control].value;
        }
        if (local_8 >= 100) {
            FUN_00450ad0();
        }
        else {
            if (ui_mode == '\n') {
                DAT_0069c998 = panel_controls[panel_control].value;
            }
            else {
                DAT_0069c998 = page_controls[active_control].value;
            }
            DAT_0069c994 = 2;
            *(_copy_148 *)(&DAT_006ac440) = *(_copy_148 *)((unsigned int *)(&DAT_006b65f0 + DAT_0069c998 * 0x94));
            FUN_004a3d80();
        }
        break;
    }
}
