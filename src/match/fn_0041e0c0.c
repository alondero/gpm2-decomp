// MATCH: exact
// Oracle function at virtual address 0x0041e0c0.

#include "staff.h"

extern char DAT_0069d25e[];
extern char DAT_0069d268[];
extern char DAT_006ac4fc[];
extern char DAT_006ac506[];
extern char DAT_006ad16c[];
extern char DAT_006ad176[];
extern char DAT_006b3d4c[];
extern char DAT_006b3d56[];
extern int FUN_00441650();
extern int FUN_004416b0();
extern int FUN_00441710();
extern int FUN_00441770();

int FUN_0041e0c0(int param_1, int param_2)
{
    int local_c_g;
    int local_8;
    int local_4_l;

    local_c_g = FUN_00441650(param_1);
    local_8 = 0;
    local_4_l = 0;
    switch (param_2) {
    case 5:
        local_c_g = FUN_004416b0(param_1);
        break;
    case 6:
        local_c_g = FUN_00441710(param_1);
        break;
    case 7:
        local_c_g = FUN_00441770(param_1);
        break;
    }
    for (; local_8 < 5; local_8++) {
        switch (param_2) {
        case 4:
            local_4_l += designers[local_c_g].assistants[local_8] * designers[local_c_g].assistant_salary[local_8];
            break;
        case 5:
            local_4_l += engineers[local_c_g].assistants[local_8] * engineers[local_c_g].assistant_salary[local_8];
            break;
        case 6:
            local_4_l += ((int *)(mechanics[local_c_g].assistant_salary))[local_8] * mechanics[local_c_g].assistants[local_8];
            break;
        case 7:
            local_4_l += commercial_managers[local_c_g].assistants[local_8] * commercial_managers[local_c_g].assistant_salary[local_8];
            break;
        }
    }
    return local_4_l;
}
