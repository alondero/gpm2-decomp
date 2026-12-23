// MATCH: exact
// Oracle function at virtual address 0x00476d50.

#include "team.h"

struct week_work { short design; short mechanics; short engineering; short unknown_06; };
extern struct week_work work_on_line();

int technology_cost(int team, int line)
{
    int local_38_b[9] = {0x3e8, 0x3e8, 0x7d0, 0x32, 0xa, 0xc8, 0x15e, 0x64, 0x1f4};
    int the_result_a;
    short local_1;
    int local_5[9] = {0x1f4, 0x1f4, 0x1f4, 0xa, 5, 0x32, 0x32, 0xa, 0x19};
    short local_14_b;
    struct week_work week_work_p;
    int local_8;
    short local_4_l;

    week_work_p = work_on_line(team, line);
    local_1 = week_work_p.design + 1;
    local_4_l = week_work_p.engineering + 1;
    local_14_b = week_work_p.mechanics + 1;
    if (teams[team].line_progress[line] != 0) {
        *(short *)&local_8 = teams[team].line_progress[line] / 0xa * local_5[line] + local_38_b[line];
        the_result_a = (local_8 & 0xffff) * 0x64;
    }
    else {
        the_result_a = 0x3e8;
    }
    return the_result_a;
}
