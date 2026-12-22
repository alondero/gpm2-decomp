// MATCH: exact
// Oracle function at virtual address 0x004eae90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef int code();

extern unsigned int DAT_0057b2ee;
extern char DAT_005b0ae0;
extern int DAT_005b0b04;
extern short DAT_00645d02;
extern int DAT_006f7344;
extern int DAT_00713cf0;
extern char DAT_0071b140;
extern int DAT_0071be7c;
extern char s_dumgame_pcx_0071b144[];
extern char s_redbloks_edy_0071b130[];
extern char s_resulcar_edy_0071b120[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00407550(void);
int FUN_00407790(unsigned int param_1, unsigned int param_2);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_004508b0(void);
int FUN_004a2100(code *param_1);
int FUN_004eafb0(void);
int FUN_004eafd0(void);
int FUN_004eb040(void);
int FUN_004eb3f0(void);

void FUN_004eae90(void)
{
    DAT_005b0ae0 = 0;
    DAT_0071be7c = 2;
    DAT_005b0b04 = 0x15e;
    if (DAT_0057b2ee != 0) {
        FUN_004a2100(FUN_00407550);
    }
    FUN_00403340(s_resulcar_edy_0071b120, DAT_006f7344, 62000);
    FUN_00403340(s_redbloks_edy_0071b130, DAT_00713cf0, 0x6e9a);
    FUN_0044e0e0(FUN_004eafb0, FUN_004eafd0, FUN_00407550);
    FUN_0044e240(2, &DAT_0071b140, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    if (DAT_00645d02 != 10) {
        FUN_004508b0();
    }
    FUN_0044ead0(0);
    if (DAT_0057b2ee != 0) {
        FUN_00407790(FUN_004eb040, 1);
        FUN_004eb040();
    }
    else {
        FUN_00407790(FUN_004eb3f0, 0xf);
    }
    if (DAT_0057b2ee != 0) {
        FUN_00411d80(s_dumgame_pcx_0071b144, 0x104);
    }
}
