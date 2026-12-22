// MATCH: exact
// Oracle function at virtual address 0x0044b210.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0054e6c0;
extern unsigned int DAT_006973dc;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8ed0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f734c;
extern unsigned int DAT_0071508c;
extern unsigned char DAT_00717458;
extern unsigned char DAT_0071745c;
extern unsigned char DAT_00717460;
extern char s_callcanc_edy_00717448[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_004066b0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6);
int FUN_00406770(unsigned char param_1);
char FUN_0044b3c0();
int FUN_0044b5f0(void);
int FUN_0044bad0(void);
unsigned int FUN_00504ca0(void);
int __stdcall DirectPlayEnumerateA_0053a048(int param_1, int param_2);

void FUN_0044b210(void)
{
    struct {
        int cache;
        int zero;
        int saved_be744;
        int center;
        int saved_e8eec;
    } f;

    f.zero = 0;
    FUN_00504ca0();
    DAT_0069c994 = DAT_0054e6c0;
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_callcanc_edy_00717448, DAT_006dc704, 0x5280);
    LoadStringA(DAT_006f7348, 15000, &DAT_006dace0, 0xff);
    f.cache = (int)&DAT_006dace0;
    FUN_00405b30(f.cache, 0x120, 0xe0, 0, FUN_0044b5f0, FUN_0044bad0);
    DAT_0071508c = DAT_0071508c | 0x20;
    DAT_006e8eec = 0xf;
    DAT_006be744 = 0x22;
    f.center = (DAT_006f734c - 0xa0) >> 1;
    f.saved_e8eec = DAT_006e8eec;
    f.saved_be744 = DAT_006be744;
    DAT_006be744 = 0;
    DAT_006e8eec = DAT_006be744;
    FUN_00405f00(0, &DAT_00717458, 0x23a, 0x199, 2, 0x401b, 1, 7, 0);
    FUN_00405f00(0, &DAT_0071745c, 500, 0x199, 2, 0x32, 0, 3, 0);
    FUN_00405f00(0, &DAT_00717460, 0x1ae, 0x199, 2, 0x31, 0, 5, 0);
    DAT_006e8eec = f.saved_e8eec;
    DAT_006be744 = f.saved_be744;
    FUN_004066b0(10, 0, 0, 1, 1, 0x4009);
    FUN_004066b0(10, 0, 0, 1, 1, 0x4009);
    DAT_006973dc = 0;
    DirectPlayEnumerateA_0053a048((int)FUN_0044b3c0, 0);
    FUN_00406770(0);
}
