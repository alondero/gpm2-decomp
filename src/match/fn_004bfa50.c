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
int FUN_0041d4d0(int param_1, unsigned int param_2);
unsigned char * next_contract(int team, int role);
unsigned int driver_has_next_contract(unsigned int driver);
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);
int find_driver(unsigned int team, unsigned int seat);
int add_news(unsigned int story, unsigned int param_2, unsigned int param_3);
unsigned int compare_unsigned();
int qsort();
int rand();
int strcpy();

void FUN_004bfa50(void)
{
    struct frame {
        unsigned int auStack_6b4 [32];
        int count;
        unsigned int auStack_630 [32];
        int count_2;
        unsigned int team;
        int i;
        unsigned int person;
        unsigned int local_5a0;
        unsigned char abStack_59c [464];
        int count_3;
        int local_3c8;
        int contract;
        unsigned char *other_contract;
        int count_4;
        int count_5;
        unsigned int driver;
        unsigned int auStack_3b0 [32];
        unsigned int auStack_330 [78];
        unsigned int other_driver;
        unsigned int auStack_1f4 [32];
        unsigned int auStack_174 [14];
        unsigned int auStack_13c [78];
    } f;

    f.team = 0;
    f.i = 0;
    f.count_5 = 0;
    f.count_2 = 0;
    f.count = 0;
    f.count_4 = 0;
    f.count_3 = 0;
    for (f.local_3c8 = 0; f.local_3c8 < 0xe; f.local_3c8 = f.local_3c8 + 1) {
        f.abStack_59c[f.local_3c8 * 6] = (unsigned char)f.local_3c8;
        *(unsigned int *)((int)&f.local_5a0 + f.local_3c8 * 6) = (unsigned int)teams[f.local_3c8].quality;
    }
    qsort(&f.local_5a0, 0xd, 6, (void *)compare_unsigned);
    for (f.local_3c8 = 0; f.local_3c8 < 0xe; f.local_3c8 = f.local_3c8 + 1) {
        f.auStack_174[f.local_3c8] = (unsigned int)f.abStack_59c[f.local_3c8 * 6];
    }
    for (f.local_3c8 = 0; f.local_3c8 < 0x20; f.local_3c8 = f.local_3c8 + 1) {
        f.abStack_59c[f.local_3c8 * 6] = (unsigned char)f.local_3c8;
        *(int *)((int)&f.local_5a0 + f.local_3c8 * 6) = 9 - (char)designers[f.local_3c8].ability;
    }
    qsort(&f.local_5a0, 0xd, 6, (void *)compare_unsigned);
    for (f.local_3c8 = 0; f.local_3c8 < 0x20; f.local_3c8 = f.local_3c8 + 1) {
        f.auStack_1f4[f.local_3c8] = (unsigned int)f.abStack_59c[f.local_3c8 * 6];
    }
    for (f.local_3c8 = 0; f.local_3c8 < 0x20; f.local_3c8 = f.local_3c8 + 1) {
        f.abStack_59c[f.local_3c8 * 6] = (unsigned char)f.local_3c8;
        *(int *)((int)&f.local_5a0 + f.local_3c8 * 6) = 9 - (char)engineers[f.local_3c8].ability;
    }
    qsort(&f.local_5a0, 0x20, 6, (void *)compare_unsigned);
    for (f.local_3c8 = 0; f.local_3c8 < 0x20; f.local_3c8 = f.local_3c8 + 1) {
        f.auStack_3b0[f.local_3c8] = (unsigned int)f.abStack_59c[f.local_3c8 * 6];
    }
    for (f.local_3c8 = 0; f.local_3c8 < 0x20; f.local_3c8 = f.local_3c8 + 1) {
        f.abStack_59c[f.local_3c8 * 6] = (unsigned char)f.local_3c8;
        *(int *)((int)&f.local_5a0 + f.local_3c8 * 6) = 9 - (char)mechanics[f.local_3c8].ability;
    }
    qsort(&f.local_5a0, 0x20, 6, (void *)compare_unsigned);
    for (f.local_3c8 = 0; f.local_3c8 < 0x20; f.local_3c8 = f.local_3c8 + 1) {
        f.auStack_630[f.local_3c8] = (unsigned int)f.abStack_59c[f.local_3c8 * 6];
    }
    for (f.local_3c8 = 0; f.local_3c8 < 0x20; f.local_3c8 = f.local_3c8 + 1) {
        f.abStack_59c[f.local_3c8 * 6] = (unsigned char)f.local_3c8;
        *(int *)((int)&f.local_5a0 + f.local_3c8 * 6) = 9 - (char)commercial_managers[f.local_3c8].ability;
    }
    qsort(&f.local_5a0, 0x20, 6, (void *)compare_unsigned);
    for (f.local_3c8 = 0; f.local_3c8 < 0x20; f.local_3c8 = f.local_3c8 + 1) {
        f.auStack_6b4[f.local_3c8] = (unsigned int)f.abStack_59c[f.local_3c8 * 6];
    }
    for (f.local_3c8 = 0; f.local_3c8 < 0x4e; f.local_3c8 = f.local_3c8 + 1) {
        f.abStack_59c[f.local_3c8 * 6] = (unsigned char)f.local_3c8;
        *(unsigned int *)((int)&f.local_5a0 + f.local_3c8 * 6) =
            0x7fff - (unsigned int)drivers[f.local_3c8].season_points;
    }
    qsort(&f.local_5a0, 0x4e, 6, (void *)compare_unsigned);
    for (f.local_3c8 = 0; f.local_3c8 < 0x4e; f.local_3c8 = f.local_3c8 + 1) {
        f.auStack_330[f.local_3c8] = (unsigned int)f.abStack_59c[f.local_3c8 * 6];
    }
    for (f.i = 0; f.i < 0xd; f.i = f.i + 1) {
        f.team = f.auStack_174[f.i];
        if (teams[f.team].control != 0) continue;
        {
            for (f.contract = 0; f.contract < 4; f.contract = f.contract + 1) {
                f.other_contract = &teams[f.team].contracts[f.contract];
                f.person = (unsigned int)(unsigned char)*f.other_contract;
                if ((f.person == 0x21) &&
                    ((race_index == 0xd || ((rand() * 2) / 0x7fff == 0)))) {
                    switch(f.contract) {
                    case 0:
                        f.person = find_designer(f.team);
                        break;
                    case 1:
                        f.person = find_engineer(f.team);
                        break;
                    case 2:
                        f.person = find_mechanic(f.team);
                        break;
                    case 3:
                        f.person = find_commercial_manager(f.team);
                    default:
                        break;
                    }
                    if (FUN_0041d4d0(f.contract + 4, f.person) == 0xe &&
                        (rand() * 2) / 0x7fff == 0) {
                    }
                    else {
                        switch(f.contract) {
                        case 0:
                            while (FUN_0041d4d0(4, f.auStack_1f4[f.count_5]) != 0xe) {
                                f.count_5 = f.count_5 + 1;
                                if (f.count_5 >= 0x20) {
                                    f.count_5 = 0;
                                }
                            }
                            f.person = f.auStack_1f4[f.count_5];
                            break;
                        case 1:
                            while (FUN_0041d4d0(5, f.auStack_3b0[f.count_2]) != 0xe) {
                                f.count_2 = f.count_2 + 1;
                                if (f.count_2 >= 0x20) {
                                    f.count_2 = 0;
                                }
                            }
                            f.person = f.auStack_3b0[f.count_2];
                            break;
                        case 2:
                            while (FUN_0041d4d0(6, f.auStack_630[f.count]) != 0xe) {
                                f.count = f.count + 1;
                                if (f.count >= 0x20) {
                                    f.count = 0;
                                }
                            }
                            f.person = f.auStack_630[f.count];
                            break;
                        case 3:
                            while (FUN_0041d4d0(7, f.auStack_6b4[f.count_4]) != 0xe) {
                                f.count_4 = f.count_4 + 1;
                                if (f.count_4 >= 0x20) {
                                    f.count_4 = 0;
                                }
                            }
                            f.person = f.auStack_6b4[f.count_4];
                        default:
                            break;
                        }
                    }
                    f.local_3c8 = (rand() * 3) / 0x7fff;
                    if (f.local_3c8 == 0) {
                        f.local_3c8 = 1;
                    }
                    else if (f.local_3c8 == 1) {
                        f.local_3c8 = 3;
                    }
                    else {
                        f.local_3c8 = 5;
                    }
                    if (0x20 < (int)f.person) {
                        f.person = 0x1c;
                    }
                    *f.other_contract = (unsigned char)f.person;
                    f.other_contract[6] = (unsigned char)f.local_3c8;
                    switch(f.contract) {
                    case 0:
                        *(int *)(f.other_contract + 2) = (designers[f.person].salary * 0x69) / 100;
                        *(unsigned int *)(f.other_contract + 8) = designers[f.person].race_bonus;
                        *(unsigned int *)(f.other_contract + 0xc) = designers[f.person].championship_bonus;
                        f.other_contract[0x10] = (&DAT_006b3d3e)[f.person * 0x4c];
                        f.other_contract[0x11] = designers[f.person].ability;
                        strcpy((char *)(f.other_contract + 0x12),
                            &designer_names + (char)designers[f.person].id * 0x14);
                        break;
                    case 1:
                        *(int *)(f.other_contract + 2) = (engineers[f.person].salary * 0x69) / 100;
                        *(unsigned int *)(f.other_contract + 8) = engineers[f.person].race_bonus;
                        *(unsigned int *)(f.other_contract + 0xc) = engineers[f.person].championship_bonus;
                        f.other_contract[0x10] = (&DAT_006ac4ee)[f.person * 0x4c];
                        f.other_contract[0x11] = engineers[f.person].ability;
                        strcpy((char *)(f.other_contract + 0x12),
                            &engineer_names + (char)engineers[f.person].id * 0x14);
                        break;
                    case 2:
                        *(int *)(f.other_contract + 2) = (mechanics[f.person].salary * 0x69) / 100;
                        *(unsigned int *)(f.other_contract + 8) = mechanics[f.person].race_bonus;
                        *(unsigned int *)(f.other_contract + 0xc) = mechanics[f.person].championship_bonus;
                        f.other_contract[0x10] = (&DAT_006ad15e)[f.person * 0x4c];
                        f.other_contract[0x11] = mechanics[f.person].ability;
                        strcpy((char *)(f.other_contract + 0x12),
                            &mechanic_names + (char)mechanics[f.person].id * 0x14);
                        break;
                    case 3:
                        *(int *)(f.other_contract + 2) = (commercial_managers[f.person].salary * 0x69) / 100;
                        *(unsigned int *)(f.other_contract + 8) = commercial_managers[f.person].race_bonus;
                        *(unsigned int *)(f.other_contract + 0xc) = commercial_managers[f.person].championship_bonus;
                        f.other_contract[0x10] = (&DAT_0069d24e)[f.person * 0x4e];
                        f.other_contract[0x11] = commercial_managers[f.person].ability;
                        strcpy((char *)(f.other_contract + 0x12),
                            &commercial_manager_names + (char)commercial_managers[f.person].id * 0x14);
                    default:
                        break;
                    }
                }
            }
        }
    }
    for (f.i = 0; f.i < 0x4e; f.i = f.i + 1) {
        f.auStack_13c[f.i] = 0xffffffff;
    }
    f.other_driver = 0;
    for (f.i = 0; f.i < 0xd; f.i = f.i + 1) {
        f.team = f.auStack_174[f.i];
        f.auStack_13c[f.other_driver] = find_driver(f.team, 0) - 1;
        f.other_driver = f.other_driver + 1;
        f.auStack_13c[f.other_driver] = find_driver(f.team, 1) - 1;
        f.other_driver = f.other_driver + 1;
    }
    for (f.i = 0; f.i < 0xd; f.i = f.i + 1) {
        f.team = f.auStack_174[f.i];
        f.auStack_13c[f.other_driver] = find_driver(f.team, 2) - 1;
        f.other_driver = f.other_driver + 1;
    }
    for (f.i = 0; f.i < 0x4e; f.i = f.i + 1) {
        if ((int)f.auStack_13c[f.i] < 0) continue;
        {
            f.team = (unsigned int)drivers[f.auStack_13c[f.i]].team;
            if (teams[f.team].control == 0)
            {
                f.other_driver = f.auStack_13c[f.i];
                if ((((int)f.other_driver >= 0) && (driver_has_next_contract(f.other_driver) == 0)) &&
                    (((race_index == 0xd || ((rand() * 2) / 0x7fff == 0)) ||
                    (drivers[f.other_driver].contract_races_left < 4)))) {
                    if ((rand() * 2) / 0x7fff == 0) {
                        f.driver = f.other_driver;
                    }
                    else {
                        while ((driver_has_next_contract(f.auStack_330[f.count_3]) == 1 ||
                            (teams[(unsigned int)drivers[f.auStack_330[f.count_3]].team].last_position + 3 <=
                            (int)teams[f.team].last_position))) {
                            f.count_3 = f.count_3 + 1;
                            if (f.count_3 >= 0x4e) {
                                f.count_3 = 0;
                            }
                        }
                        f.driver = f.auStack_330[f.count_3];
                    }
                    f.local_3c8 = (rand() * 5) / 0x7fff;
                    if (f.local_3c8 < 3) {
                        f.local_3c8 = 0x10;
                    }
                    else {
                        f.local_3c8 = 0x20;
                    }
                    f.other_contract = (unsigned char *)next_contract(f.team, drivers[f.other_driver].seat);
                    *f.other_contract = (unsigned char)f.driver;
                    *(unsigned int *)(f.other_contract + 2) = (unsigned int)(drivers[f.driver].salary * 0x69) / 100;
                    f.other_contract[0x30] = 1;
                    f.other_contract[6] = (unsigned char)f.local_3c8;
                    *(unsigned int *)(f.other_contract + 8) = (unsigned int)(drivers[f.driver].race_bonus * 0x69) / 100;
                    *(unsigned int *)(f.other_contract + 0xc) = (unsigned int)(drivers[f.driver].championship_bonus * 0x69) / 100
                        ;
                    *(unsigned short *)(f.other_contract + 0x32) = (unsigned short)drivers[f.other_driver].contract_races_left;
                    if (teams[(unsigned int)drivers[f.driver].team].control == 1) {
                        add_news(0x34, f.driver, drivers[f.driver].team);
                    }
                }
            }
        }
    }
}
