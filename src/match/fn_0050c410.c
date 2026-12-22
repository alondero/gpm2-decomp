// MATCH: exact
// Oracle function at virtual address 0x0050c410.

#include "car.h"
#include "team.h"

extern short DAT_0066d26a;
extern unsigned char session_type;
unsigned int FUN_00487130(void);
int FUN_0050c5f0(void);
int FUN_0050ca80(int param_1, int param_2, int param_3);

void FUN_0050c410(void)
{
    struct {
        int local_14;
        int local_10;
        int local_c;
        int uVar1;
    } f;

    f.local_c = 0;
    if (session_type == 2) {
        FUN_0050c5f0();
    }
    else if (session_type != 4) {
        for (f.local_c = 0; f.local_c < (DAT_0066d26a+0); f.local_c = f.local_c + 1) {
            if ((cars[f.local_c].status < 8) &&
                (teams[cars[f.local_c].team].control == 1)) {
                f.local_14 = 0;
                for (f.local_10 = 0; f.local_10 < 8; f.local_10 = f.local_10 + 1) {
                    if ((cars[f.local_c].tyres[f.local_10].compound != 0) &&
                        ((char)cars[f.local_c].tyres[f.local_10].condition < 'd')) {
                        f.local_14 = f.local_14 + 1;
                    }
                }
                if (f.local_14 < 4) {
                    f.uVar1 = cars[f.local_c].tyre_set;
                    if ((FUN_00487130() != 6) && ((session_type == 2 || (session_type == 3)))) {
                        FUN_0050ca80(f.local_c, 9, 1);
                    }
                    cars[f.local_c].tyre_set = f.uVar1;
                }
            }
        }
    }
}
