// MATCH: exact
// Oracle function at virtual address 0x0041a990.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006dace0;
extern int DAT_006dc704;
extern char DAT_006e8a00;
extern int DAT_006e8ed0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_00715d78;
extern char DAT_00715d7c;
extern char DAT_00715d80;
extern int DAT_0071760c;
extern char s_general_edy_00715d6c[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_0040bd00(void);
int FUN_0041a8f0(void);
int FUN_0041ab00(void);
int FUN_0041aef0(void);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_004508b0(void);

void FUN_0041a990(void)
{
    int pp;
    int mm;

    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_general_edy_00715d6c, DAT_006dc704, 0x7bc0);
    DAT_0069c994 = 0;
    DAT_0069c998 = FUN_0041a8f0();
    if (DAT_0069c998 == 0) {
        LoadStringA(DAT_006f7348, 0x1922, &DAT_006e8a00, 0xff);
        pp = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0xce, &DAT_006dace0, 0xff);
        mm = (int)&DAT_006dace0;
        FUN_0044d760(DAT_006e932c, mm, pp, 0x30);
    }
    else {
        FUN_0044e0e0(FUN_0041ab00, FUN_0041aef0, FUN_0040bd00);
        FUN_0044e240(0, &DAT_00715d78, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
        if (10 < DAT_0069c998) {
            FUN_0044e240(1, &DAT_00715d7c, 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
            FUN_0044e240(2, &DAT_00715d80, 500, 0x199, 0, 0x4027, 0, 5, 0);
            FUN_0044fe20(DAT_0071760c - 2, 0);
        }
        FUN_004508b0();
        FUN_0044ead0(0);
    }
}
