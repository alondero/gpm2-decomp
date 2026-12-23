// MATCH: exact
// Oracle function at virtual address 0x004c2d30.

#include "staff.h"
#include "team.h"

struct week_work { short design; short mechanics; short engineering; short unknown_06; };
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();

struct week_work work_on_line(int team, int line)
{
    int local_18_b;
    int person_index;
    int local_10_f;
    struct week_work week_work_p;
    int local_4_l;

    person_index = find_designer(team);
    local_18_b = designers[person_index].ability * 0xa;
    local_18_b += designers[person_index].assistants[1];
    local_18_b += designers[person_index].assistants[2] * 2;
    local_18_b += designers[person_index].assistants[3] * 3;
    local_18_b += designers[person_index].assistants[4] * 5;
    local_18_b = (unsigned int)(teams[team].line_share[0].line[line] * teams[team].line_share[0].overall * local_18_b) / 0x190;
    person_index = find_engineer(team);
    local_4_l = engineers[person_index].ability * 0xf;
    local_4_l += engineers[person_index].assistants[1];
    local_4_l += engineers[person_index].assistants[2] * 2;
    local_4_l += engineers[person_index].assistants[3] * 5;
    local_4_l += engineers[person_index].assistants[4] * 7;
    local_4_l = (unsigned int)(teams[team].line_share[1].line[line] * teams[team].line_share[1].overall * local_4_l) / 0x190;
    person_index = find_mechanic(team);
    local_10_f = mechanics[person_index].ability * 5;
    local_10_f += mechanics[person_index].assistants[1];
    local_10_f += mechanics[person_index].assistants[2] * 2;
    local_10_f += mechanics[person_index].assistants[3] * 5;
    local_10_f += mechanics[person_index].assistants[4] * 0xa;
    local_10_f = (unsigned int)(teams[team].line_share[2].line[line] * teams[team].line_share[2].overall * local_10_f) / 0x190;
    week_work_p.design = local_18_b;
    week_work_p.engineering = local_4_l;
    week_work_p.mechanics = local_10_f;
    return week_work_p;
}
