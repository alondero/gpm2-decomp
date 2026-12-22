// MATCH: exact
// Oracle function at virtual address 0x00449390.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_0071508c;
extern char s_custom_pcx_00717380[];
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_004494d0(void);
int FUN_004498b0(void);
int FUN_00449fb0(unsigned char param_1);

void FUN_00449390(void)
{
    struct {
        int ff;
        int kk;
        int dead;
        int y1;
        int y2;
        int y3;
    } f;

    f.kk = 0x40;
    f.dead = f.kk + 0xd2;
    f.y1 = 0xb4;
    f.y2 = 0x140;
    f.y3 = 0x1cc;
    DAT_0069c998 = 0;
    DAT_0069c99c = 0;
    FUN_00411d80(s_custom_pcx_00717380, 0x14);
    LoadStringA(DAT_006f7348, 0x242f, &DAT_006dace0, 0xff);
    f.ff = (int)&DAT_006dace0;
    FUN_00405b30(f.ff, 0x260, 0x168, 0, FUN_004494d0, FUN_004498b0);
    DAT_006e8eec = 0xf;
    DAT_006be744 = 0x22;
    DAT_0071508c = DAT_0071508c | 0x20;
    FUN_00449fb0(1);
    FUN_00406630(1, f.y1 - DAT_006e8eec, f.kk, 0x88, 0xd0);
    FUN_00406630(1, f.y2 - DAT_006e8eec, f.kk, 0x88, 0xd0);
    FUN_00406630(2, f.y3 - DAT_006e8eec, f.kk, 0x88, 0xd0);
    FUN_00406770(0);
}
