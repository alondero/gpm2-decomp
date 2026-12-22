// MATCH: exact
// Oracle function at virtual address 0x00412a50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e8b04;
extern int DAT_006e8ed0;
extern char DAT_006e9328;
extern char s_persbutt_edy_00715ca8[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00413200(void);
int FUN_0041a990(void);
int FUN_0041b090(void);

void FUN_00412a50(unsigned int param_1)
{
    DAT_006dd4f8 = 0xb;
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_persbutt_edy_00715ca8, DAT_006dc704, 0x6720);
    switch(param_1) {
    case 0:
        DAT_006e9328 = 4;
        FUN_0041b090();
        break;
    case 1:
        DAT_006e9328 = 5;
        FUN_0041b090();
        break;
    case 2:
        DAT_006e9328 = 6;
        FUN_0041b090();
        break;
    case 3:
        DAT_006e9328 = 7;
        FUN_0041b090();
        break;
    case 4:
        DAT_006e8b04 = (int)DAT_006dc7e0;
        DAT_006e9328 = 8;
        FUN_00413200();
        break;
    case 5:
        FUN_0041a990();
        break;
    }
}
