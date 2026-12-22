// MATCH: exact
// Oracle function at virtual address 0x00522300.

#include "car.h"
#include "team.h"

extern unsigned char *DAT_00638ba8;
extern unsigned char session_type;
int FUN_00489a20();
int FUN_00514530();

void FUN_00522300(int param_1)
{
    int aa;
    int nn;

    for (nn = 0; nn < 0x27; nn++) {
        if (teams[cars[nn].team].control == 1) {
            aa = 0;
            switch (session_type) {
            case 5:
                if (param_1 != 0) {
                    aa = 0;
                } else {
                    if (cars[nn].fuel_laps <= 5) {
                        aa = FUN_00489a20(nn);
                    }
                }
                aa = FUN_00514530(nn);
                break;
            case 4:
                if (cars[nn].fuel_laps <= 5) {
                    aa = FUN_00514530(nn);
                }
                break;
            case 1:
            case 3:
                aa = 5;
                break;
            case 2:
                aa = 5;
                break;
            }
            if (aa != 0) {
                DAT_00638ba8[nn * 0x606 + 0x7e] = (unsigned char)aa;
            }
        }
    }
}
