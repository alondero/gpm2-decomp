// MATCH: exact
// Oracle function at virtual address 0x0043f200.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "driver.h"

extern int DAT_0069c998;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern int DAT_0071508c;
extern unsigned char DAT_00717100;
extern unsigned char DAT_00717104;
extern unsigned char DAT_00717108;
extern unsigned char DAT_0071710c;
extern unsigned char DAT_00717110;
extern unsigned char DAT_00717114;
extern unsigned char DAT_00717118;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00406770(unsigned char param_1);
unsigned char * FUN_004087b0(int param_1);
int FUN_00412760(void);
int FUN_0043f4c0(void);
int FUN_0043f590(void);
int FUN_00449fb0(unsigned char param_1);
int FUN_0046f4f0(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int sprintf();

void FUN_0043f200(void)
{
    char pp [100];
    int mm;
    char *jj;

    mm = 0;
    FUN_00412760();
    LoadStringA(DAT_006f7348, 0x3b32, &DAT_006dace0, 0xff);
    jj = &DAT_006dace0;
    sprintf(pp, jj, FUN_004087b0(DAT_0069c998));
    FUN_00405b30(pp, 0x158, 0x12e, 8, FUN_0043f4c0, FUN_0043f590);
    DAT_0071508c = DAT_0071508c | 0x20;
    DAT_006e8eec = 0xf;
    DAT_006be744 = 0x22;
    FUN_00449fb0(2);
    for (; mm < 7; mm = mm + 1) {
        switch(mm) {
        case 0:
            sprintf(pp, &DAT_00717100, (unsigned int)drivers[(&DAT_0069c998)[0]].races);
            break;
        case 1:
            sprintf(pp, &DAT_00717104, (unsigned int)drivers[DAT_0069c998].wins);
            break;
        case 2:
            sprintf(pp, &DAT_00717108, (unsigned int)drivers[DAT_0069c998].points);
            break;
        case 3:
            sprintf(pp, &DAT_0071710c, (unsigned int)drivers[DAT_0069c998].poles);
            break;
        case 4:
            sprintf(pp, &DAT_00717110, (unsigned int)drivers[DAT_0069c998].fastest_laps);
            break;
        case 5:
            sprintf(pp, &DAT_00717114, (unsigned int)drivers[DAT_0069c998].points_finishes);
            break;
        case 6:
            sprintf(pp, &DAT_00717118, (unsigned int)drivers[DAT_0069c998].championships);
            break;
        }
        FUN_0046f4f0(0xa5, mm * 0x19 + 0x3c, 0xf0, mm * 0x19 + 0x50, 0, 4, pp, 0);
    }
    FUN_00406770(0);
}
