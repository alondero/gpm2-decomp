// MATCH: exact
// Oracle function at virtual address 0x004118c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0057b2e6;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern unsigned char DAT_006dc700;
extern int DAT_007153f4;
extern int DAT_007153f8;
int FUN_00411980(void);
int FUN_004119b0(void);
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);
HCURSOR FUN_00509e50(LPCSTR param_1);
int FUN_0050ab10(void);

void FUN_004118c0(int param_1)
{
    unsigned char local_4[2];

    if ((DAT_0057b2ee == 2) && (DAT_0057b2ea >= 2)) {
        local_4[0] = (unsigned char)DAT_0057b2e6;
        local_4[1] = (unsigned char)param_1;
        FUN_00506c40(0x83, 0, 0xfc, 0, &local_4[0], 2);
    }
    else {
        FUN_00506c40(0x13, 0, 0xfe, 0, &DAT_006dc700, 1);
    }
    FUN_00509e50(0x7f02);
    FUN_0050ab10();
    if (param_1 != 0) {
        DAT_007153f4 = FUN_00411980;
    }
    else {
        DAT_007153f4 = FUN_004119b0;
    }
    DAT_007153f8 = SetTimer((HWND)0x0, 0, 6000, DAT_007153f4);
}
