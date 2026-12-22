// MATCH: exact
// Oracle function at virtual address 0x00411ac0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_006dc700;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_0071b944;
int FUN_004103e0(void);
int FUN_004118c0(int param_1);
int FUN_004b3f60(void);
int FUN_0050a830(void);

void FUN_00411ac0(void)
{
    if (FUN_004103e0() == 1) {
        FUN_004b3f60();
        if ((DAT_0071b944 == 0) && (DAT_0057b2ee == 1)) {
            DestroyWindow(DAT_006e932c);
        }
        else if (DAT_0057b2ee != 0) {
            FUN_0050a830();
            FUN_004118c0(1);
        }
        else {
            DestroyWindow(DAT_006e932c);
        }
    }
    else {
        DAT_006dc700 = 1;
    }
}
