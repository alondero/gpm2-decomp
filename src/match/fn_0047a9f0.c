// MATCH: exact
// Oracle function at virtual address 0x0047a9f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006f7348;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406770(unsigned char param_1);
int FUN_0047aad0(void);
int FUN_0047b000(void);
int FUN_0047df70(int param_1);
int FUN_0047e000(int param_1);

void FUN_0047a9f0(void)
{
    struct {
        char *second;
        char *first;
    } s;

    LoadStringA(DAT_006f7348, 0x1892, &DAT_006dace0, 0xff);
    s.first = &DAT_006dace0;
    FUN_00405b30(s.first, 0x1c4, 0x13a, 0, FUN_0047aad0, FUN_0047b000);
    FUN_00405c90(1);
    if ((FUN_0047df70((int)DAT_006dc7e0) != 0) || (FUN_0047e000((int)DAT_006dc7e0) != 0)) {
        LoadStringA(DAT_006f7348, 0x1893, &DAT_006dace0, 0xff);
        s.second = &DAT_006dace0;
        FUN_00405f00(0, s.second, 0, 0, 2, 0x67, 1, 0, 0x5000);
    }
    FUN_00406770(0);
}
