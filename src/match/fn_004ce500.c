// MATCH: exact
// Oracle function at virtual address 0x004ce500.

#include "team.h"

extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern char DAT_005c9564;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern unsigned char DAT_0069f2a4;
extern unsigned char DAT_0069f2a9;
extern unsigned short DAT_0069f2ac;
extern unsigned char DAT_0069f976;
extern unsigned char DAT_006adb1e;
extern int FUN_004ce7e0();
extern int FUN_004cf360();
extern int FUN_004d20a0();
extern int FUN_004e59b0();

void FUN_004ce500(void)
{
    int local_4;

    if (DAT_0057b2ee != 0) {
        for (local_4 = 0; (DAT_0057b2ea + 0) > local_4; local_4++) {
            teams[local_4].total_points = teams[local_4].total_points + teams[local_4].points;
            teams[local_4].points = 0;
        }
        FUN_004d20a0();
    }
    else {
        DAT_0069c998 = FUN_004cf360();
        teams[DAT_0069c998].total_points = teams[DAT_0069c998].total_points + teams[DAT_0069c998].points;
        teams[DAT_0069c998].points = 0;
        FUN_004e59b0(0, 0, 0);
        DAT_005c9564 = 1;
        if (DAT_006adb1e == 0xa) {
            DAT_0069c99c = 0x19;
        }
        else {
            if (DAT_006adb1e == 3 && DAT_0069f2a4 != 0) {
                DAT_0069c99c = 0x17;
                DAT_005c9564 = 1;
                switch (DAT_0069f2a4) {
                case 1:
                    if (DAT_0069f2ac >= 3) {
                        DAT_0069c99c = 0x16;
                        DAT_005c9564 = 0;
                    }
                    break;
                case 2:
                case 4:
                    if (DAT_0069f2a9 >= 1) {
                        DAT_0069c99c = 0x16;
                        DAT_005c9564 = 0;
                    }
                    break;
                case 3:
                    if (DAT_0069f2ac >= 1) {
                        DAT_0069c99c = 0x16;
                        DAT_005c9564 = 0;
                    }
                    break;
                case 5:
                    if (DAT_0069f2a9 >= 1 && DAT_0069f976 >= 1) {
                        DAT_0069c99c = 0x16;
                        DAT_005c9564 = 0;
                    }
                    break;
                }
            }
            else {
                if ((unsigned int)teams[DAT_0069c998].cash <= 0) {
                    DAT_0069c99c = 0x18;
                    DAT_005c9564 = 0;
                }
            }
        }
        FUN_004ce7e0();
    }
}
