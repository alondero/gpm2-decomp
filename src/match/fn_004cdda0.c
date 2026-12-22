// MATCH: exact
// Oracle function at virtual address 0x004cdda0.

#include "staff.h"
#include "team.h"

extern char DAT_0069d250[];
extern char DAT_0069d25e[];
extern char DAT_0069d260[];
extern char DAT_0069d264[];
extern char DAT_0069d266[];
extern char DAT_0069ec30[];
extern int find_commercial_manager();

void update_sponsor_interest(void)
{
    int the_sponsor_interest;
    int local_8;
    int other_team;
    int the_manager;
    int i;

    for (other_team = 0; other_team < 0xd; other_team++) {
        the_manager = find_commercial_manager(other_team);
        local_8 = commercial_managers[(&the_manager)[0]].assistants[2] * 3 + *(short *)(DAT_0069d260 + ((&the_manager)[0] + 0) * 0x4e) * 2 + *(char *)(DAT_0069d250 + the_manager * 0x4e) * 2 + *(short *)(DAT_0069d264 + the_manager * 0x4e) * 5 + *(short *)(DAT_0069d266 + the_manager * 0x4e) * 0xa + *(short *)(DAT_0069d25e + the_manager * 0x4e);
        local_8 = (0x64 - teams[other_team].merchandising_time) * local_8;
        local_8 = (unsigned int)local_8 / 0x64;
        for (i = 0; i < 0x1a; i++) {
            if (teams[other_team].sponsor_interest[i] > 0) {
                the_sponsor_interest = teams[other_team].sponsor_interest[i];
                the_sponsor_interest = (0x5d - teams[other_team].difficulty) * the_sponsor_interest;
                the_sponsor_interest = (unsigned int)the_sponsor_interest / 0x64;
                teams[other_team].sponsor_interest[i] = the_sponsor_interest;
            }
            teams[other_team].sponsor_interest[i] = (unsigned short)(((unsigned char (*)[6])(DAT_0069ec30 + other_team * 0xe78))[i][0] * local_8) / 0x64 + teams[other_team].sponsor_interest[i];
        }
        teams[other_team].last_merchandising_time = teams[other_team].merchandising_time;
    }
}
