// MATCH: exact
// Oracle function at virtual address 0x00443160.

#include "track.h"
#include "staff.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern unsigned char DAT_006b6604;
extern unsigned char DAT_007168d8;
int find_engineer(int param_1);
int find_mechanic(int param_1);

unsigned int FUN_00443160(int param_1, unsigned int param_2)
{
    struct {
        unsigned int result;
        int sum;
        int loop;
        int second;
        int first;
    } f;

    f.result = 50000;
    f.sum = 0;
    f.first = find_engineer(param_1);
    f.second = find_mechanic(param_1);
    for (f.loop = 0; f.loop < 5; f.loop = f.loop + 1) {
        f.sum = f.sum +
            ((int)mechanics[f.second].assistants[f.loop] +
            (int)engineers[f.first].assistants[f.loop]);
    }
    f.result = f.result + f.sum * 500;
    if ((unsigned int)teams[param_1].home_circuit != param_2) {
        f.result = f.result +
            (unsigned int)(*(int *)(&DAT_007168d8 +
            (unsigned int)teams[param_1].home_country * 4 +
            tracks[param_2].country * 0x54) * f.sum) / 100;
    }
    else {
        f.result = f.result / 10;
    }
    return f.result;
}
