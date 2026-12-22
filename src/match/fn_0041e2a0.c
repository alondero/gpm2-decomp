// MATCH: exact
// Oracle function at virtual address 0x0041e2a0.

#include "staff.h"
#include "team.h"

extern int sponsor_order;
extern char staff_kind;

void find_salary_ranges(void)
{
    int this_min1;
    int out_2;
    int max2_8;
    int this_value2;
    int outer_3;
    int this_min2;
    int max1_k;
    int tyre_2;
    int the_value;
    int the_inner;

    out_2 = 0;
    for (outer_3 = 0; outer_3 < 7; outer_3 = outer_3 + 1) {
        this_min1 = 999999;
        this_min2 = 0x7f;
        max1_k = 0;
        max2_8 = 0;
        for (the_inner = 0; the_inner < 0x20; the_inner = the_inner + 1) {
            switch(staff_kind) {
            case 4:
                if (outer_3 < 5) {
                    the_value = designers[the_inner].assistant_salary[outer_3];
                    this_value2 = (int)designers[the_inner].assistants[outer_3];
                }
                else if (outer_3 == 5) {
                    the_value = designers[the_inner].salary;
                    this_value2 = designers[the_inner].race_bonus;
                }
                else {
                    the_value = designers[the_inner].contract_length;
                    this_value2 = designers[the_inner].championship_bonus;
                }
                break;
            case 5:
                if (outer_3 < 5) {
                    the_value = engineers[the_inner].assistant_salary[outer_3];
                    this_value2 = (int)engineers[the_inner].assistants[outer_3];
                }
                else if (outer_3 == 5) {
                    the_value = engineers[the_inner].salary;
                    this_value2 = engineers[the_inner].race_bonus;
                }
                else {
                    the_value = engineers[the_inner].contract_length;
                    this_value2 = engineers[the_inner].championship_bonus;
                }
                break;
            case 6:
                if (outer_3 < 5) {
                    the_value = mechanics[the_inner].assistant_salary[outer_3];
                    this_value2 = (int)mechanics[the_inner].assistants[outer_3];
                }
                else if (outer_3 == 5) {
                    the_value = mechanics[the_inner].salary;
                    this_value2 = mechanics[the_inner].race_bonus;
                }
                else {
                    the_value = mechanics[the_inner].contract_length;
                    this_value2 = mechanics[the_inner].championship_bonus;
                }
                break;
            case 7:
                tyre_2 = (int)(char)commercial_managers[the_inner].team;
                if (outer_3 < 5) {
                    the_value = commercial_managers[the_inner].assistant_salary[outer_3];
                    this_value2 = (int)commercial_managers[the_inner].assistants[outer_3];
                }
                else if ((outer_3 == 5) && (tyre_2 < 0xd)) {
                    the_value = commercial_managers[the_inner].salary;
                    commercial_managers[the_inner].race_bonus =
                        ((unsigned int)commercial_managers[the_inner].commission *
                        teams[tyre_2].sponsor_income) / 100;
                    this_value2 = commercial_managers[the_inner].race_bonus;
                }
                else if (tyre_2 < 0xd) {
                    the_value = commercial_managers[the_inner].contract_length;
                    commercial_managers[the_inner].championship_bonus =
                        ((unsigned int)commercial_managers[the_inner].commission *
                        teams[tyre_2].sponsor_income) / 100;
                    this_value2 = commercial_managers[the_inner].championship_bonus;
                }
            default:
                break;
            }
            if (the_value < this_min1) {
                this_min1 = the_value;
            }
            if (max1_k < the_value) {
                max1_k = the_value;
            }
            if (this_value2 < this_min2) {
                this_min2 = this_value2;
            }
            if ((max2_8 + 0) < this_value2) {
                max2_8 = this_value2;
            }
        }
        (&sponsor_order)[out_2] = this_min1;
        out_2++;
        (&sponsor_order)[out_2] = max1_k;
        out_2++;
        (&sponsor_order)[out_2] = max1_k - this_min1;
        out_2++;
        (&sponsor_order)[out_2] = this_min2;
        out_2++;
        (&sponsor_order)[out_2] = max2_8;
        out_2++;
        (&sponsor_order)[out_2] = max2_8 - this_min2;
        out_2++;
    }
}
