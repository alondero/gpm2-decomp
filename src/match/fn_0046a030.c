// MATCH: exact
// Oracle function at virtual address 0x0046a030.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#pragma pack(push, 1)
typedef struct { unsigned char b[144]; } _copy_144;
#pragma pack(pop)
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_006b4780;
extern short DAT_006dc7e0;
extern char DAT_00715080;
extern int DAT_00715090;
int FUN_00406e20(int param_1);
int FUN_00407470();
int FUN_0044ea90(int a1);
int FUN_00469f20(void);

void FUN_0046a030(void)
{
    unsigned int local_94 [36];

    switch (DAT_00715090) {
    case 0:
        if (DAT_0069c99c == DAT_0069c998) {
            FUN_00406e20(0);
        }
        else {
            FUN_00406e20(4);
            *(_copy_144 *)(local_94) = *(_copy_144 *)((unsigned int *)(&DAT_006b4780 + DAT_0069c998 * 0x90 + DAT_006dc7e0 * 0x1b0));
            *(_copy_144 *)((unsigned int *)(&DAT_006b4780 + DAT_0069c998 * 0x90 + DAT_006dc7e0 * 0x1b0)) = *(_copy_144 *)((unsigned int *)(&DAT_006b4780 + DAT_0069c99c * 0x90 + DAT_006dc7e0 * 0x1b0));
            *(_copy_144 *)((unsigned int *)(&DAT_006b4780 + DAT_0069c99c * 0x90 + DAT_006dc7e0 * 0x1b0)) = *(_copy_144 *)(local_94);
            DAT_00715080 = 0xff;
            FUN_0044ea90(0);
        }
        break;
    default:
        DAT_0069c998 = DAT_00715090 - 1;
        FUN_00469f20();
        FUN_00407470();
        break;
    }
}
