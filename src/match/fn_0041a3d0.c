// MATCH: exact
// Oracle function at virtual address 0x0041a3d0.

#include "staff.h"

extern int unused_0;
extern unsigned char DAT_006ac4e4;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ac506;
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);

int FUN_0041a3d0(unsigned int team, unsigned int param_2)
{
    int the_assistant;
    int person;
    int this_salary;

    switch(param_2) {
    case 4:
        person = find_designer(team);
        this_salary = designers[person].salary;
        break;
    case 5:
        person = find_engineer(team);
        this_salary = *(int *)(&(unsigned char)DAT_006ac4e4 + person * 0x4c);
        break;
    case 6:
        person = find_mechanic(team);
        this_salary = mechanics[person].salary;
        break;
    case 7:
        person = find_commercial_manager(team);
        this_salary = commercial_managers[person].salary;
        break;
    }
    for (the_assistant = 0; the_assistant < 5; the_assistant = 1 + the_assistant) {
        switch(param_2) {
        case 4:
            this_salary = this_salary + (int)designers[person].assistants[the_assistant] *
                designers[person].assistant_salary[the_assistant];
            break;
        case 5:
            this_salary = this_salary + (int)*(short *)(&(unsigned char)DAT_006ac4fc + the_assistant * 2 + person * 0x4c) *
                *(int *)(&DAT_006ac506 + the_assistant * 4 + person * 0x4c);
            break;
        case 6:
            this_salary = this_salary + (int)mechanics[person].assistants[the_assistant] *
                mechanics[person].assistant_salary[the_assistant];
            break;
        case 7:
            this_salary = this_salary + (int)commercial_managers[person].assistants[the_assistant] *
                commercial_managers[person].assistant_salary[the_assistant];
            break;
        }
    }
    return this_salary;
}
