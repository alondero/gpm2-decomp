// MATCH: exact
// Oracle function at virtual address 0x004c1e10.

#include "rules.h"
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
extern int unused_0;
extern int unused_1;
extern int unused_2;
extern unsigned char DAT_0069cf0c;
extern short race_index;
struct week_work { short design; short mechanics; short engineering; short unknown_06; };
extern int find_designer();
extern struct week_work work_on_line();
extern int team_has_test_car();
extern int send_mail();
extern int rand();

void advance_lines(int team)
{
    int local_11;
    int local_6;
    int local_5;
    int local_7;
    struct week_work week_work_l;
    int local_c_g;
    int k;
    int local_70_b[9] = {0x3e8, 0x3e8, 0x6d6, 0x177, 0x1f4, 0x2ee, 0x2ee, 0x258, 0x384};
    int local_2[9] = {0x384, 0x384, 0x384, 0x96, 0x46, 0x50, 0x50, 0x46, 0x64};
    int local_1;
    int local_15;
    int local_14;
    int line_progress_n_9;
    int local_3[11] = {0xa, 0xa, 0xa, 0xa, 0xa, 0xa, 0xa, 0xa, 0xa, 0xa, 0xa};
    int local_4c_a[10];
    int count_7;
    int local_20_c;
    int local_1c;
    int local_18_c;
    int local_14_c;
    int local_10_g;
    int local_8;
    int unread_8;

    unread_8 = 0;
    count_7 = 0;
    for (k = 0; k < 9; k++) {
        local_4c_a[k] = teams[team].line_progress[k] / 0xa;
        if (teams[team].line_progress[k] < 0x64) {
            week_work_l = work_on_line(team, k);
            local_15 = week_work_l.design;
            local_10_g = local_15;
            local_18_c = week_work_l.engineering;
            local_14 = local_18_c;
            local_20_c = week_work_l.mechanics;
            local_8 = local_20_c;
            if (rules.races_in_season - 1 == race_index) {
                local_18_c <<= 2;
                local_15 <<= 2;
                local_20_c <<= 2;
            }
            if (team_has_test_car(team) != 0) {
                local_18_c = local_18_c * 0x69;
                local_15 = local_15 * 0x69;
                local_20_c = local_20_c * 0x69;
                local_18_c = (unsigned int)local_18_c / 0x64;
                local_15 = (unsigned int)local_15 / 0x64;
                local_20_c = (unsigned int)local_20_c / 0x64;
            }
            local_14_c = teams[team].line_progress[k] / 0xa * local_2[k] + local_70_b[k];
            *(unsigned int *)&local_14_c >>= 2;
            line_progress_n_9 = teams[team].line_progress[k];
            while (teams[team].line_progress[k] / 0xa * 0xa + 0xa > line_progress_n_9) {
                local_1 = local_3[line_progress_n_9 / 0xa];
                line_progress_n_9 += local_1;
                count_7++;
                if (count_7 > 0xa) {
                    break;
                }
            }
            if (count_7 != 0) {
                local_14_c = local_14_c * count_7;
            }
            teams[team].line_needed[k].design = local_14_c;
            teams[team].line_needed[k].engineering = local_14_c;
            teams[team].line_needed[k].mechanics = local_14_c;
            if ((unsigned int)teams[team].line_done[k].design < local_14_c) {
                teams[team].line_done[k].design += local_15;
            }
            if ((unsigned int)teams[team].line_done[k].design >= (unsigned int)local_14_c >> 1) {
                if ((unsigned int)teams[team].line_done[k].engineering < local_14_c) {
                    teams[team].line_done[k].engineering += local_18_c;
                }
                if ((unsigned int)teams[team].line_done[k].engineering >= (unsigned int)local_14_c >> 1) {
                    if ((unsigned int)teams[team].line_done[k].mechanics < (unsigned int)local_14_c >> 2) {
                        teams[team].line_done[k].mechanics += local_20_c;
                    }
                    if (((unsigned int)teams[team].line_done[k].design < local_14_c || (unsigned int)teams[team].line_done[k].engineering < local_14_c) && (unsigned int)teams[team].line_done[k].mechanics >= (unsigned int)(local_14_c * 0x5a) / 0x190) {
                        teams[team].line_done[k].mechanics = (unsigned int)(local_14_c * 0x5a) / 0x190;
                    }
                }
            }
            local_c_g = 0;
            if ((unsigned int)teams[team].line_done[k].design >= local_14_c) {
                local_c_g |= 1;
            }
            else {
                local_c_g |= 2;
            }
            if ((unsigned int)teams[team].line_done[k].design >= (unsigned int)local_14_c >> 1) {
                if ((unsigned int)teams[team].line_done[k].engineering >= local_14_c) {
                    local_c_g |= 4;
                }
                else {
                    if ((unsigned int)teams[team].line_done[k].engineering > 0) {
                        local_c_g |= 8;
                    }
                    else {
                        local_c_g |= 0x10;
                    }
                }
            }
            if ((unsigned int)teams[team].line_done[k].design >= local_14_c && (unsigned int)teams[team].line_done[k].engineering >= local_14_c && (unsigned int)teams[team].line_done[k].mechanics >= (unsigned int)local_14_c >> 2) {
                teams[team].line_progress[k] = (unsigned char)local_3[teams[team].line_progress[k] / 0xa] + teams[team].line_progress[k];
                if (teams[team].line_progress[k] / 0xa != local_4c_a[k]) {
                    local_c_g |= 0x20;
                    teams[team].line_done[k].mechanics = 0;
                    teams[team].line_done[k].engineering = teams[team].line_done[k].mechanics;
                    teams[team].line_done[k].design = teams[team].line_done[k].engineering;
                    if (teams[team].line_progress[k] >= 0x64) {
                        teams[team].line_share[0].line[k] = 0;
                        teams[team].line_share[1].line[k] = 0;
                        teams[team].line_share[2].line[k] = 0;
                    }
                }
                else {
                    local_c_g |= 0x40;
                }
            }
            else {
                if ((unsigned int)teams[team].line_done[k].mechanics > 0) {
                    local_c_g |= 0x40;
                }
            }
            local_1c = 0;
            if ((~local_c_g & 0x20) != 0) {
                local_5 = 0;
                local_7 = 0;
                local_11 = 0;
                local_6 = local_c_g;
                if ((unsigned int)teams[team].line_done[k].design < local_14_c) {
                    if (local_15 == 0) {
                        local_c_g |= 0x80;
                    }
                    else {
                        local_5 = (unsigned int)(local_14_c - teams[team].line_done[k].design) / local_10_g;
                    }
                }
                if ((unsigned int)teams[team].line_done[k].engineering < local_14_c) {
                    if (local_18_c == 0) {
                        local_c_g |= 0x100;
                    }
                    else {
                        local_7 = (unsigned int)(local_14_c - teams[team].line_done[k].engineering) / local_14;
                    }
                }
                if ((unsigned int)teams[team].line_done[k].mechanics < (unsigned int)local_14_c >> 2) {
                    if (local_20_c == 0) {
                        local_c_g |= 0x200;
                    }
                    else {
                        local_11 = (unsigned int)(((unsigned int)local_14_c >> 2) - teams[team].line_done[k].mechanics) / local_8;
                    }
                }
                if (local_c_g == local_6) {
                    local_1c = (local_7 >> 1 > local_5 >> 1 ? local_7 >> 1 : local_5 >> 1) + (local_7 >> 1 > local_11 ? local_7 >> 1 : local_11) + (local_5 >> 1);
                    switch (designers[find_designer(team)].ability) {
                    case 0:
                    case 1:
                        local_1c = -3;
                        break;
                    case 2:
                    case 3:
                        if (race_index < 6) {
                            local_1c = -2;
                        }
                        else {
                            local_1c = -1;
                        }
                        break;
                    case 4:
                    case 5:
                        local_1c += rand() * 0xa / 0x7fff - rand() * 5 / 0x7fff;
                        break;
                    case 6:
                    case 7:
                        local_1c += rand() * 6 / 0x7fff - rand() * 3 / 0x7fff;
                        break;
                    }
                }
            }
            if (teams[team].line_progress[k] > 0x64) {
                teams[team].line_progress[k] = 0x64;
            }
            if (teams[team].line_share[0].line[k] != 0 || teams[team].line_share[1].line[k] != 0 || teams[team].line_share[2].line[k] != 0) {
                send_mail(team, 0, 1, 0, k, local_c_g, local_1c, teams[team].line_done[k].design, teams[team].line_done[k].engineering, teams[team].line_done[k].mechanics, local_14_c, local_3[teams[team].line_progress[k] / 0xa], -1);
            }
        }
        if (teams[team].line_progress[k] > 0x64) {
            teams[team].line_progress[k] = 0x64;
        }
    }
}
