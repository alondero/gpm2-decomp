// MATCH: exact
// Oracle function at virtual address 0x004c8680.

#include "car.h"
#include "driver.h"
#include "team.h"

extern short car_count;
extern unsigned char newest_legal_part;
extern short minimum_weight;
extern unsigned short banned_driver_aids;
extern short race_index;
extern unsigned char DAT_006b4794;
extern unsigned char DAT_006b47f4;
extern unsigned char part_count;
unsigned char * part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part);
void add_event(unsigned char kind, unsigned char team, unsigned char next, ...);
int newest_part(int team, int component);
void add_news(unsigned int kind, unsigned int subject, unsigned int other_subject);
int rand();

void punish_illegal_cars(int teams_done)
{
    struct {
        int override_level;
        int not_two;
        int amount;
        int small_level;
        int session;
        int inner;
        int row;
        int candidate;
        int driver;
        int flagged;
        unsigned int value;
    } f;

    for (f.row = 0; (car_count | 0) > f.row; f.row = f.row + 1) {
        if (cars[f.row].status < 8) {
            f.flagged = 0;
            f.driver = (int)cars[f.row].team;
            f.session = (unsigned int)drivers[cars[f.row].driver].seat;
            if ((banned_driver_aids & *(unsigned short *)(&DAT_006b4794 + ((f.session * 9) << 4) + ((f.driver * 0x1b) << 4))) != 0) {
                f.flagged = 1;
            }
            for (f.inner = 0; f.inner < 0x10; f.inner = f.inner + 1) {
                if (f.inner >= 10) {
                    f.candidate = f.inner + 1;
                }
                else {
                    f.candidate = f.inner;
                }
                part_name(f.driver, f.session, f.candidate, 0, &f.value);
                if ((unsigned char)(&part_count)[f.candidate] - 1 == f.value) {
                    f.value = newest_part(f.driver, f.candidate);
                }
                if ((int)*(char *)((int)&newest_legal_part + f.candidate) < (int)f.value) {
                    f.flagged = 1;
                }
            }
            if (f.flagged != 0) {
                teams[f.driver].times_cheated++;
                f.value = (unsigned int)teams[f.driver].times_cheated;
                if (((((int)((0x13 - (unsigned int)teams[f.driver].position) * rand()) / 0x7fff < (int)f.value) ||
                    ((banned_driver_aids & (*(unsigned short *)(&DAT_006b4794 + ((f.session * 9) << 4) + ((f.driver * 0x1b) << 4)) & 4 | 0x40)) != 0)) ||
                    (*(short *)(&DAT_006b47f4 + ((f.session * 9) << 4) + ((f.driver * 0x1b) << 4)) < minimum_weight)) &&
                    (*(unsigned char *)(f.driver + teams_done) == 0)) {
                    f.amount = 0;
                    f.small_level = 0;
                    f.not_two = 0;
                    f.override_level = 0;
                    if ((f.value == 3) || (f.value == 4)) {
                        f.amount = f.value * 10000;
                    }
                    else if (4 < (int)f.value) {
                        f.amount = f.value * 100000;
                    }
                    if (f.value == 2) {
                        f.small_level = 1;
                        f.override_level = 2;
                    }
                    else if ((int)f.value >= 5) {
                        f.small_level = 2;
                        f.override_level = 2;
                    }
                    if ((rand() * 10) / 0x7fff > 5) {
                        f.override_level = 1;
                    }
                    if (f.value != 2) {
                        f.not_two = 1;
                    }
                    add_event(2, f.driver, 1, 2, f.session, f.value, f.amount, f.small_level, f.not_two, f.row, 0xffffffff);
                    if (((race_index & 7) == 0) && (teams[f.driver].control == 0)) {
                        add_news(0x10, f.driver, ((rand() * 10) / 0x7fff) << 2);
                    }
                    *(unsigned char *)(f.driver + teams_done) = 1;
                }
                else {
                    *(unsigned char *)(f.driver + teams_done) = 0;
                }
            }
        }
    }
}
