// MATCH: exact
// Oracle function at virtual address 0x004f2e30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern unsigned int DAT_005b0220;
extern unsigned int DAT_0069c998;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006be770;
extern unsigned char DAT_006bec30;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dfa50;
extern unsigned char DAT_006e8b30;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071b2e8;
extern unsigned char DAT_0071b2ec;
extern unsigned char DAT_0071b2f0;
extern unsigned char DAT_0071b2f4;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406770(unsigned char param_1);
int FUN_0046f4f0(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int FUN_004f3110(void);
int FUN_004f36f0(void);
int sprintf();
int strcpy();

void FUN_004f2e30(unsigned int param_1)
{
    struct {
        int cccc;
        int cc;
        int ss;
        int ff;
        int vv;
        int ii;
        unsigned int local_3c;
        char local_38[52];
    } f;

    DAT_005b0220 = param_1;
    switch(DAT_005b0220) {
    case 1:
        LoadStringA(DAT_006f7348, 0x22eb, &DAT_006dace0, 0xff);
        f.ii = (int)&DAT_006dace0;
        strcpy(f.local_38, f.ii);
        f.local_3c = *(unsigned int *)(&DAT_006bec30 + DAT_0069c998 * 0x24);
        break;
    case 2:
        LoadStringA(DAT_006f7348, 0x22f8, &DAT_006dace0, 0xff);
        f.vv = (int)&DAT_006dace0;
        strcpy(f.local_38, f.vv);
        f.local_3c = *(unsigned int *)(&DAT_006e8b30 + DAT_0069c998 * 0x24);
        break;
    case 3:
        LoadStringA(DAT_006f7348, 0x3aaa, &DAT_006dace0, 0xff);
        f.ff = (int)&DAT_006dace0;
        strcpy(f.local_38, f.ff);
        f.local_3c = *(unsigned int *)(&DAT_006be770 + DAT_0069c998 * 0x24);
        break;
    case 4:
        LoadStringA(DAT_006f7348, 0x277e, &DAT_006dace0, 0xff);
        f.ss = (int)&DAT_006dace0;
        strcpy(f.local_38, f.ss);
        f.local_3c = *(unsigned int *)(&DAT_006dfa50 + DAT_0069c998 * 0x24);
        break;
    }
    FUN_00405b30(f.local_38, 0x140, 0x118, 0, FUN_004f3110, FUN_004f36f0);
    DAT_006e8eec = 200;
    DAT_006be744 = 0x34;
    LoadStringA(DAT_006f7348, 0x12f0, &DAT_006dace0, 0xff);
    f.cc = (int)&DAT_006dace0;
    FUN_00405f00(0, f.cc, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    LoadStringA(DAT_006f7348, 0x1ef1, &DAT_006dace0, 0xff);
    f.cccc = (int)&DAT_006dace0;
    FUN_00405f00(0, f.cccc, 0, 0, 2, 99, 2, 0, 0x5000);
    FUN_00405f00(0, &DAT_0071b2e8, 0x119, 0x78, 2, 99, 0, 0, 8);
    FUN_00405f00(0, &DAT_0071b2ec, 0x105, 0x78, 2, 99, 0, 0, 0x10);
    FUN_0046f4f0(0xd7, 0x78, 0x104, 0x8c, 0, 3, &DAT_0071b2f0, 0);
    sprintf(f.local_38, &DAT_0071b2f4, f.local_3c);
    FUN_0046f4f0(0xd7, 0xa0, 0x104, 0xb4, 0, 6, f.local_38, 0);
    FUN_00406770(0);
}
