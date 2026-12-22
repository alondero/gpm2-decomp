// MATCH: exact
// Oracle function at virtual address 0x00412b30.

#include "staff.h"

extern int DAT_006e8b04;
extern char DAT_006e9328;

void FUN_00412b30(void)
{
    int local_4;

    switch (DAT_006e9328) {
    case 4:
        for (local_4 = 0; local_4 < 4; local_4++) {
            if (designers[DAT_006e8b04].assistant_salary[local_4 + 1] < designers[DAT_006e8b04].assistant_salary[local_4]) {
                designers[DAT_006e8b04].assistant_salary[local_4 + 1] = designers[DAT_006e8b04].assistant_salary[local_4];
            }
        }
        if (designers[(&DAT_006e8b04)[0]].assistant_salary[4] > designers[DAT_006e8b04].salary) {
            designers[DAT_006e8b04].salary = designers[DAT_006e8b04].assistant_salary[4];
        }
        return;
    case 5:
        for (local_4 = 0; local_4 < 4; local_4++) {
            if (engineers[DAT_006e8b04].assistant_salary[local_4 + 1] < engineers[DAT_006e8b04].assistant_salary[local_4]) {
                engineers[DAT_006e8b04].assistant_salary[local_4 + 1] = engineers[DAT_006e8b04].assistant_salary[local_4];
            }
        }
        if (engineers[DAT_006e8b04].assistant_salary[4] > engineers[DAT_006e8b04].salary) {
            engineers[DAT_006e8b04].salary = engineers[DAT_006e8b04].assistant_salary[4];
        }
        return;
    case 6:
        for (local_4 = 0; local_4 < 4; local_4++) {
            if (mechanics[DAT_006e8b04].assistant_salary[local_4 + 1] < mechanics[DAT_006e8b04].assistant_salary[local_4]) {
                mechanics[DAT_006e8b04].assistant_salary[local_4 + 1] = mechanics[DAT_006e8b04].assistant_salary[local_4];
            }
        }
        if (mechanics[DAT_006e8b04].assistant_salary[4] > mechanics[DAT_006e8b04].salary) {
            mechanics[DAT_006e8b04].salary = mechanics[DAT_006e8b04].assistant_salary[4];
        }
        return;
    case 7:
        for (local_4 = 0; local_4 < 4; local_4++) {
            if (commercial_managers[DAT_006e8b04].assistant_salary[local_4 + 1] < ((int *)(commercial_managers[DAT_006e8b04].assistant_salary))[local_4]) {
                commercial_managers[DAT_006e8b04].assistant_salary[local_4 + 1] = ((int *)(commercial_managers[DAT_006e8b04].assistant_salary))[local_4];
            }
        }
        if (commercial_managers[DAT_006e8b04].assistant_salary[4] > commercial_managers[DAT_006e8b04].salary) {
            commercial_managers[DAT_006e8b04].salary = commercial_managers[DAT_006e8b04].assistant_salary[4];
        }
        return;
    }
}
