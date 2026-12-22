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
    int local_9;
    int local_16;
    unsigned char other_team;
    int the_roll;
    int mechanic_7;
    int manager_index;
    int other_engineer;
    int designer_5;
    int roll_l;
    struct {
        char local_3c;
        char local_3b;
        char local_3a;
        char local_39;
    } the_record;
    int local_15;
    int local_14;
    int this_roll;
    int this_teams;
    int roll_o;
    struct {
        char local_38;
        char local_37;
        char local_36;
        char local_35;
    } record_n;
    int j;
    char local_2c[16];
    int local_8;
    char local_18;
    int local_1;
    int local_2;

    this_teams = (int)local_2c;
    the_record.local_3c = 3;
    the_record.local_3b = 4;
    the_record.local_3a = 0xff;
    the_record.local_39 = 0xff;
    record_n.local_38 = 0xff;
    record_n.local_37 = 0xff;
    record_n.local_36 = 0xff;
    record_n.local_35 = 0xff;
    local_18 = 0xff;
    local_14 = order_computer_teams(this_teams);
    for (j = 0; j <= local_14; j++) {
        other_team = *(char *)(this_teams);
        this_teams++;
        if (j < 3) {
            local_8 = 0x1e;
            local_15 = 4;
            local_1 = 0x14;
        }
        else {
            if (j < 6) {
                local_8 = 0xa;
                local_15 = 3;
                local_1 = 0x14;
            }
            else {
                if (j < 0xb) {
                    local_8 = 5;
                    local_15 = 1;
                    local_1 = 5;
                }
                else {
                    local_8 = 5;
                    local_15 = 2;
                    local_1 = 2;
                }
            }
        }
        the_roll = rand() * local_1 / 0x7fff + rand() * 2 / 0x7fff + local_8 - rand() * 2 / 0x7fff;
        roll_o = rand() * local_1 / 0x7fff + rand() * 2 / 0x7fff + local_8 - rand() * 2 / 0x7fff;
        roll_l = rand() * local_1 / 0x7fff + rand() * 2 / 0x7fff + local_8 - rand() * 2 / 0x7fff;
        this_roll = rand() * local_1 / 0x7fff + rand() * 2 / 0x7fff + local_15 - rand() * 2 / 0x7fff;
        for (assistant_index = 4; assistant_index >= 0; assistant_index--) {
            local_16 = the_roll < 0xa ? the_roll : 0xa;
            local_8 = roll_o < 0xa ? roll_o : 0xa;
            local_9 = roll_l < 0xa ? roll_l : 0xa;
            local_2 = this_roll < 0xa ? this_roll : 0xa;
            designer_5 = find_designer(other_team);
            designers[designer_5].assistants[assistant_index] = local_16;
            other_engineer = find_engineer(other_team);
            engineers[other_engineer].assistants[assistant_index] = local_8;
            mechanic_7 = find_mechanic(other_team);
            mechanics[mechanic_7].assistants[assistant_index] = local_9;
            manager_index = find_commercial_manager(other_team);
            commercial_managers[manager_index].assistants[assistant_index] = local_2;
            the_roll -= local_16;
            roll_o -= local_8;
            roll_l -= local_9;
            this_roll -= local_2;
        }
    }
}
