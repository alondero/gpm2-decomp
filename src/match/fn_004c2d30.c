// MATCH: exact
// Oracle function at virtual address 0x004c2d30.

#include "staff.h"
#include "team.h"

struct block_8 { char bytes[8]; };
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();

struct block_8 FUN_004c2d30(int param_1, int param_2)
{
    int local_18_b;
    int local_14_b;
    int local_10_f;
    char local_c_g[4];
    short local_8;
    int local_4_l;

    local_14_b = find_designer(param_1);
    local_18_b = (char)designers[local_14_b].ability * 0xa;
    local_18_b += designers[local_14_b].assistants[1];
    local_18_b += designers[local_14_b].assistants[2] * 2;
    local_18_b += designers[local_14_b].assistants[3] * 3;
    local_18_b += designers[local_14_b].assistants[4] * 5;
    local_18_b = (unsigned int)(teams[param_1].line_share[0].line[param_2] * teams[param_1].line_share[0].overall * local_18_b) / 0x190;
    local_14_b = find_engineer(param_1);
    local_4_l = (char)engineers[local_14_b].ability * 0xf;
    local_4_l += engineers[local_14_b].assistants[1];
    local_4_l += engineers[local_14_b].assistants[2] * 2;
    local_4_l += engineers[local_14_b].assistants[3] * 5;
    local_4_l += engineers[local_14_b].assistants[4] * 7;
    local_4_l = (unsigned int)(teams[param_1].line_share[1].line[param_2] * teams[param_1].line_share[1].overall * local_4_l) / 0x190;
    local_14_b = find_mechanic(param_1);
    local_10_f = (char)mechanics[local_14_b].ability * 5;
    local_10_f += mechanics[local_14_b].assistants[1];
    local_10_f += mechanics[local_14_b].assistants[2] * 2;
    local_10_f += mechanics[local_14_b].assistants[3] * 5;
    local_10_f += mechanics[local_14_b].assistants[4] * 0xa;
    local_10_f = (unsigned int)(teams[param_1].line_share[2].line[param_2] * teams[param_1].line_share[2].overall * local_10_f) / 0x190;
    *(short *)local_c_g = local_18_b;
    local_8 = local_4_l;
    *(short *)((local_c_g + 2)) = local_10_f;
    return *(struct block_8 *)local_c_g;
}
