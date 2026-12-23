// MATCH: exact
// Oracle function at virtual address 0x00423b40.

#include "staff.h"
#include "team.h"

extern int unused_0;
int limit_unemployed_staff(unsigned int role, int person);
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);

void hire_department_head(int role, int person, int team, unsigned int salary, unsigned int contract_length,
    unsigned int race_bonus, unsigned int championship_bonus)
{
    struct {
        int assistant;
        int cached;
        int assistants;
        int old_head;
        unsigned int assistant_salary;
    } frame;

    frame.old_head = find_designer(team);
    frame.cached = (char)designers[person].team;
    switch(role) {
    case 4:
        designers[frame.old_head].last_team = designers[frame.old_head].team;
        designers[person].last_team = designers[person].team;
        designers[frame.old_head].contract_length = 1;
        designers[frame.old_head].team = designers[person].team;
        designers[person].team = (unsigned char)team;
        designers[person].salary = salary;
        designers[person].contract_length = contract_length;
        designers[person].contract_left = (unsigned char)contract_length;
        designers[person].race_bonus = race_bonus;
        designers[person].championship_bonus = championship_bonus;
        for (frame.assistant = 0; frame.assistant < 5; frame.assistant = frame.assistant + 1) {
            frame.assistants = designers[(&frame.old_head)[0]].assistants[frame.assistant];
            frame.assistant_salary = designers[frame.old_head].assistant_salary[frame.assistant];
            designers[(&frame.old_head)[0]].assistants[frame.assistant] =
                designers[person].assistants[frame.assistant];
            designers[frame.old_head].assistant_salary[frame.assistant] =
                designers[person].assistant_salary[frame.assistant];
            designers[person].assistants[frame.assistant] = frame.assistants;
            designers[person].assistant_salary[frame.assistant] = frame.assistant_salary;
        }
        teams[team].staff_talks[0][person] = 0;
        limit_unemployed_staff(role, frame.old_head);
        break;
    case 5:
        frame.old_head = find_engineer(team);
        frame.cached = (char)engineers[person].team;
        engineers[frame.old_head].last_team = engineers[frame.old_head].team;
        engineers[person].last_team = engineers[person].team;
        engineers[frame.old_head].contract_length = 1;
        engineers[frame.old_head].team = engineers[person].team;
        engineers[person].team = (unsigned char)team;
        engineers[person].salary = salary;
        engineers[person].contract_length = contract_length;
        engineers[person].race_bonus = race_bonus;
        engineers[person].championship_bonus = championship_bonus;
        for (frame.assistant = 0; frame.assistant < 5; frame.assistant = frame.assistant + 1) {
            frame.assistants = engineers[(&frame.old_head)[0]].assistants[frame.assistant];
            frame.assistant_salary = engineers[frame.old_head].assistant_salary[frame.assistant];
            engineers[(&frame.old_head)[0]].assistants[frame.assistant] =
                engineers[person].assistants[frame.assistant];
            engineers[frame.old_head].assistant_salary[frame.assistant] =
                engineers[person].assistant_salary[frame.assistant];
            engineers[person].assistants[frame.assistant] = frame.assistants;
            engineers[person].assistant_salary[frame.assistant] = frame.assistant_salary;
        }
        teams[team].staff_talks[2][person] = 0;
        limit_unemployed_staff(role, frame.old_head);
        break;
    case 6:
        frame.old_head = find_mechanic(team);
        frame.cached = (char)mechanics[person].team;
        mechanics[frame.old_head].last_team = mechanics[frame.old_head].team;
        mechanics[person].last_team = mechanics[person].team;
        mechanics[frame.old_head].contract_length = 1;
        mechanics[frame.old_head].team = mechanics[person].team;
        mechanics[person].team = (unsigned char)team;
        mechanics[person].salary = salary;
        mechanics[person].contract_length = contract_length;
        mechanics[person].race_bonus = race_bonus;
        mechanics[person].championship_bonus = championship_bonus;
        for (frame.assistant = 0; frame.assistant < 5; frame.assistant = frame.assistant + 1) {
            frame.assistants = mechanics[(&frame.old_head)[0]].assistants[frame.assistant];
            frame.assistant_salary = mechanics[frame.old_head].assistant_salary[frame.assistant];
            mechanics[(&frame.old_head)[0]].assistants[frame.assistant] =
                mechanics[person].assistants[frame.assistant];
            mechanics[frame.old_head].assistant_salary[frame.assistant] =
                mechanics[person].assistant_salary[frame.assistant];
            mechanics[person].assistants[frame.assistant] = frame.assistants;
            mechanics[person].assistant_salary[frame.assistant] = frame.assistant_salary;
        }
        teams[team].staff_talks[1][person] = 0;
        limit_unemployed_staff(role, frame.old_head);
        break;
    case 7:
        frame.old_head = find_commercial_manager(team);
        frame.cached = (char)commercial_managers[person].team;
        commercial_managers[frame.old_head].last_team = commercial_managers[frame.old_head].team;
        commercial_managers[person].last_team = commercial_managers[person].team;
        commercial_managers[frame.old_head].contract_length = 1;
        commercial_managers[frame.old_head].team = commercial_managers[person].team;
        commercial_managers[person].team = (unsigned char)team;
        commercial_managers[person].salary = salary;
        commercial_managers[person].contract_length = contract_length;
        commercial_managers[person].commission = (unsigned char)race_bonus;
        for (frame.assistant = 0; frame.assistant < 5; frame.assistant = frame.assistant + 1) {
            frame.assistants = commercial_managers[frame.old_head].assistants[frame.assistant];
            frame.assistant_salary = commercial_managers[frame.old_head].assistant_salary[frame.assistant];
            commercial_managers[frame.old_head].assistants[frame.assistant] =
                commercial_managers[person].assistants[frame.assistant];
            commercial_managers[frame.old_head].assistant_salary[frame.assistant] =
                commercial_managers[person].assistant_salary[frame.assistant];
            commercial_managers[person].assistants[frame.assistant] = frame.assistants;
            commercial_managers[person].assistant_salary[frame.assistant] = frame.assistant_salary;
        }
        teams[team].staff_talks[3][person] = 0;
        limit_unemployed_staff(role, frame.old_head);
        break;
    }
    teams[team].contracts[role - 4].person = 0x21;
}
