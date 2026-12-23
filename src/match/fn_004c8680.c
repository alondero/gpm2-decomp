// MATCH: exact
// Oracle function at virtual address 0x004c8680.

#include "rules.h"
#include "chassis.h"
#include "car.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern short car_count;
extern short race_index;
extern unsigned char part_count;
unsigned char * part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part);
void add_event(unsigned char kind, unsigned char team, unsigned char next, ...);
int newest_part(int team, int component);
void add_news(unsigned int kind, unsigned int subject, unsigned int other_subject);
int rand();

void punish_illegal_cars(int teams_done)
{
    int override_level_5;
    int the_not_two;
    int amount_5;
    int this_small_level;
    int the_session;
    int inner_2;
    int row_2;
    int candidate_4;
    int driver_2;
    int flagged_2;
    unsigned int value_2;

    for (row_2 = 0; car_count > row_2; row_2 = row_2 + 1) {
        if (cars[row_2].status < 8) {
            flagged_2 = 0;
            driver_2 = (int)cars[row_2].team;
            the_session = (unsigned int)drivers[cars[row_2].driver].seat;
            if ((rules.banned_driver_aids & chassis[driver_2][the_session].driver_aids) != 0) {
                flagged_2 = 1;
            }
            for (inner_2 = 0; inner_2 < 0x10; inner_2 = inner_2 + 1) {
                if (inner_2 >= 10) {
                    candidate_4 = inner_2 + 1;
                }
                else {
                    candidate_4 = inner_2;
                }
                part_name(driver_2, the_session, candidate_4, 0, &value_2);
                if ((unsigned char)(&part_count)[candidate_4] - 1 == value_2) {
                    value_2 = newest_part(driver_2, candidate_4);
                }
                if ((int)rules.newest_legal_part[candidate_4] < (int)value_2) {
                    flagged_2 = 1;
                }
            }
            if (flagged_2 != 0) {
                teams[driver_2].times_cheated++;
                value_2 = (unsigned int)teams[driver_2].times_cheated;
                if (((((int)((0x13 - (unsigned int)teams[driver_2].position) * rand()) / 0x7fff < (int)value_2) ||
                    ((rules.banned_driver_aids & (chassis[driver_2][the_session].driver_aids & 4 | 0x40)) != 0)) ||
                    (chassis[driver_2][the_session].weight < rules.minimum_weight)) &&
                    (*(unsigned char *)(driver_2 + teams_done) == 0)) {
                    amount_5 = 0;
                    this_small_level = 0;
                    the_not_two = 0;
                    override_level_5 = 0;
                    if ((value_2 == 3) || (value_2 == 4)) {
                        amount_5 = value_2 * 10000;
                    }
                    else if (4 < (int)value_2) {
                        amount_5 = value_2 * 100000;
                    }
                    if (value_2 == 2) {
                        this_small_level = 1;
                        override_level_5 = 2;
                    }
                    else if ((int)value_2 >= 5) {
                        this_small_level = 2;
                        override_level_5 = 2;
                    }
                    if ((rand() * 10) / 0x7fff > 5) {
                        override_level_5 = 1;
                    }
                    if (value_2 != 2) {
                        the_not_two = 1;
                    }
                    add_event(2, driver_2, 1, 2, the_session, value_2, amount_5, this_small_level, the_not_two, row_2, 0xffffffff);
                    if (((race_index & 7) == 0) && (teams[driver_2].control == 0)) {
                        add_news(0x10, driver_2, ((rand() * 10) / 0x7fff) << 2);
                    }
                    *(unsigned char *)(driver_2 + teams_done) = 1;
                }
                else {
                    *(unsigned char *)(driver_2 + teams_done) = 0;
                }
            }
        }
    }
}
