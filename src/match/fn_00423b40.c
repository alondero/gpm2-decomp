// MATCH: exact
// Oracle function at virtual address 0x00423b40.

#include "staff.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int unused_12;
extern int unused_13;
extern int unused_14;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006b3d4c;
int limit_unemployed_staff(unsigned int role, int person);
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);

void hire_department_head(int role, int person, int team, unsigned int param_4, unsigned int param_5,
    unsigned int param_6, unsigned int param_7)
{
    struct {
        int assistant;
        int cached;
        int assistants;
        int iVar3;
        unsigned int assistant_salary;
    } frame;

    frame.iVar3 = find_designer(team);
    frame.cached = (char)designers[person].team;
    switch(role) {
    case 4:
        designers[frame.iVar3].last_team = designers[frame.iVar3].team;
        designers[person].last_team = designers[person].team;
        designers[frame.iVar3].contract_length = 1;
        designers[frame.iVar3].team = designers[person].team;
        designers[person].team = (unsigned char)team;
        designers[person].salary = param_4;
        designers[person].contract_length = param_5;
        designers[person].contract_left = (unsigned char)param_5;
        designers[person].race_bonus = param_6;
        designers[person].championship_bonus = param_7;
        for (frame.assistant = 0; frame.assistant < 5; frame.assistant = frame.assistant + 1) {
            frame.assistants = *(short *)(&DAT_006b3d4c + (frame.iVar3 * 0x13) * 4 + frame.assistant * 2);
            frame.assistant_salary = designers[frame.iVar3].assistant_salary[frame.assistant];
            *(short *)(&DAT_006b3d4c + (frame.iVar3 * 0x13) * 4 + frame.assistant * 2) =
                designers[person].assistants[frame.assistant];
            designers[frame.iVar3].assistant_salary[frame.assistant] =
                designers[person].assistant_salary[frame.assistant];
            designers[person].assistants[frame.assistant] = frame.assistants;
            designers[person].assistant_salary[frame.assistant] = frame.assistant_salary;
        }
        teams[team].staff_talks[0][person] = 0;
        limit_unemployed_staff(role, frame.iVar3);
        break;
    case 5:
        frame.iVar3 = find_engineer(team);
        frame.cached = (char)engineers[person].team;
        engineers[frame.iVar3].last_team = engineers[frame.iVar3].team;
        engineers[person].last_team = engineers[person].team;
        engineers[frame.iVar3].contract_length = 1;
        engineers[frame.iVar3].team = engineers[person].team;
        engineers[person].team = (unsigned char)team;
        engineers[person].salary = param_4;
        engineers[person].contract_length = param_5;
        engineers[person].race_bonus = param_6;
        engineers[person].championship_bonus = param_7;
        for (frame.assistant = 0; frame.assistant < 5; frame.assistant = frame.assistant + 1) {
            frame.assistants = *(short *)(&DAT_006ac4fc + (frame.iVar3 * 0x13) * 4 + frame.assistant * 2);
            frame.assistant_salary = engineers[frame.iVar3].assistant_salary[frame.assistant];
            *(short *)(&DAT_006ac4fc + (frame.iVar3 * 0x13) * 4 + frame.assistant * 2) =
                engineers[person].assistants[frame.assistant];
            engineers[frame.iVar3].assistant_salary[frame.assistant] =
                engineers[person].assistant_salary[frame.assistant];
            engineers[person].assistants[frame.assistant] = frame.assistants;
            engineers[person].assistant_salary[frame.assistant] = frame.assistant_salary;
        }
        teams[team].staff_talks[2][person] = 0;
        limit_unemployed_staff(role, frame.iVar3);
        break;
    case 6:
        frame.iVar3 = find_mechanic(team);
        frame.cached = (char)mechanics[person].team;
        mechanics[frame.iVar3].last_team = mechanics[frame.iVar3].team;
        mechanics[person].last_team = mechanics[person].team;
        mechanics[frame.iVar3].contract_length = 1;
        mechanics[frame.iVar3].team = mechanics[person].team;
        mechanics[person].team = (unsigned char)team;
        mechanics[person].salary = param_4;
        mechanics[person].contract_length = param_5;
        mechanics[person].race_bonus = param_6;
        mechanics[person].championship_bonus = param_7;
        for (frame.assistant = 0; frame.assistant < 5; frame.assistant = frame.assistant + 1) {
            frame.assistants = *(short *)(&DAT_006ad16c + (frame.iVar3 * 0x13) * 4 + frame.assistant * 2);
            frame.assistant_salary = mechanics[frame.iVar3].assistant_salary[frame.assistant];
            *(short *)(&DAT_006ad16c + (frame.iVar3 * 0x13) * 4 + frame.assistant * 2) =
                mechanics[person].assistants[frame.assistant];
            mechanics[frame.iVar3].assistant_salary[frame.assistant] =
                mechanics[person].assistant_salary[frame.assistant];
            mechanics[person].assistants[frame.assistant] = frame.assistants;
            mechanics[person].assistant_salary[frame.assistant] = frame.assistant_salary;
        }
        teams[team].staff_talks[1][person] = 0;
        limit_unemployed_staff(role, frame.iVar3);
        break;
    case 7:
        frame.iVar3 = find_commercial_manager(team);
        frame.cached = (char)commercial_managers[person].team;
        commercial_managers[frame.iVar3].last_team = commercial_managers[frame.iVar3].team;
        commercial_managers[person].last_team = commercial_managers[person].team;
        commercial_managers[frame.iVar3].contract_length = 1;
        commercial_managers[frame.iVar3].team = commercial_managers[person].team;
        commercial_managers[person].team = (unsigned char)team;
        commercial_managers[person].salary = param_4;
        commercial_managers[person].contract_length = param_5;
        commercial_managers[person].commission = (unsigned char)param_6;
        for (frame.assistant = 0; frame.assistant < 5; frame.assistant = frame.assistant + 1) {
            frame.assistants = commercial_managers[frame.iVar3].assistants[frame.assistant];
            frame.assistant_salary = commercial_managers[frame.iVar3].assistant_salary[frame.assistant];
            commercial_managers[frame.iVar3].assistants[frame.assistant] =
                commercial_managers[person].assistants[frame.assistant];
            commercial_managers[frame.iVar3].assistant_salary[frame.assistant] =
                commercial_managers[person].assistant_salary[frame.assistant];
            commercial_managers[person].assistants[frame.assistant] = frame.assistants;
            commercial_managers[person].assistant_salary[frame.assistant] = frame.assistant_salary;
        }
        teams[team].staff_talks[3][person] = 0;
        limit_unemployed_staff(role, frame.iVar3);
        break;
    }
    teams[team].contracts[role - 4].person = 0x21;
}
