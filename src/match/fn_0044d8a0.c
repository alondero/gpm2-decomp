// MATCH: exact
// Oracle function at virtual address 0x0044d8a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0067db2a;
extern unsigned int DAT_00713d40;
extern unsigned int DAT_0071755c;
extern unsigned int DAT_0071b33c;
int FUN_004078a0(void);
int FUN_004078d0(void);
int FUN_004f50e0(int param_1);
int FUN_004f7d80(int param_1, unsigned int param_2);
int FUN_004f8950(void);

int FUN_0044d8a0(unsigned int param_1, LPCSTR param_2, LPCSTR param_3, unsigned int param_4)
{
    struct {
        int result;
        int second;
        int first;
    } s;

    s.first = DAT_0071b33c;
    s.second = DAT_00713d40;
    FUN_004078a0();
    FUN_004f7d80(DAT_0071b33c, DAT_00713d40);
    DAT_0071755c = 1;
    MessageBeep(param_4 & 0xffff);
    s.result = MessageBoxA((HWND)0x0, param_2, param_3, (unsigned int)(unsigned short)param_4 | 0x2000);
    FUN_004f50e0(0);
    FUN_004f8950();
    DAT_0071755c = 0;
    if (DAT_0067db2a == 1) {
        FUN_004078d0();
    }
    return s.result;
}
