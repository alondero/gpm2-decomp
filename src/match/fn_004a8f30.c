// MATCH: exact
// Oracle function at virtual address 0x004a8f30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned short DAT_00651b48;
extern unsigned char DAT_0067db30;
extern unsigned int DAT_006be738;
extern unsigned int DAT_006dc704;
extern unsigned int main_window;
extern unsigned int control_count;
extern unsigned char DAT_00718c44;
extern char s_dumgame_pcx_00718c38[];
int FUN_00407550(void);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);
int FUN_004a9420(void);
int FUN_004a9d50(void);
int FUN_004aa050(void);
int FUN_004f4b30(void);
int FUN_004f7d80(int param_1, unsigned int param_2);
HCURSOR FUN_00509e50(LPCSTR param_1);
int FUN_00523130(void);

void FUN_004a8f30(int param_1)
{
    int local_8;

    FUN_004f4b30();
    if (network_mode != 0) {
        FUN_00523130();
    }
    FUN_00411d80(s_dumgame_pcx_00718c38, 0x104);
    for (local_8 = 0; local_8 < 0x27; local_8 = local_8 + 1) {
        *(unsigned int *)(&DAT_0067db30 + local_8 * 4) = 0;
    }
    DAT_006dc704 = DAT_006be738;
    if ((network_mode != 0) && (network_player != 0)) {
        FUN_0044e0e0(FUN_004a9d50, FUN_004aa050, FUN_00407550);
    }
    else {
        FUN_0044e0e0(FUN_004a9420, FUN_004aa050, FUN_00407550);
    }
    FUN_0044e240(2, &DAT_00718c44, 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
    if (param_1 != 0) {
        FUN_00450010(control_count - 1);
        FUN_00509e50((LPCSTR)0x7f02);
    }
    FUN_0044ead0(0);
    DAT_00651b48 = (unsigned short)param_1;
    FUN_004f7d80(0, main_window);
    FUN_00523130();
}
