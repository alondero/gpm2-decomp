// MATCH: exact
// Oracle function at virtual address 0x0041e0c0.

#include "staff.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();

int FUN_0041e0c0(int param_1, int param_2)
{
    int local_c_g;
    int local_8;
    int local_4_l;

    local_c_g = find_designer(param_1);
    local_8 = 0;
    local_4_l = 0;
    switch (param_2) {
    case 5:
        local_c_g = find_engineer(param_1);
        break;
    case 6:
        local_c_g = find_mechanic(param_1);
        break;
    case 7:
        local_c_g = find_commercial_manager(param_1);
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
