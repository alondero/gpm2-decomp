// MATCH: exact
// Oracle function at virtual address 0x00413200.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern int DAT_006e8b04;
extern int DAT_006e8ed0;
extern int DAT_006f7344;
extern int _DAT_006b7570;
extern char s_flagpics_edy_00715ce0[];
extern char s_persbutt_edy_00715cd0[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00413280(void);

void FUN_00413200(void)
{
    if (DAT_0057b2ee != 0) {
        DAT_006e8b04 = DAT_0057b2e6;
    }
    else {
        DAT_006e8b04 = (int)DAT_006dc7e0;
    }
    _DAT_006b7570 = 0;
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_persbutt_edy_00715cd0, DAT_006dc704, 0x5280);
    FUN_00403340(s_flagpics_edy_00715ce0, DAT_006f7344, 0xc004);
    FUN_00413280();
}
