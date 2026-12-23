// MATCH: exact
// Oracle function at virtual address 0x004c99d0.

#include "team.h"
#include "staff.h"

extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();
extern int order_computer_teams();
extern int rand();

void give_computer_assistants(void)
{
    int assistant_index;
    int the_assistants;
    int assistants_2;
    unsigned char other_team;
    int the_roll;
    int mechanic_7;
    int manager_index;
    int other_engineer;
    int designer_5;
    int roll_l;
    char local_3c_7[9];
    int local_15;
    int team_total_6;
    int this_roll;
    int this_teams;
    int roll_o;
    int j;
    char local_2c[16];
    int assistants_n;
    int local_1;
    int assistants_8;

    this_teams = (int)local_2c;
    local_3c_7[0] = 3;
    local_3c_7[1] = 4;
    local_3c_7[2] = 0xff;
    local_3c_7[3] = 0xff;
    local_3c_7[4] = 0xff;
    local_3c_7[5] = 0xff;
    local_3c_7[6] = 0xff;
    local_3c_7[7] = 0xff;
    local_3c_7[8] = 0xff;
    team_total_6 = order_computer_teams(this_teams);
    for (j = 0; j <= team_total_6; j++) {
        other_team = *(char *)(this_teams);
        this_teams++;
        if (j < 3) {
            assistants_n = 0x1e;
            local_15 = 4;
            local_1 = 0x14;
        }
        else {
            if (j < 6) {
                assistants_n = 0xa;
                local_15 = 3;
                local_1 = 0x14;
            }
            else {
                if (j < 0xb) {
                    assistants_n = 5;
                    local_15 = 1;
                    local_1 = 5;
                }
                else {
                    assistants_n = 5;
                    local_15 = 2;
                    local_1 = 2;
                }
            }
        }
        the_roll = rand() * local_1 / 0x7fff + rand() * 2 / 0x7fff + assistants_n - rand() * 2 / 0x7fff;
        roll_o = rand() * local_1 / 0x7fff + rand() * 2 / 0x7fff + assistants_n - rand() * 2 / 0x7fff;
        roll_l = rand() * local_1 / 0x7fff + rand() * 2 / 0x7fff + assistants_n - rand() * 2 / 0x7fff;
        this_roll = rand() * local_1 / 0x7fff + rand() * 2 / 0x7fff + local_15 - rand() * 2 / 0x7fff;
        for (assistant_index = 4; assistant_index >= 0; assistant_index--) {
            assistants_2 = the_roll < 0xa ? the_roll : 0xa;
            assistants_n = roll_o < 0xa ? roll_o : 0xa;
            the_assistants = roll_l < 0xa ? roll_l : 0xa;
            assistants_8 = this_roll < 0xa ? this_roll : 0xa;
            designer_5 = find_designer(other_team);
            designers[designer_5].assistants[assistant_index] = assistants_2;
            other_engineer = find_engineer(other_team);
            engineers[other_engineer].assistants[assistant_index] = assistants_n;
            mechanic_7 = find_mechanic(other_team);
            mechanics[mechanic_7].assistants[assistant_index] = the_assistants;
            manager_index = find_commercial_manager(other_team);
            commercial_managers[manager_index].assistants[assistant_index] = assistants_8;
            the_roll -= assistants_2;
            roll_o -= assistants_n;
            roll_l -= the_assistants;
            this_roll -= assistants_8;
        }
    }
}
