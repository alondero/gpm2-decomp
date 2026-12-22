// MATCH: exact
// Oracle function at virtual address 0x004bedf0.

#include "chassis.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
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
        int random_rear;
        int random_front;
        int outer;
        int random_row;
        unsigned char car;
        unsigned char car_padding[3];
        unsigned char *cursor;
        int position;
        int dead[9];
        unsigned char input[16];
        int selector;
        int count;
        unsigned char flags[16];
    } f;

    f.cursor = f.input;
    f.dead[0] = 3;
    f.dead[1] = 4;
    f.dead[2] = -1;
    f.dead[3] = -1;
    f.dead[4] = -1;
    f.dead[5] = -1;
    f.dead[6] = -1;
    f.dead[7] = -1;
    f.dead[8] = -1;
    memset(f.flags, 0, 0xd);
    f.count = order_computer_teams(f.cursor);
    for (f.outer = 0; f.outer <= f.count; f.outer = f.outer + 1) {
        f.car = *f.cursor;
        f.cursor = f.cursor + 1;
        set_line_shares(f.car, f.outer);
        chassis[(unsigned int)f.car][0].season_built = (unsigned short)season_number;
        chassis[(unsigned int)f.car][1].season_built = (unsigned short)season_number;
        chassis[(unsigned int)f.car][2].season_built = (unsigned short)season_number;
        name_chassis(f.car, 0);
        name_chassis(f.car, 1);
        name_chassis(f.car, 2);
        for (f.selector = 0; f.selector < (int)(9 - (unsigned int)teams[(unsigned int)f.car].quality);
            f.selector = f.selector + 1) {
            f.random_row = rand() * 0x13 / 0x7fff;
            f.position = (int)newest_part(f.car, f.random_row);
            if (f.position < (int)((unsigned char)(&part_count)[f.random_row] - 1)) {
                f.position = f.position + 1;
                *(&DAT_0069f16c + (unsigned int)f.car * 0xe78 + f.random_row * 0x10 + f.position) = (unsigned char)f.position;
            }
        }
        for (f.selector = 0; f.selector < 0x4e; f.selector = f.selector + 1) {
            if (((drivers[f.selector].team == f.car) &&
                (drivers[f.selector].seat < 2)) &&
                (0x27 < drivers[f.selector].age)) {
                f.flags[f.car] = ((drivers[f.selector].seat + 1)) | f.flags[f.car];
            }
        }
    }
    give_teams_parts();
    give_computer_assistants();
    f.selector = team_in_position(0xc);
    if (teams[f.selector].control == 0) {
        f.random_front = rand() * 0xd / 0x7fff;
        f.random_rear = rand() * 0x1c / 0x7fff;
        if (0 < ((int)teams[f.random_front].security_adviser + 1) * rand() / 0x7fff) {
            copy_better_parts(f.random_front, f.selector, f.random_rear);
        }
    }
}
