// MATCH: exact
// Oracle function at virtual address 0x004bedf0.

#include "chassis.h"
#include "driver.h"
#include "team.h"

extern unsigned char DAT_0069f16c;
extern unsigned char season_number;
extern unsigned char part_count;
int name_chassis(int team, int seat);
unsigned int copy_better_parts(int team, int other_team, int component);
int team_in_position(unsigned int position);
int set_line_shares(int team, int last_position);
int give_teams_parts(void);
unsigned char * newest_part(int team, int component);
int give_computer_assistants(void);
int order_computer_teams(unsigned char *teams);
int memset();
int rand();

void renew_computer_teams(void)
{
    struct {
        unsigned char car;
        unsigned char car_padding[3];
    } the_record;
    int this_count;
    int random_front_2;
    int this_outer;
    int position_8;
    int dead_3[9];
    int selector_2;
    unsigned char the_flags[16];
    int random_row_2;
    int the_random_rear;
    unsigned char this_input[16];
    unsigned char *this_cursor;

    this_cursor = this_input;
    dead_3[0] = 3;
    dead_3[1] = 4;
    dead_3[2] = -1;
    dead_3[3] = -1;
    dead_3[4] = -1;
    dead_3[5] = -1;
    dead_3[6] = -1;
    dead_3[7] = -1;
    dead_3[8] = -1;
    memset(the_flags, 0, 0xd);
    this_count = order_computer_teams(this_cursor);
    for (this_outer = 0; this_outer <= this_count; this_outer = this_outer + 1) {
        the_record.car = *this_cursor;
        this_cursor = this_cursor + 1;
        set_line_shares(the_record.car, this_outer);
        chassis[(unsigned int)the_record.car][0].season_built = (unsigned short)season_number;
        chassis[(unsigned int)the_record.car][1].season_built = (unsigned short)season_number;
        chassis[(unsigned int)the_record.car][2].season_built = (unsigned short)season_number;
        name_chassis(the_record.car, 0);
        name_chassis(the_record.car, 1);
        name_chassis(the_record.car, 2);
        for (selector_2 = 0; selector_2 < (int)(9 - (unsigned int)teams[(unsigned int)the_record.car].quality);
            selector_2 = selector_2 + 1) {
            random_row_2 = rand() * 0x13 / 0x7fff;
            position_8 = (int)newest_part(the_record.car, random_row_2);
            if (position_8 < (int)((unsigned char)(&part_count)[random_row_2] - 1)) {
                position_8 = position_8 + 1;
                *(&DAT_0069f16c + (unsigned int)the_record.car * 0xe78 + random_row_2 * 0x10 + position_8) = (unsigned char)position_8;
            }
        }
        for (selector_2 = 0; selector_2 < 0x4e; selector_2 = selector_2 + 1) {
            if (((drivers[selector_2].team == the_record.car) &&
                (drivers[selector_2].seat < 2)) &&
                (0x27 < drivers[selector_2].age)) {
                the_flags[the_record.car] = ((drivers[selector_2].seat + 1)) | the_flags[the_record.car];
            }
        }
    }
    give_teams_parts();
    give_computer_assistants();
    selector_2 = team_in_position(0xc);
    if (teams[selector_2].control == 0) {
        random_front_2 = rand() * 0xd / 0x7fff;
        the_random_rear = rand() * 0x1c / 0x7fff;
        if (0 < ((int)teams[random_front_2].security_adviser + 1) * rand() / 0x7fff) {
            copy_better_parts(random_front_2, selector_2, the_random_rear);
        }
    }
}
