// MATCH: exact
// Oracle function at virtual address 0x004abdd0.

#include "car.h"
#include "driver.h"

extern int DAT_0065123c;
extern char DAT_0066d1cc;
extern int DAT_0071879c;
extern int DAT_007191ec;
int FUN_004a0a20(int param_1);
int play_commentary(int param_1, unsigned int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int rand();

void FUN_004abdd0(int param_1)
{
    int iVar1;

    if ((DAT_007191ec == 0) && ((rand() * 7) / 0x7fff == 0)) {
        if (DAT_0065123c < param_1) {
            iVar1 = FUN_004a0a20(DAT_0065123c);
            if (DAT_0071879c == iVar1) {
                DAT_0071879c = -1;
                DAT_0065123c = param_1;
                DAT_0066d1cc = 2;
            }
            else {
                DAT_0071879c = iVar1;
                play_commentary(0x48, 0, 4, DAT_0065123c,
                    (int)(char)drivers[cars[iVar1].driver].id, 0, 0);
                DAT_0065123c = DAT_0065123c + 1;
            }
        }
        else {
            DAT_0065123c = param_1;
            DAT_0066d1cc = 2;
        }
    }
}
