// MATCH: exact
// Oracle function at virtual address 0x00412b30.

#include "staff.h"

extern int page_subject;
extern char staff_kind;

void FUN_00412b30(void)
{
    int local_4;

    switch (staff_kind) {
    case 4:
        for (local_4 = 0; local_4 < 4; local_4++) {
            if (designers[page_subject].assistant_salary[local_4 + 1] < designers[page_subject].assistant_salary[local_4]) {
                designers[page_subject].assistant_salary[local_4 + 1] = designers[page_subject].assistant_salary[local_4];
            }
        }
        if (designers[(&page_subject)[0]].assistant_salary[4] > designers[page_subject].salary) {
            designers[page_subject].salary = designers[page_subject].assistant_salary[4];
        }
        return;
    case 5:
        for (local_4 = 0; local_4 < 4; local_4++) {
            if (engineers[page_subject].assistant_salary[local_4 + 1] < engineers[page_subject].assistant_salary[local_4]) {
                engineers[page_subject].assistant_salary[local_4 + 1] = engineers[page_subject].assistant_salary[local_4];
            }
        }
        if (engineers[page_subject].assistant_salary[4] > engineers[page_subject].salary) {
            engineers[page_subject].salary = engineers[page_subject].assistant_salary[4];
        }
        return;
    case 6:
        for (local_4 = 0; local_4 < 4; local_4++) {
            if (mechanics[page_subject].assistant_salary[local_4 + 1] < mechanics[page_subject].assistant_salary[local_4]) {
                mechanics[page_subject].assistant_salary[local_4 + 1] = mechanics[page_subject].assistant_salary[local_4];
            }
        }
        if (mechanics[page_subject].assistant_salary[4] > mechanics[page_subject].salary) {
            mechanics[page_subject].salary = mechanics[page_subject].assistant_salary[4];
        }
        return;
    case 7:
        for (local_4 = 0; local_4 < 4; local_4++) {
            if (commercial_managers[page_subject].assistant_salary[local_4 + 1] < ((int *)(commercial_managers[page_subject].assistant_salary))[local_4]) {
                commercial_managers[page_subject].assistant_salary[local_4 + 1] = ((int *)(commercial_managers[page_subject].assistant_salary))[local_4];
            }
        }
        if (commercial_managers[page_subject].assistant_salary[4] > commercial_managers[page_subject].salary) {
            commercial_managers[page_subject].salary = commercial_managers[page_subject].assistant_salary[4];
        }
        return;
    }
}
