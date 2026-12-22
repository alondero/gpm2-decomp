// MATCH: exact
// Oracle function at virtual address 0x004f9d10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#pragma pack(push, 1)
struct car_state_004f9d10 { char data[0x606]; };
#pragma pack(pop)
extern struct car_state_004f9d10 DAT_00589ff0;
extern int DAT_0058a5f8;
extern int DAT_0058a5fc;
extern int DAT_0058a600;
extern int DAT_00638ba8;
extern int DAT_0069c998;
extern short DAT_006dc7e0;
int FUN_004a1f20(int param_1, int param_2);
int FUN_004f9db0(int param_1);
int FUN_004f9f00(void);
int FUN_004fbcb0(void);
int FUN_005270f0(void);

void FUN_004f9d10(void)
{
    int old_selection;

    old_selection = DAT_0069c998;
    --DAT_0069c998;
    if (old_selection == 0) {
        DAT_0069c998 = 2;
    }
    DAT_0058a5fc = FUN_004f9db0(DAT_0069c998);
    if (DAT_0058a5fc == -1) {
        FUN_004fbcb0();
        FUN_005270f0();
    }
    else {
        DAT_0058a600 = (int)(short)DAT_006dc7e0;
        DAT_0058a5f8 = FUN_004a1f20(DAT_0058a5fc, DAT_0058a600);
        DAT_00589ff0 = *(struct car_state_004f9d10 *)DAT_00638ba8;
        FUN_004f9f00();
    }
}
