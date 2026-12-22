// MATCH: exact
// Oracle function at virtual address 0x0052fb30.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand
#include "car.h"
#include "team.h"

extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00475390(unsigned int param_1, int param_2, int param_3);
int FUN_004a8dd0(int param_1, int param_2, unsigned int *param_3);
int FUN_00531b40(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int rand();

unsigned int FUN_0052fb30(int param_1, UINT param_2)
{
    int pp;
    int mm;
    int jj;
    int ww;
    unsigned char local_8 [4];

    if ((FUN_004a8dd0((int)cars[param_1].team,
        cars[param_1].seat, local_8) == 0 &&
        (10000 < (unsigned int)teams[cars[param_1].team].cash)
        ) && ((rand() * 3) / 0x7fff == 0)) {
        if (teams[cars[param_1].team].control == 1) {
            if (DAT_0057b2ee != 0) {
                LoadStringA(DAT_006f7348, 0x2404, &DAT_006e8a00, 0xff);
                pp = (int)&DAT_006e8a00;
                LoadStringA(DAT_006f7348, param_2, &DAT_006dace0, 0xff);
                mm = (int)&DAT_006dace0;
                FUN_00531b40((int)cars[param_1].team, DAT_006e932c,
                    mm, pp, 0);
            }
            else {
                LoadStringA(DAT_006f7348, 0x2404, &DAT_006e8a00, 0xff);
                jj = (int)&DAT_006e8a00;
                LoadStringA(DAT_006f7348, param_2, &DAT_006dace0, 0xff);
                ww = (int)&DAT_006dace0;
                FUN_0044d760(DAT_006e932c, ww, jj, 0);
            }
            FUN_00475390((int)cars[param_1].team, 0x18, 10000);
        }
        return 0;
    }
    else {
        return 1;
    }
}
