// MATCH: exact
// Oracle function at virtual address 0x0043e580.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069f61e;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb2a;
extern unsigned char DAT_006adb50;
extern unsigned char DAT_006adb89;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_0071508c;
extern unsigned char DAT_007170d8;
extern unsigned char DAT_007170dc;
extern unsigned char DAT_007170e0;
extern unsigned char DAT_007170e4;
extern unsigned char DAT_007170e8;
extern unsigned char DAT_007170ec;
extern unsigned char DAT_007170f0;
extern unsigned char *PTR_s_Brazil_0071e800;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406770(unsigned char param_1);
unsigned char * FUN_004087b0(int param_1);
int FUN_0043e940(void);
int FUN_0043ecc0(void);
int FUN_00449fb0(unsigned char param_1);
int FUN_0046f4f0();
int sprintf();

void FUN_0043e580(void)
{
    struct {
        int cache3;
        int cache2;
        int cache1;
        int loop;
        int y;
        char text[72];
        int x2;
        int x1;
    } f;

    f.x1 = 0x82;
    f.x2 = 0x159;
    f.y = 0x32;
    LoadStringA(DAT_006f7348, 0x11b2, &DAT_006dace0, 0xff);
    f.cache1 = (int)&DAT_006dace0;
    sprintf(f.text, f.cache1, FUN_004087b0(DAT_0069c998));
    FUN_00405b30(f.text, 0x220, 0x140, 8, FUN_0043e940, FUN_0043ecc0);
    DAT_0071508c = DAT_0071508c | 0x20;
    DAT_006e8eec = 0xf;
    DAT_006be744 = 0x22;
    FUN_00449fb0(2);
    for (f.loop = 0; f.loop < 6; f.loop = f.loop + 1) {
        FUN_00405f00(1, &DAT_007170d8, f.x1, f.y, 2, 0, 0xe, 0, 0x10);
        FUN_00405f00(2, &DAT_007170dc, f.x1 + 100, f.y, 2, 0, 0xe, 0, 8);
        f.y = f.y + 0x14;
    }
    f.y = 0x32;
    for (f.loop = 0; f.loop < 6; f.loop = f.loop + 1) {
        FUN_00405f00(1, &DAT_007170e0, f.x2, f.y, 2, 0, 0xe, 0, 0x10);
        FUN_00405f00(2, &DAT_007170e4, f.x2 + 100, f.y, 2, 0, 0xe, 0, 8);
        f.y = f.y + 0x14;
    }
    FUN_00405f00(0, (&PTR_s_Brazil_0071e800)[(unsigned char)(&DAT_006adb89)[DAT_0069c998 * 0xae]], 0x81, 0xd1, 4, 0,
        0, 0, 0);
    FUN_0046f4f0(0x158, 0xb1, 0x1ec, 0xc2, 0, 0x13, FUN_004087b0(DAT_0069c998), 8);
    sprintf(f.text, &DAT_007170e8,
        (unsigned int)(unsigned char)((unsigned char (*)[0xe78])&DAT_0069f61e)[(unsigned int)(unsigned char)(&DAT_006adb21)[DAT_0069c998 * 0xae]][((unsigned int)(unsigned char)(&DAT_006adb22)[DAT_0069c998 * 0xae] + 0)]);
    FUN_0046f4f0(0x83, 0xb3, 0xf9, 0xc3, 0, 2, f.text, 0);
    sprintf(f.text, &DAT_007170ec, (unsigned int)(unsigned char)(&DAT_006adb2a)[DAT_0069c998 * 0xae]);
    FUN_0046f4f0(0x158, 0xd1, 0x1ec, 0xe2, 0, 2, f.text, 0);
    FUN_00405f00(0, &DAT_007170f0, 0x1d8, 0xeb, 1, 0, 0,
        ((((&DAT_006adb50)[DAT_0069c998 * 0xae] == 0) ? -1 : 0) & 0xfffffffe) + 0x5b, 0x8000);
    LoadStringA(DAT_006f7348, 0x3ae5, &DAT_006dace0, 0xff);
    f.cache2 = (int)&DAT_006dace0;
    FUN_00405f00(0, f.cache2, 0, 0, 2, 0x6e, 1, 0, 0x4100);
    LoadStringA(DAT_006f7348, 0x3ae6, &DAT_006dace0, 0xff);
    f.cache3 = (int)&DAT_006dace0;
    FUN_00405f00(0, f.cache3, 0xf1, 0, 2, 0x6e, 1, 0, 0x5000);
    FUN_00406770(0);
}
