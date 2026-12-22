// MATCH: exact
// Oracle function at virtual address 0x004bbd30.

#include "team.h"

extern char DAT_005ca150;
extern unsigned char DAT_0069cf0c;
extern short DAT_0069eb24;
extern char DAT_0069ed3e;
extern short DAT_006dc7e0;
extern short DAT_00716120;
int FUN_004bbf50(void);
int FUN_004bbff0(int param_1, int *param_2, int *param_3);
int rand();

void FUN_004bbd30(void)
{
    struct {
        int choice;
        int vals[7];
    } s;

    s.vals[6] = 0xc;
    s.vals[5] = 0;
    s.vals[0] = 3;
    s.vals[1] = 4;
    s.vals[2] = 5;
    s.vals[3] = 0x14;
    s.vals[4] = 0x15;
    if ((DAT_00716120 == 0x7cc) && (DAT_0069eb24 < 3)) {
    }
    else {
        FUN_004bbf50();
        for (DAT_006dc7e0 = 0; DAT_006dc7e0 < 0xd; DAT_006dc7e0++) {
            if (teams[DAT_006dc7e0].control == 0) {
                FUN_004bbff0((int)DAT_006dc7e0, s.vals + 5, s.vals + 6);
                s.choice = s.vals[(rand() * 5) / 0x7fff];
                if (teams[DAT_006dc7e0].sponsor[s.choice] == 0xff) {
                    teams[DAT_006dc7e0].sponsor[s.choice] =
                        (char)(*(int *)(&DAT_005ca150 + s.vals[5] * 8) +
                        ((rand() * s.vals[6]) / 0x7fff));
                    ((unsigned int *)(&DAT_0069ed3e + DAT_006dc7e0 * 0xe78))[s.choice] = 0;
                    teams[DAT_006dc7e0].sponsor_races_left[s.choice] =
                        (unsigned char)(DAT_0069cf0c - DAT_0069eb24) + 1;
                    teams[DAT_006dc7e0].sponsor_races[s.choice] =
                        (unsigned char)(DAT_0069cf0c - DAT_0069eb24) + 1;
                    teams[DAT_006dc7e0].field_2c2[s.choice] = 0;
                }
            }
        }
    }
}
