// MATCH: exact
// Oracle function at virtual address 0x00419950.

#include "engine.h"
#include "driver.h"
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
extern int unused_15;
extern int unused_16;
extern int unused_0;
extern int unused_1;
extern char DAT_0069defe[];
extern char DAT_0069f2a6[];
extern int sponsor_order;
extern int DAT_006b7434;
extern short player_team;
extern int find_largest_bonuses();
extern int contract_is_signed();
extern int contract_races_to_come();

int driver_reply(int team, int driver, int salary, int races, int race_bonus, int championship_bonus_2, int role)
{
    int the_race_bonus;
    int this_position;
    int contract_races_left_2;
    int the_team;
    int local_18_b;
    int local_14_b;
    int championship_bonus;
    int local_c_g;
    int salary_p;
    int this_morale;
    int driver_talks_n;

    if (contract_is_signed(team, role) != 0 && (local_14_b = contract_races_to_come(player_team, role)) != 0 && local_14_b < races) {
        return 0x4b;
    }
    driver_talks_n = (int)(&teams[team].driver_talks[(&driver)[0]]);
    salary_p = drivers[driver].salary;
    contract_races_left_2 = drivers[driver].contract_races_left;
    the_team = drivers[driver].team;
    the_race_bonus = drivers[driver].race_bonus;
    championship_bonus = drivers[driver].championship_bonus;
    this_morale = teams[the_team].morale;
    if (*(unsigned char *)(driver_talks_n) >= 5) {
        if ((the_team + 0) == team && contract_races_left_2 == 0) {
            return 0x47;
        }
        else {
            return -1;
        }
    }
    (*(char *)(driver_talks_n))++;
    if (drivers[driver].pays_to_drive != 0) {
        if (drivers[driver].asking_price * 0xb / 0xa < salary) {
            return 0x12;
        }
        else {
            return 0;
        }
    }
    if (races > 0x30) {
        return 0x10;
    }
    if ((the_team + 0) == team) {
        if (salary_p < salary) {
            local_18_b = (teams[the_team].position - teams[the_team].last_position) + 1;
            if (local_18_b > 0 && (local_18_b * 5 + 0x64) * salary_p / 0x64 > salary) {
                return 2;
            }
            if (contract_races_left_2 > races) {
                return 0xd;
            }
            if (contract_races_left_2 < races) {
                local_c_g = salary_p + salary_p * 5 / 0x64;
                local_c_g += (races >> 4) * salary_p * 5 / 0x64;
                if ((salary + 0) < local_c_g) {
                    return 9;
                }
            }
            if (the_race_bonus > race_bonus) {
                return 6;
            }
            if (championship_bonus > championship_bonus_2) {
                return 6;
            }
            return 0;
        }
        else {
            if (drivers[driver].team == the_team) {
                if (salary_p > salary) {
                    if (salary * 0x64 / 0x5a >= salary_p) {
                        return 9;
                    }
                    if (salary * 0x64 / 0x4b >= salary_p) {
                        return 0xa;
                    }
                    if (this_morale < 2) {
                        return 0xb;
                    }
                }
                else {
                    if (salary_p == salary) {
                        return 0xe;
                    }
                }
            }
            else {
                if (salary * 0x64 / 0x5a >= salary_p) {
                    return 2;
                }
                if (salary * 0x64 / 0x4b >= salary_p) {
                    return 3;
                }
                if (this_morale < 2) {
                    return 4;
                }
            }
            return 1;
        }
    }
    if ((0x78 - (5 - (char)drivers[driver].character) * 5) * salary_p / 0x64 > salary) {
        return 1;
    }
    if ((0x6e - (5 - (char)drivers[driver].ambition) * 2) * salary_p / 0x64 > salary) {
        return 1;
    }
    if (races < 0x10 && drivers[driver].fame > 0x10) {
        return 5;
    }
    switch (this_morale) {
    case 0:
        local_18_b = 0x32;
        break;
    case 1:
        local_18_b = 0x64;
        break;
    case 2:
        local_18_b = 0x69;
        break;
    case 3:
        local_18_b = 0x6e;
        break;
    case 4:
        local_18_b = 0x7d;
        break;
    }
    if (drivers[driver].seat == 2) {
        local_18_b -= 5;
    }
    if (teams[the_team].position < *(unsigned char *)(DAT_0069f2a6 + team * 0xe78)) {
        this_position = teams[team].position - teams[the_team].position;
        local_18_b += this_position * 0xa;
        if (teams[team].position - teams[the_team].position >= 7 - (char)drivers[driver].ambition) {
            return 0x11;
        }
    }
    this_position = local_18_b > 0 ? local_18_b : 0;
    if (teams[team].home_circuit == drivers[driver].country) {
        local_18_b -= 5;
    }
    if (engines[teams[team].engine].country == drivers[driver].country) {
        local_18_b -= 5;
    }
    local_18_b = local_18_b > 0 ? local_18_b : 0;
    if (salary_p * local_18_b / 0x64 > salary && this_morale > 2) {
        return 9;
    }
    if (salary_p * this_position / 0x64 > salary) {
        return 3;
    }
    if (this_morale > 2 && races < 0x10) {
        if (teams[the_team].position < *(unsigned char *)(DAT_0069f2a6 + team * 0xe78) && races < 0x1f) {
            return 0xd;
        }
        else {
            return 0xc;
        }
    }
    if (teams[the_team].position < 3 && the_race_bonus > race_bonus && championship_bonus > championship_bonus_2) {
        find_largest_bonuses();
        if (sponsor_order * 0x4b / 0x64 > race_bonus || DAT_006b7434 * 0x4b / 0x64 > championship_bonus_2) {
            return 6;
        }
    }
    if (drivers[driver].team >= 0xd) {
    }
    else {
        if ((teams[drivers[driver].team].control == 1 || teams[drivers[driver].team].control == 0) && drivers[driver].seat < 2 && role == 2) {
            return 7;
        }
    }
    if (role == 1 && drivers[driver].seat == 0 && teams[the_team].position < *(unsigned char *)(DAT_0069f2a6 + team * 0xe78)) {
        return 8;
    }
    if (teams[player_team].dismissals > 5) {
        return 0xf;
    }
    return 0;
}
