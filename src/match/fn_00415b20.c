// MATCH: exact
// Oracle function at virtual address 0x00415b20.

#include "driver.h"
#include "team.h"

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_0069c998;
extern char DAT_0069ec20;
extern char DAT_006b3d28;
extern unsigned char DAT_006b7588;
extern short DAT_006dc7e0;
extern int DAT_00715090;
int FUN_00406e20(int param_1);
int FUN_00407470();
int FUN_004159b0(void);
int FUN_0042b430(void);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_0044ea90(int a1);
int FUN_0044ead0(int a1);
int FUN_005022a0(int param_1, int param_2, int param_3);

void FUN_00415b20(void)
{
    struct {
        int first;
        int second;
    } f;
#define first f.first
#define second f.second

    switch(DAT_00715090) {
    case 0:
        if (DAT_006b7588 == DAT_0069c998) {
            FUN_00406e20(0);
            if (DAT_0057b2ee != 0) {
                FUN_0044ead0(0);
            }
        }
        else {
            DAT_006b3d28 = 1;
            FUN_00406e20(4);
            first = *(unsigned int *)(&DAT_0069ec20 + (int)DAT_006dc7e0 * 0xe78 + (DAT_0069c998 + 0x40000000 - 0x40000000) * 4);
            *(unsigned int *)(&DAT_0069ec20 + (int)DAT_006dc7e0 * 0xe78 + (DAT_0069c998 + 0x40000000 - 0x40000000) * 4) =
                teams[(int)DAT_006dc7e0].insurance_policy[(unsigned int)DAT_006b7588];
            teams[(int)DAT_006dc7e0].insurance_policy[(unsigned int)DAT_006b7588] = first;
            first = FUN_004417d0((int)DAT_006dc7e0, DAT_006b7588) - 1;
            second = FUN_004417d0((int)DAT_006dc7e0, DAT_0069c998) - 1;
            drivers[second].seat = DAT_006b7588;
            drivers[first].seat = (unsigned char)DAT_0069c998;
            if ((int)(unsigned int)DAT_006b7588 < (int)DAT_0069c998) {
                if ((char)drivers[second].morale < 4) {
                    drivers[second].morale++;
                }
                if (0 < (char)drivers[first].morale) {
                    (drivers[first].morale)--;
                }
            }
            else {
                if ((char)drivers[first].morale < 4) {
                    drivers[first].morale++;
                }
                if (0 < (char)drivers[second].morale) {
                    (drivers[second].morale)--;
                }
            }
            if (((char)drivers[first].morale < 0) ||
                ('\n' < (char)drivers[first].morale)) {
                drivers[first].morale = 0;
            }
            else if (4 < (char)drivers[first].morale) {
                drivers[first].morale = 4;
            }
            if (DAT_0057b2ee != 0) {
                if (DAT_0057b2e6 != 0) {
                }
            }
            FUN_005022a0(first, 0xb, 1);
            FUN_005022a0(second, 0xb, 0xffffffff);
            FUN_0042b430();
            FUN_0044ea90(0);
        }
        break;
    default:
        if ((DAT_00715090 != 3) || (FUN_004417d0((int)DAT_006dc7e0, 2) != 0)) {
            DAT_006b7588 = DAT_00715090 - 1;
            FUN_004159b0();
            FUN_00407470();
        }
        break;
    }
}
