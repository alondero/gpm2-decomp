// MATCH: exact
// Oracle function at virtual address 0x004117b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef int code();

extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_0066dc37;
extern char DAT_0067db2b;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
extern char s_dumgame_pcx_00715c18[];
int FUN_00407550(void);
int FUN_004112e0(void);
int FUN_004118c0(int param_1);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_0042cc20(void);
int FUN_0043b8a0(void);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_004875a0(void);
int FUN_004a2100(code *param_1);
int FUN_004f4b30(void);

void FUN_004117b0(void)
{
    int iVar1;
    int ff;
    int ss;

    LoadStringA(DAT_006f7348, 0x12ed, &DAT_006e8a00, 0xff);
    ff = (int)&DAT_006e8a00;
    LoadStringA(DAT_006f7348, 0x12ec, &DAT_006dace0, 0xff);
    ss = (int)&DAT_006dace0;
    if (FUN_0044d760(DAT_006e932c, ss, ff, 0x31) == 1) {
        if (DAT_0057b2ee != 0) {
            FUN_004118c0(0);
        }
        else {
            FUN_004f4b30();
            GetSystemMenu(DAT_006e932c, 1);
            iVar1 = FUN_004112e0();
            if (iVar1 != 0) {
                FUN_004a2100(FUN_00407550);
            }
            FUN_0042cc20();
            FUN_0043b8a0();
            if (iVar1 != 0) {
                FUN_00411d80(s_dumgame_pcx_00715c18, 0x104);
            }
        }
    }
    else if ((DAT_0066dc37 != 0) && (DAT_0067db2b == 1)) {
        FUN_004875a0();
    }
}
