// MATCH: exact
// Oracle function at virtual address 0x004e5220.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_005be7c0;
extern short DAT_00645d02;
extern char DAT_006dace0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00717610;
extern char s_Grand_Prix_Manager_2_00715030[];
extern char s_records_dat_0071abbc[];
unsigned int FUN_00403510(LPCSTR param_1, LPCCH param_2, UINT param_3);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450160(int param_1, int param_2);
int FUN_00450ad0(void);
int FUN_004c3df0(void);
int FUN_004cf1e0(void);
int FUN_004e54c0(void);
int FUN_004ea7b0(void);

void FUN_004e5220(void)
{
    int iVar1;

    switch (DAT_00717610) {
    case 0:
        break;
    case 1:
        if (DAT_00645d02 == 10) {
            FUN_004c3df0();
        }
        else if (DAT_00645d02 == 0xb) {
            FUN_004cf1e0();
        }
        else {
            FUN_004ea7b0();
        }
        break;
    case 2:
        LoadStringA(DAT_006f7348, 0x3b84, &DAT_006dace0, 0xff);
        iVar1 = (int)&DAT_006dace0;
        if (FUN_0044d760(DAT_006e932c, iVar1, s_Grand_Prix_Manager_2_00715030, 1) == 1) {
            FUN_00450160(2, 0);
            FUN_004e54c0();
            FUN_00403510(s_records_dat_0071abbc, &DAT_005be7c0, 0x3c2);
            FUN_0044ead0(0);
        }
        break;
    default:
        FUN_00450ad0();
        break;
    }
}
