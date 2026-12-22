// MATCH: exact
// Oracle function at virtual address 0x004bfa50.

#include "staff.h"
#include "driver.h"
#include "team.h"

extern unsigned char DAT_0069d24e;
extern unsigned char mechanic_names;
extern short race_index;
extern unsigned char DAT_006ac4ee;
extern unsigned char engineer_names;
extern unsigned char DAT_006ad15e;
extern unsigned char designer_names;
extern unsigned char commercial_manager_names;
extern unsigned char DAT_006b3d3e;
int team_with_next_staff(int kind, unsigned int person);
unsigned char * next_contract(int team, int role);
unsigned int driver_has_next_contract(unsigned int driver);
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);
int find_driver(unsigned int team, unsigned int seat);
int add_news(unsigned int kind, unsigned int subject, unsigned int other_subject);
unsigned int compare_unsigned();
int qsort();
int rand();
int strcpy();

void plan_computer_contracts(void)
{
    unsigned int auStack_6b4_7[32];
    int count_5;
    unsigned int auStack_8[32];
    int count_4;
    unsigned int team_n;
    int n;
    unsigned int person_6;
    unsigned int local_6;
    unsigned char abStack_59c_2[464];
    int count_3;
    int local_3c8;
    int contract_m;
    unsigned char *other_contract_9;
    int count_2;
    int the_count;
    unsigned int this_driver;
    unsigned int auStack_3b0_9[32];
    unsigned int auStack[78];
    unsigned int this_other_driver;
    unsigned int this_auStack_1f4[32];
    unsigned int auStack_2[14];
    unsigned int the_auStack_13c[78];

    team_n = 0;
    n = 0;
    the_count = 0;
    count_4 = 0;
    count_5 = 0;
    count_2 = 0;
    count_3 = 0;
    for (local_3c8 = 0; local_3c8 < 0xe; local_3c8 = local_3c8 + 1) {
        abStack_59c_2[local_3c8 * 6] = (unsigned char)local_3c8;
        *(unsigned int *)((int)&local_6 + local_3c8 * 6) = (unsigned int)teams[local_3c8].quality;
    }
    qsort(&local_6, 0xd, 6, (void *)compare_unsigned);
    for (local_3c8 = 0; local_3c8 < 0xe; local_3c8 = local_3c8 + 1) {
        auStack_2[local_3c8] = (unsigned int)abStack_59c_2[local_3c8 * 6];
    }
    for (local_3c8 = 0; local_3c8 < 0x20; local_3c8 = local_3c8 + 1) {
        abStack_59c_2[local_3c8 * 6] = (unsigned char)local_3c8;
        *(int *)((int)&local_6 + local_3c8 * 6) = 9 - (char)designers[local_3c8].ability;
    }
    qsort(&local_6, 0xd, 6, (void *)compare_unsigned);
    for (local_3c8 = 0; local_3c8 < 0x20; local_3c8 = local_3c8 + 1) {
        this_auStack_1f4[local_3c8] = (unsigned int)abStack_59c_2[local_3c8 * 6];
    }
    for (local_3c8 = 0; local_3c8 < 0x20; local_3c8 = local_3c8 + 1) {
        abStack_59c_2[local_3c8 * 6] = (unsigned char)local_3c8;
        *(int *)((int)&local_6 + local_3c8 * 6) = 9 - (char)engineers[local_3c8].ability;
    }
    qsort(&local_6, 0x20, 6, (void *)compare_unsigned);
    for (local_3c8 = 0; local_3c8 < 0x20; local_3c8 = local_3c8 + 1) {
        auStack_3b0_9[local_3c8] = (unsigned int)abStack_59c_2[local_3c8 * 6];
    }
    for (local_3c8 = 0; local_3c8 < 0x20; local_3c8 = local_3c8 + 1) {
        abStack_59c_2[local_3c8 * 6] = (unsigned char)local_3c8;
        *(int *)((int)&local_6 + local_3c8 * 6) = 9 - (char)mechanics[local_3c8].ability;
    }
    qsort(&local_6, 0x20, 6, (void *)compare_unsigned);
    for (local_3c8 = 0; local_3c8 < 0x20; local_3c8 = local_3c8 + 1) {
        auStack_8[local_3c8] = (unsigned int)abStack_59c_2[local_3c8 * 6];
    }
    for (local_3c8 = 0; local_3c8 < 0x20; local_3c8 = local_3c8 + 1) {
        abStack_59c_2[local_3c8 * 6] = (unsigned char)local_3c8;
        *(int *)((int)&local_6 + local_3c8 * 6) = 9 - (char)commercial_managers[local_3c8].ability;
    }
    qsort(&local_6, 0x20, 6, (void *)compare_unsigned);
    for (local_3c8 = 0; local_3c8 < 0x20; local_3c8 = local_3c8 + 1) {
        auStack_6b4_7[local_3c8] = (unsigned int)abStack_59c_2[local_3c8 * 6];
    }
    for (local_3c8 = 0; local_3c8 < 0x4e; local_3c8 = local_3c8 + 1) {
        abStack_59c_2[local_3c8 * 6] = (unsigned char)local_3c8;
        *(unsigned int *)((int)&local_6 + local_3c8 * 6) =
            0x7fff - (unsigned int)drivers[local_3c8].season_points;
    }
    qsort(&local_6, 0x4e, 6, (void *)compare_unsigned);
    for (local_3c8 = 0; local_3c8 < 0x4e; local_3c8 = local_3c8 + 1) {
        auStack[local_3c8] = (unsigned int)abStack_59c_2[local_3c8 * 6];
    }
    for (n = 0; n < 0xd; n = n + 1) {
        team_n = auStack_2[n];
        if (teams[team_n].control != 0) continue;
        {
            for (contract_m = 0; contract_m < 4; contract_m = contract_m + 1) {
                other_contract_9 = &teams[team_n].contracts[contract_m];
                person_6 = (unsigned int)(unsigned char)*other_contract_9;
                if ((person_6 == 0x21) &&
                    ((race_index == 0xd || ((rand() * 2) / 0x7fff == 0)))) {
                    switch(contract_m) {
                    case 0:
                        person_6 = find_designer(team_n);
                        break;
                    case 1:
                        person_6 = find_engineer(team_n);
                        break;
                    case 2:
                        person_6 = find_mechanic(team_n);
                        break;
                    case 3:
                        person_6 = find_commercial_manager(team_n);
                    default:
                        break;
                    }
                    if (team_with_next_staff(contract_m + 4, person_6) == 0xe &&
                        (rand() * 2) / 0x7fff == 0) {
                    }
                    else {
                        switch(contract_m) {
                        case 0:
                            while (team_with_next_staff(4, this_auStack_1f4[the_count]) != 0xe) {
                                the_count = the_count + 1;
                                if (the_count >= 0x20) {
                                    the_count = 0;
                                }
                            }
                            person_6 = this_auStack_1f4[the_count];
                            break;
                        case 1:
                            while (team_with_next_staff(5, auStack_3b0_9[count_4]) != 0xe) {
                                count_4 = count_4 + 1;
                                if (count_4 >= 0x20) {
                                    count_4 = 0;
                                }
                            }
                            person_6 = auStack_3b0_9[count_4];
                            break;
                        case 2:
                            while (team_with_next_staff(6, auStack_8[count_5]) != 0xe) {
                                count_5 = count_5 + 1;
                                if (count_5 >= 0x20) {
                                    count_5 = 0;
                                }
                            }
                            person_6 = auStack_8[count_5];
                            break;
                        case 3:
                            while (team_with_next_staff(7, auStack_6b4_7[count_2]) != 0xe) {
                                count_2 = count_2 + 1;
                                if (count_2 >= 0x20) {
                                    count_2 = 0;
                                }
                            }
                            person_6 = auStack_6b4_7[count_2];
                        default:
                            break;
                        }
                    }
                    local_3c8 = (rand() * 3) / 0x7fff;
                    if (local_3c8 == 0) {
                        local_3c8 = 1;
                    }
                    else if (local_3c8 == 1) {
                        local_3c8 = 3;
                    }
                    else {
                        local_3c8 = 5;
                    }
                    if (0x20 < (int)person_6) {
                        person_6 = 0x1c;
                    }
                    *other_contract_9 = (unsigned char)person_6;
                    other_contract_9[6] = (unsigned char)local_3c8;
                    switch(contract_m) {
                    case 0:
                        *(int *)(other_contract_9 + 2) = (designers[person_6].salary * 0x69) / 100;
                        *(unsigned int *)(other_contract_9 + 8) = designers[person_6].race_bonus;
                        *(unsigned int *)(other_contract_9 + 0xc) = designers[person_6].championship_bonus;
                        other_contract_9[0x10] = (&DAT_006b3d3e)[person_6 * 0x4c];
                        other_contract_9[0x11] = designers[person_6].ability;
                        strcpy((char *)(other_contract_9 + 0x12),
                            &designer_names + (char)designers[person_6].id * 0x14);
                        break;
                    case 1:
                        *(int *)(other_contract_9 + 2) = (engineers[person_6].salary * 0x69) / 100;
                        *(unsigned int *)(other_contract_9 + 8) = engineers[person_6].race_bonus;
                        *(unsigned int *)(other_contract_9 + 0xc) = engineers[person_6].championship_bonus;
                        other_contract_9[0x10] = (&DAT_006ac4ee)[person_6 * 0x4c];
                        other_contract_9[0x11] = engineers[person_6].ability;
                        strcpy((char *)(other_contract_9 + 0x12),
                            &engineer_names + (char)engineers[person_6].id * 0x14);
                        break;
                    case 2:
                        *(int *)(other_contract_9 + 2) = (mechanics[person_6].salary * 0x69) / 100;
                        *(unsigned int *)(other_contract_9 + 8) = mechanics[person_6].race_bonus;
                        *(unsigned int *)(other_contract_9 + 0xc) = mechanics[person_6].championship_bonus;
                        other_contract_9[0x10] = (&DAT_006ad15e)[person_6 * 0x4c];
                        other_contract_9[0x11] = mechanics[person_6].ability;
                        strcpy((char *)(other_contract_9 + 0x12),
                            &mechanic_names + (char)mechanics[person_6].id * 0x14);
                        break;
                    case 3:
                        *(int *)(other_contract_9 + 2) = (commercial_managers[person_6].salary * 0x69) / 100;
                        *(unsigned int *)(other_contract_9 + 8) = commercial_managers[person_6].race_bonus;
                        *(unsigned int *)(other_contract_9 + 0xc) = commercial_managers[person_6].championship_bonus;
                        other_contract_9[0x10] = (&DAT_0069d24e)[person_6 * 0x4e];
                        other_contract_9[0x11] = commercial_managers[person_6].ability;
                        strcpy((char *)(other_contract_9 + 0x12),
                            &commercial_manager_names + (char)commercial_managers[person_6].id * 0x14);
                    default:
                        break;
                    }
                }
            }
        }
    }
    for (n = 0; n < 0x4e; n = n + 1) {
        the_auStack_13c[n] = 0xffffffff;
    }
    this_other_driver = 0;
    for (n = 0; n < 0xd; n = n + 1) {
        team_n = auStack_2[n];
        the_auStack_13c[this_other_driver] = find_driver(team_n, 0) - 1;
        this_other_driver = this_other_driver + 1;
        the_auStack_13c[this_other_driver] = find_driver(team_n, 1) - 1;
        this_other_driver = this_other_driver + 1;
    }
    for (n = 0; n < 0xd; n = n + 1) {
        team_n = auStack_2[n];
        the_auStack_13c[this_other_driver] = find_driver(team_n, 2) - 1;
        this_other_driver = this_other_driver + 1;
    }
    for (n = 0; n < 0x4e; n = n + 1) {
        if ((int)the_auStack_13c[n] < 0) continue;
        {
            team_n = (unsigned int)drivers[the_auStack_13c[n]].team;
            if (teams[team_n].control == 0)
            {
                this_other_driver = the_auStack_13c[n];
                if ((((int)this_other_driver >= 0) && (driver_has_next_contract(this_other_driver) == 0)) &&
                    (((race_index == 0xd || ((rand() * 2) / 0x7fff == 0)) ||
                    (drivers[this_other_driver].contract_races_left < 4)))) {
                    if ((rand() * 2) / 0x7fff == 0) {
                        this_driver = this_other_driver;
                    }
                    else {
                        while ((driver_has_next_contract(auStack[count_3]) == 1 ||
                            (teams[(unsigned int)drivers[auStack[count_3]].team].last_position + 3 <=
                            (int)teams[team_n].last_position))) {
                            count_3 = count_3 + 1;
                            if (count_3 >= 0x4e) {
                                count_3 = 0;
                            }
                        }
                        this_driver = auStack[count_3];
                    }
                    local_3c8 = (rand() * 5) / 0x7fff;
                    if (local_3c8 < 3) {
                        local_3c8 = 0x10;
                    }
                    else {
                        local_3c8 = 0x20;
                    }
                    other_contract_9 = (unsigned char *)next_contract(team_n, drivers[this_other_driver].seat);
                    *other_contract_9 = (unsigned char)this_driver;
                    *(unsigned int *)(other_contract_9 + 2) = (unsigned int)(drivers[this_driver].salary * 0x69) / 100;
                    other_contract_9[0x30] = 1;
                    other_contract_9[6] = (unsigned char)local_3c8;
                    *(unsigned int *)(other_contract_9 + 8) = (unsigned int)(drivers[this_driver].race_bonus * 0x69) / 100;
                    *(unsigned int *)(other_contract_9 + 0xc) = (unsigned int)(drivers[this_driver].championship_bonus * 0x69) / 100
                        ;
                    *(unsigned short *)(other_contract_9 + 0x32) = (unsigned short)drivers[this_other_driver].contract_races_left;
                    if (teams[(unsigned int)drivers[this_driver].team].control == 1) {
                        add_news(0x34, this_driver, drivers[this_driver].team);
                    }
                }
            }
        }
    }
}
