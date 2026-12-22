// MATCH: exact
// Oracle function at virtual address 0x004c1e10.

#include "staff.h"
#include "team.h"

extern unsigned char races_in_season;
extern short race_index;
struct block_8 { char bytes[8]; };
extern int find_designer();
extern struct block_8 work_on_line();
extern int team_has_test_car();
extern int send_mail();
extern int rand();

void advance_lines(int team)
{
    int local_ec;
    int local_e4_i;
    int local_e0_i;
    int local_e8_i;
    char local_dc_g[8];
    int local_c_g;
    int a;
    int local_d0_i;
    int local_cc_g;
    int local_c8_i;
    int local_c4_i;
    int local_c0_i;
    int local_bc_g;
    int local_b8_i;
    int local_b4_i;
    int local_b0_i;
    int local_ac_h;
    int local_a8_i;
    int local_a4_i;
    int local_a0_i;
    int local_9c;
    int local_98_b;
    int local_94_b;
    int local_90_b;
    int local_8c_a;
    int local_88_b;
    int local_84_b;
    int local_80_b;
    int local_7c_a;
    int local_78_b;
    int line_progress_n;
    int local_70_b;
    int local_6c_a;
    int local_68_b;
    int local_64_b;
    int local_60_c;
    int local_5c;
    int local_58_b;
    int local_54_c;
    int local_50_c;
    char local_4c_a[40];
    int count_7;
    int local_20_c;
    int local_1c;
    int local_18_c;
    int local_14_c;
    int local_10_g;
    int local_8;
    int local_4_l;

    local_70_b = 0x3e8;
    local_6c_a = 0x3e8;
    local_68_b = 0x6d6;
    local_64_b = 0x177;
    local_60_c = 0x1f4;
    local_5c = 0x2ee;
    local_58_b = 0x2ee;
    local_54_c = 0x258;
    local_50_c = 0x384;
    local_a4_i = 0x384;
    local_a0_i = 0x384;
    local_9c = 0x384;
    local_98_b = 0x96;
    local_94_b = 0x46;
    local_90_b = 0x50;
    local_8c_a = 0x50;
    local_88_b = 0x46;
    local_84_b = 0x64;
    local_d0_i = 0xa;
    local_cc_g = 0xa;
    local_c8_i = 0xa;
    local_c4_i = 0xa;
    local_c0_i = 0xa;
    local_bc_g = 0xa;
    local_b8_i = 0xa;
    local_b4_i = 0xa;
    local_b0_i = 0xa;
    local_ac_h = 0xa;
    local_a8_i = 0xa;
    local_4_l = 0;
    count_7 = 0;
    for (a = 0; a < 9; a++) {
        *(int *)(local_4c_a + a * 4) = teams[team].line_progress[a] / 0xa;
        if (teams[team].line_progress[a] < 0x64) {
            *(struct block_8 *)local_dc_g = work_on_line(team, a);
            local_7c_a = *(short *)local_dc_g;
            local_10_g = local_7c_a;
            local_18_c = *(short *)((local_dc_g + 4));
            local_78_b = local_18_c;
            local_20_c = *(short *)((local_dc_g + 2));
            local_8 = local_20_c;
            if (races_in_season - 1 == race_index) {
                local_18_c <<= 2;
                local_7c_a <<= 2;
                local_20_c <<= 2;
            }
            if (team_has_test_car(team) != 0) {
                local_18_c = local_18_c * 0x69;
                local_7c_a = local_7c_a * 0x69;
                local_20_c = local_20_c * 0x69;
                local_18_c = (unsigned int)local_18_c / 0x64;
                local_7c_a = (unsigned int)local_7c_a / 0x64;
                local_20_c = (unsigned int)local_20_c / 0x64;
            }
            local_14_c = teams[team].line_progress[a] / 0xa * *(int *)((char *)&local_a4_i + a * 4) + *(int *)((char *)&local_70_b + a * 4);
            *(unsigned int *)&local_14_c >>= 2;
            line_progress_n = teams[team].line_progress[a];
            while (teams[team].line_progress[a] / 0xa * 0xa + 0xa > line_progress_n) {
                local_80_b = *(int *)((char *)&local_d0_i + line_progress_n / 0xa * 4);
                line_progress_n += local_80_b;
                count_7++;
                if (count_7 > 0xa) {
                    break;
                }
            }
            if (count_7 != 0) {
                local_14_c = local_14_c * count_7;
            }
            teams[team].line_needed[a].design = local_14_c;
            teams[team].line_needed[a].engineering = local_14_c;
            teams[team].line_needed[a].mechanics = local_14_c;
            if ((unsigned int)teams[team].line_done[a].design < local_14_c) {
                teams[team].line_done[a].design += local_7c_a;
            }
            if ((unsigned int)teams[team].line_done[a].design >= (unsigned int)local_14_c >> 1) {
                if ((unsigned int)teams[team].line_done[a].engineering < local_14_c) {
                    teams[team].line_done[a].engineering += local_18_c;
                }
                if ((unsigned int)teams[team].line_done[a].engineering >= (unsigned int)local_14_c >> 1) {
                    if ((unsigned int)teams[team].line_done[a].mechanics < (unsigned int)local_14_c >> 2) {
                        teams[team].line_done[a].mechanics += local_20_c;
                    }
                    if (((unsigned int)teams[team].line_done[a].design < local_14_c || (unsigned int)teams[team].line_done[a].engineering < local_14_c) && (unsigned int)teams[team].line_done[a].mechanics >= (unsigned int)(local_14_c * 0x5a) / 0x190) {
                        teams[team].line_done[a].mechanics = (unsigned int)(local_14_c * 0x5a) / 0x190;
                    }
                }
            }
            local_c_g = 0;
            if ((unsigned int)teams[team].line_done[a].design >= local_14_c) {
                local_c_g |= 1;
            }
            else {
                local_c_g |= 2;
            }
            if ((unsigned int)teams[team].line_done[a].design >= (unsigned int)local_14_c >> 1) {
                if ((unsigned int)teams[team].line_done[a].engineering >= local_14_c) {
                    local_c_g |= 4;
                }
                else {
                    if ((unsigned int)teams[team].line_done[a].engineering > 0) {
                        local_c_g |= 8;
                    }
                    else {
                        local_c_g |= 0x10;
                    }
                }
            }
            if ((unsigned int)teams[team].line_done[a].design >= local_14_c && (unsigned int)teams[team].line_done[a].engineering >= local_14_c && (unsigned int)teams[team].line_done[a].mechanics >= (unsigned int)local_14_c >> 2) {
                teams[team].line_progress[a] = *(unsigned char *)((char *)&local_d0_i + teams[team].line_progress[a] / 0xa * 4) + teams[team].line_progress[a];
                if (teams[team].line_progress[a] / 0xa != *(int *)(local_4c_a + a * 4)) {
                    local_c_g |= 0x20;
                    teams[team].line_done[a].mechanics = 0;
                    teams[team].line_done[a].engineering = teams[team].line_done[a].mechanics;
                    teams[team].line_done[a].design = teams[team].line_done[a].engineering;
                    if (teams[team].line_progress[a] >= 0x64) {
                        teams[team].line_share[0].line[a] = 0;
                        teams[team].line_share[1].line[a] = 0;
                        teams[team].line_share[2].line[a] = 0;
                    }
                }
                else {
                    local_c_g |= 0x40;
                }
            }
            else {
                if ((unsigned int)teams[team].line_done[a].mechanics > 0) {
                    local_c_g |= 0x40;
                }
            }
            local_1c = 0;
            if ((~local_c_g & 0x20) != 0) {
                local_e0_i = 0;
                local_e8_i = 0;
                local_ec = 0;
                local_e4_i = local_c_g;
                if ((unsigned int)teams[team].line_done[a].design < local_14_c) {
                    if (local_7c_a == 0) {
                        local_c_g |= 0x80;
                    }
                    else {
                        local_e0_i = (unsigned int)(local_14_c - teams[team].line_done[a].design) / local_10_g;
                    }
                }
                if ((unsigned int)teams[team].line_done[a].engineering < local_14_c) {
                    if (local_18_c == 0) {
                        local_c_g |= 0x100;
                    }
                    else {
                        local_e8_i = (unsigned int)(local_14_c - teams[team].line_done[a].engineering) / local_78_b;
                    }
                }
                if ((unsigned int)teams[team].line_done[a].mechanics < (unsigned int)local_14_c >> 2) {
                    if (local_20_c == 0) {
                        local_c_g |= 0x200;
                    }
                    else {
                        local_ec = (unsigned int)(((unsigned int)local_14_c >> 2) - teams[team].line_done[a].mechanics) / local_8;
                    }
                }
                if (local_c_g == local_e4_i) {
                    local_1c = (local_e8_i >> 1 > local_e0_i >> 1 ? local_e8_i >> 1 : local_e0_i >> 1) + (local_e8_i >> 1 > local_ec ? local_e8_i >> 1 : local_ec) + (local_e0_i >> 1);
                    switch ((char)designers[find_designer(team)].ability) {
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
            if (teams[team].line_progress[a] > 0x64) {
                teams[team].line_progress[a] = 0x64;
            }
            if (teams[team].line_share[0].line[a] != 0 || teams[team].line_share[1].line[a] != 0 || teams[team].line_share[2].line[a] != 0) {
                send_mail(team, 0, 1, 0, a, local_c_g, local_1c, teams[team].line_done[a].design, teams[team].line_done[a].engineering, teams[team].line_done[a].mechanics, local_14_c, *(int *)((char *)&local_d0_i + teams[team].line_progress[a] / 0xa * 4), -1);
            }
        }
        if (teams[team].line_progress[a] > 0x64) {
            teams[team].line_progress[a] = 0x64;
        }
    }
}
