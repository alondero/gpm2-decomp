// MATCH: exact
// Oracle function at virtual address 0x004c2d30.

#include "staff.h"
#include "team.h"

struct block_8 { char bytes[8]; };
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();

struct block_8 work_on_line(int team, int line)
{
    int local_18_b;
    int person_index;
    int local_10_f;
    char local_c_g[4];
    short local_8;
    int local_4_l;

    person_index = find_designer(team);
    local_18_b = (char)designers[person_index].ability * 0xa;
    local_18_b += designers[person_index].assistants[1];
    local_18_b += designers[person_index].assistants[2] * 2;
    local_18_b += designers[person_index].assistants[3] * 3;
    local_18_b += designers[person_index].assistants[4] * 5;
    local_18_b = (unsigned int)(teams[team].line_share[0].line[line] * teams[team].line_share[0].overall * local_18_b) / 0x190;
    person_index = find_engineer(team);
    local_4_l = (char)engineers[person_index].ability * 0xf;
    local_4_l += engineers[person_index].assistants[1];
    local_4_l += engineers[person_index].assistants[2] * 2;
    local_4_l += engineers[person_index].assistants[3] * 5;
    local_4_l += engineers[person_index].assistants[4] * 7;
    local_4_l = (unsigned int)(teams[team].line_share[1].line[line] * teams[team].line_share[1].overall * local_4_l) / 0x190;
    person_index = find_mechanic(team);
    local_10_f = (char)mechanics[person_index].ability * 5;
    local_10_f += mechanics[person_index].assistants[1];
    local_10_f += mechanics[person_index].assistants[2] * 2;
    local_10_f += mechanics[person_index].assistants[3] * 5;
    local_10_f += mechanics[person_index].assistants[4] * 0xa;
    local_10_f = (unsigned int)(teams[team].line_share[2].line[line] * teams[team].line_share[2].overall * local_10_f) / 0x190;
    *(short *)local_c_g = local_18_b;
    local_8 = local_4_l;
    *(short *)((local_c_g + 2)) = local_10_f;
    return *(struct block_8 *)local_c_g;
}
