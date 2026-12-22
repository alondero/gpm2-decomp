// MATCH: exact
// Oracle function at virtual address 0x00455f10.

#include "chassis.h"

extern int unused_0;
extern int DAT_0053e17c;
extern int DAT_0053e180;
extern int network_mode;
extern int DAT_00690a00;
extern int DAT_006973c0;
extern int DAT_0069c99c;
extern int mouse_x;
extern short player_team;
extern char ui_mode;
extern int panel_flags;
extern int DAT_00715094;
extern int DAT_0069c998;
extern int DAT_0069c994;
extern int active_control;
extern int FUN_004555a0();
extern int FUN_00455db0();
extern int FUN_0046edc0();
extern int FUN_0046f160();
extern int FUN_004c17b0();
extern int abs();

void FUN_00455f10(void)
{
    int local_14_b;
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_4_l;

    local_c_g = 0x3e7;
    local_4_l = mouse_x - 0x66;
    local_14_b = 0;
    local_10_f = 0;
    if (ui_mode == 0xa ? panel_flags & 1 : DAT_00690a00 & 1) {
        for (; chassis[DAT_0069c994][DAT_0069c998].gears - 1 > local_10_f; local_10_f++) {
            local_8 = abs(local_4_l - chassis[DAT_0069c994][DAT_0069c998].gear_ratio[local_10_f]);
            if (local_8 < local_c_g) {
                local_c_g = local_8;
                DAT_0069c99c = local_10_f;
            }
        }
        DAT_0053e17c = DAT_0069c99c;
        DAT_0053e180 = chassis[DAT_0069c994][DAT_0069c998].gear_ratio[DAT_0069c99c];
        goto LAB_00456044;
        active_control = 0x270f;
    }
LAB_00456044:
    ;
    if ((ui_mode == 0xa ? DAT_00715094 == 4 : DAT_006973c0 == 4) && chassis[DAT_0069c994][DAT_0069c998].gear_ratio[DAT_0053e17c] != DAT_0053e180) {
        FUN_004c17b0(player_team, 1);
        FUN_004555a0(0x56, 0x3a, 1);
        FUN_0046edc0(DAT_0069c994, DAT_0069c998, 1);
        if (network_mode != 0) {
            FUN_0046f160(DAT_0069c994, DAT_0069c998);
        }
    }
    if (DAT_0069c99c > 0 && chassis[DAT_0069c994][DAT_0069c998].gear_ratio[DAT_0069c99c - 1] + 5 > local_4_l) {
        local_4_l = chassis[DAT_0069c994][DAT_0069c998].gear_ratio[DAT_0069c99c - 1] + 5;
    }
    if (chassis[DAT_0069c994][DAT_0069c998].gears - 2 > DAT_0069c99c && chassis[DAT_0069c994][DAT_0069c998].gear_ratio[DAT_0069c99c + 1] - 5 < local_4_l) {
        local_4_l = chassis[DAT_0069c994][DAT_0069c998].gear_ratio[DAT_0069c99c + 1] - 5;
    }
    chassis[DAT_0069c994][DAT_0069c998].gear_ratio[DAT_0069c99c] = local_4_l;
    FUN_00455db0(1);
}
