// MATCH: exact
// Oracle function at virtual address 0x004f64d0.

#include "car.h"

extern unsigned short focus_car;
extern unsigned short DAT_00645fe0;
extern short DAT_00645fe2;
extern unsigned char session_type;
extern unsigned int pressed_key;
int FUN_004f6460(void);
int FUN_004f6650(void);

void FUN_004f64d0(void)
{
    int iVar1;
    int local_c;
    int iVar2;

    switch (pressed_key) {
    case 0x25:
        if (DAT_00645fe0 != 0) {
            DAT_00645fe2 = focus_car;
        }
        DAT_00645fe0 = 0;
        iVar1 = (int)DAT_00645fe2;
        local_c = iVar1;
        do {
            iVar1 = iVar1 + 1;
            if (iVar1 >= 39) {
                iVar1 = 0;
            }
            if (cars[iVar1].status == session_type) {
                break;
            }
        } while (local_c != iVar1);
        FUN_004f6460();
        FUN_004f6650();
        break;
    case 0x27:
        if (DAT_00645fe0 != 0) {
            DAT_00645fe2 = focus_car;
        }
        DAT_00645fe0 = 0;
        iVar1 = (int)DAT_00645fe2;
        local_c = iVar1;
        do {
            iVar2 = iVar1;
            iVar1 = iVar1 - 1;
            if (iVar2 <= 0) {
                iVar1 = 0x26;
            }
            if (cars[iVar1].status == session_type) {
                break;
            }
        } while (local_c != iVar1);
        FUN_004f6460();
        FUN_004f6650();
        break;
    }
}
