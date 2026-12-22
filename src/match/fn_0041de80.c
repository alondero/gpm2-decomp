// MATCH: exact
// Oracle function at virtual address 0x0041de80.

#include "staff.h"

extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();

int FUN_0041de80(int param_1, int param_2)
{
    int local_4;

    local_4 = find_designer(param_1);
    switch (param_2) {
    case 4:
        return (int)((unsigned int)(int)((unsigned int)(int)((unsigned int)((designers[local_4].assistants[1] + 0)) + designers[local_4].assistants[2]) + designers[local_4].assistants[3]) + designers[local_4].assistants[4]) + designers[local_4].assistants[0];
    case 5:
        local_4 = find_engineer(param_1);
        return (int)((unsigned int)(int)((unsigned int)(int)((unsigned int)((engineers[local_4].assistants[1] + 0)) + engineers[local_4].assistants[2]) + engineers[local_4].assistants[3]) + engineers[local_4].assistants[4]) + engineers[local_4].assistants[0];
    case 6:
        local_4 = find_mechanic(param_1);
        return (int)((unsigned int)(int)((unsigned int)(int)((unsigned int)((mechanics[local_4].assistants[1] + 0)) + mechanics[local_4].assistants[2]) + mechanics[local_4].assistants[3]) + mechanics[local_4].assistants[4]) + mechanics[local_4].assistants[0];
    case 7:
        local_4 = find_commercial_manager(param_1);
        return (int)((unsigned int)(int)((unsigned int)(int)((unsigned int)((commercial_managers[local_4].assistants[1] + 0)) + commercial_managers[local_4].assistants[2]) + commercial_managers[local_4].assistants[3]) + commercial_managers[local_4].assistants[4]) + commercial_managers[local_4].assistants[0];
    }
}
