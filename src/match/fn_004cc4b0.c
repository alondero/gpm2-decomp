// MATCH: exact
// Oracle function at virtual address 0x004cc4b0.

#include "driver.h"
#include "team.h"

int contract_is_signed(int team, int role);
unsigned int FUN_0042ae80(int team, int role);
unsigned char * next_contract(int team, int role);
int find_driver(unsigned int team, unsigned int seat);
int FUN_004cc8c0(int team, int other_team);

void FUN_004cc4b0(void)
{
    struct frame {
        int team;
        unsigned int auStack_288 [78];
        int driver_number;
        int contract;
        int role;
        unsigned int auStack_144 [78];
        int driver;
        int other_driver;
    } f;

    f.driver = 0;
    f.role = 0;
    for (f.driver = 0; f.driver < 0x4e; f.driver = f.driver + 1) {
        f.auStack_144[f.driver] = 0;
        --drivers[f.driver].contract_races_left;
        if (drivers[f.driver].contract_races_left == 0) {
            f.auStack_288[f.driver] = 1;
            drivers[f.driver].team = 0xe;
        }
        else {
            f.auStack_288[f.driver] = 0;
        }
    }
    for (f.team = 0; f.team < 0xd; f.team = f.team + 1) {
        if (teams[f.team].control != 2) {
            for (f.role = 0; f.role < 3; f.role = f.role + 1) {
                if (contract_is_signed(f.team, f.role) != 0) {
                    --teams[f.team].contracts[f.role + 4].field_32;
                }
            }
        }
    }
    for (f.team = 0; f.team < 0xd; f.team = f.team + 1) {
        if (teams[f.team].control != 2) {
            for (f.role = 0; f.role < 3; f.role = f.role + 1) {
                f.driver_number = find_driver(f.team, f.role);
                if (f.driver_number != 0) {
                    if (drivers[f.driver_number - 1].contract_races_left != 0) {
                        f.driver_number = 0;
                    }
                    else {
                    }
                }
                else {
                    f.driver_number = 1;
                }

                if ((f.driver_number != 0) && (contract_is_signed(f.team, f.role) != 0)) {
                    f.contract = next_contract(f.team, f.role);
                    f.other_driver = FUN_0042ae80(f.team, f.role);
                    if (drivers[f.other_driver].team == 14) {
                        drivers[f.other_driver].team = (unsigned char)f.team;
                        drivers[f.other_driver].seat = (unsigned char)f.role;
                        drivers[f.other_driver].salary = *(unsigned int *)(f.contract + 2);
                        drivers[f.other_driver].race_bonus = *(unsigned int *)(f.contract + 8);
                        drivers[f.other_driver].championship_bonus = *(unsigned int *)(f.contract + 0xc);
                        drivers[f.other_driver].contract_races = *(unsigned char *)(f.contract + 6);
                        drivers[f.other_driver].contract_races_left = drivers[f.other_driver].contract_races;
                        *(unsigned char *)(f.contract + 0x30) = 0;
                        goto inner_continue;
                    }
                }
            inner_continue:
                ;
            }
        }
    }
    FUN_004cc8c0(0, 0xc);
}
