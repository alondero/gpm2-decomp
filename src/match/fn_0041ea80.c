// MATCH: exact
// Oracle function at virtual address 0x0041ea80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_006be744;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006e8eec;
extern char DAT_006e9328;
extern int DAT_006f7348;
extern int DAT_006f734c;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_0041f210(void);
int FUN_0041f5c0(void);
int FUN_004415c0(unsigned int param_1, unsigned int param_2);
int sprintf();

void FUN_0041ea80(void)
{
    struct {
        int cc;
        int ss;
        int ff;
        int index;
        char text[140];
    } s;

    s.index = 0;
    DAT_0069c994 = 0;
    DAT_0069c998 = FUN_004415c0((int)DAT_006e9328, (int)DAT_006dc7e0);
    LoadStringA(DAT_006f7348, 0x193c, &DAT_006dace0, 0xff);
    s.ff = (int)&DAT_006dace0;
    sprintf(s.text, s.ff);
    FUN_00405b30(s.text, 0x140, 0x1a0, 4, FUN_0041f210, FUN_0041f5c0);
    DAT_006e8eec = 0x12f;
    DAT_006be744 = 0x1e;
    FUN_00405c90(1);
    LoadStringA(DAT_006f7348, 0x12f3, &DAT_006dace0, 0xff);
    s.ss = (int)&DAT_006dace0;
    FUN_00405f00(0, s.ss, 0x40, 0, 3, 0x6e, 1, 0, 0x4000);
    LoadStringA(DAT_006f7348, 0x1ef1, &DAT_006dace0, 0xff);
    s.cc = (int)&DAT_006dace0;
    FUN_00405f00(0, s.cc, 0xa9, 0, 2, 0x66, 2, 0, 0x4000);
    for (; s.index < 0x10; s.index = s.index + 1) {
        FUN_00406630(s.index, 0x12, s.index * 0x10 + 0x37, DAT_006f734c - 0x24, 0x14);
    }
    FUN_00406770(0);
}
