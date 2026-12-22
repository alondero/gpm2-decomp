// MATCH: exact
// Oracle function at virtual address 0x00460c70.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned char DAT_0069eb5a;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_006f734c;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00460e50(void);
int FUN_00460f80(void);
int FUN_00461830(int param_1);

void FUN_00460c70(void)
{
    int iVar1;

    int local_c;
    int local_8;
    int ff;
    int cc;
    int ss;

    local_8 = 0;
    local_c = 0x32;
    if (FUN_00461830((int)(&DAT_006dc7e0)[0]) == 0) {
        FUN_0044d6a0(0, 0, 0x280, 0x1cc);
        LoadStringA(DAT_006f7348, 0x1cd4, &DAT_006e8a00, 0xff);
        iVar1 = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x1f12, &DAT_006dace0, 0xff);
        ff = (int)&DAT_006dace0;
        FUN_0044d760(DAT_006e932c, ff, iVar1, 0);
    }
    else {
        DAT_0069c994 = -1;
        DAT_0069c998 = 0;
        LoadStringA(DAT_006f7348, 0x2432, &DAT_006dace0, 0xff);
        ss = (int)&DAT_006dace0;
        FUN_00405b30(ss, 0x140, 0xe0, 0, FUN_00460e50, FUN_00460f80);
        FUN_00405c90(1);
        LoadStringA(DAT_006f7348, 0x2772, &DAT_006dace0, 0xff);
        cc = (int)&DAT_006dace0;
        FUN_00405f00(0, cc, 0, 0, 2, 99, 1, 0, 0x5000);
        for (; local_8 < 6; local_8 = local_8 + 1) {
            if ((&DAT_0069eb5a)[DAT_006dc7e0 * 0xe78 + local_8] == 0) {
                FUN_00406630(local_8, 0x12, local_c, DAT_006f734c - 0x24, 0x12);
                local_c = local_c + 0x12;
                if (DAT_0069c994 == -1) {
                    DAT_0069c994 = local_8;
                }
            }
        }
        FUN_00406770(0);
    }
}
