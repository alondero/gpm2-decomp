// MATCH: exact
// Oracle function at virtual address 0x004e7d60.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#include <windows.h>
#undef memcpy

extern char DAT_005b7980;
extern char DAT_005b7a30;
extern int DAT_005bb144;
extern short DAT_00645d02;
extern char DAT_00692f9c;
extern int DAT_0069c994;
extern char DAT_006e574c;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_00715090;
extern int DAT_00717610;
extern char DAT_0071ac6c;
extern unsigned char DAT_0071ac70;
extern char DAT_0071ac74;
extern char s_Click_Me_For_A_Cheat__0071afc0[];
int FUN_0040b0a0(void);
int FUN_0044ead0(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_0044fe90(int param_1, int param_2);
int FUN_00450270(int param_1, int param_2);
int FUN_00450ad0(void);
int FUN_004c3df0(void);
int FUN_004ce7e0(void);
int FUN_004d21d0(void);
int memcpy();

void FUN_004e7d60(void)
{
    HMENU hh;
    int local_c;

    if (DAT_006e8ef0 == '\n') {
        local_c = *(unsigned int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
        local_c = *(unsigned int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    switch(local_c) {
    case 1:
        if (DAT_0071ac70 != 0) {
            DAT_0071ac70 = 0;
            DAT_0071ac6c = DAT_0071ac74;
            memcpy(&DAT_005b7980, &DAT_005b7a30, 0xae);
        }
        FUN_00450270(0, 0);
        if (DAT_00645d02 == 0) {
            FUN_0040b0a0();
        }
        else if (DAT_00645d02 == 10) {
            FUN_004c3df0();
        }
        else {
            FUN_004ce7e0();
        }
        break;
    case 2:
        DAT_0069c994 = DAT_0069c994 + 1;
        if (*(short *)(DAT_005bb144 + 0x3660) - 1 == DAT_0069c994) {
            FUN_0044fe20(2, 0);
        }
        FUN_0044fe90(3, 0);
        FUN_0044ead0(0);
        break;
    case 3:
        DAT_0069c994 = DAT_0069c994 - 1;
        if (DAT_0069c994 == 0) {
            FUN_0044fe20(3, 0);
        }
        FUN_0044fe90(2, 0);
        FUN_0044ead0(0);
        break;
    case 4:
        hh = GetSystemMenu(DAT_006e932c, 0);
        AppendMenuA(hh, 0x800, 100, (LPCSTR)0x0);
        AppendMenuA(hh, 0, 100, s_Click_Me_For_A_Cheat__0071afc0);
        break;
    case 5:
        FUN_004d21d0();
        break;
    default:
        FUN_00450ad0();
        break;
    }
}
