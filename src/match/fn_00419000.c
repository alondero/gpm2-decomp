// MATCH: exact
// Oracle function at virtual address 0x00419000.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "driver.h"
#include "team.h"

extern int DAT_0057b2ee;
extern int DAT_0069c994;
extern char DAT_006b3d28;
extern int DAT_006b7414;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
int FUN_00406e20(unsigned char param_1);
int FUN_00413200(void);
int FUN_0042b430(void);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(unsigned int param_1);
int FUN_00475390(unsigned int param_1, int param_2, int param_3);

void FUN_00419000(void)
{
    int pp;
    int mm;
    int jj;
    int ww;
    switch (DAT_00715090) {
    case 0: {
            if (drivers[DAT_0069c994].seat == 2) {
                LoadStringA(DAT_006f7348, 0x12e, &DAT_006e8a00, 0xff);
                pp = (int)&DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x2768, &DAT_006dace0, 0xff);
                mm = (int)&DAT_006dace0;
                FUN_0044d760(DAT_006e932c, mm, pp, 0);
            }
            if (DAT_006b7414 < (unsigned int)teams[DAT_006dc7e0].cash) {
                FUN_00406e20(4);
                FUN_00475390((int)DAT_006dc7e0, 0xe, DAT_006b7414);
                teams[DAT_006dc7e0].field_772++;

                drivers[DAT_0069c994].team = 0xe;
                drivers[DAT_0069c994].field_6a = 0;
                drivers[DAT_0069c994].field_6b = 0;
                FUN_0042b430();
                FUN_00413200();
                DAT_006b3d28 = 1;
            }
            else {
                FUN_00406e20(0);
                LoadStringA(DAT_006f7348, 0x2264, &DAT_006e8a00, 0xff);
                jj = (int)&DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x2419, &DAT_006dace0, 0xff);
                ww = (int)&DAT_006dace0;
                FUN_0044d760(DAT_006e932c, ww, jj, 0);
            }
        }
        break;
    case 1:
        FUN_00406e20(0);
        if (DAT_0057b2ee != 0) {
            FUN_0044ead0(0);
        }
        break;
    }
}
