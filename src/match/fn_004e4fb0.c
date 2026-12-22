// MATCH: exact
// Oracle function at virtual address 0x004e4fb0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_005be7c0;
extern short DAT_005beb80;
extern short DAT_00645d02;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char s_Grand_Prix_Manager_2_00715030[];
extern char s_records_dat_0071abb0[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);
int FUN_00465570(unsigned int param_1);

void FUN_004e4fb0(void)
{
    struct {
        int ss;
        int ff;
        int vv;
        int local_34;
        int local_30;
        int iVar1;
        short *local_28;
        int local_24[8];
    } s;

    s.local_24[0] = 0x28;
    s.local_24[1] = 0x50;
    s.local_24[2] = 0xbe;
    s.local_24[3] = 0x136;
    s.local_24[4] = 0x17c;
    s.local_24[5] = 0x1c2;
    s.local_24[6] = 0x208;
    FUN_0040bd30(0x69);
    if (DAT_00645d02 != 0) {
        FUN_00465570(s_Grand_Prix_Manager_2_00715030);
    }
    s.local_24[7] = 0x50;
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x3b7c, &DAT_006dace0, 0xff);
    s.vv = (int)&DAT_006dace0;
    s.iVar1 = FUN_004039a0(s.vv, s.local_24[0], s.local_24[7], 4);
    LoadStringA(DAT_006f7348, 0x3b7b, &DAT_006dace0, 0xff);
    s.ff = (int)&DAT_006dace0;
    FUN_004039a0(s.ff, s.iVar1 + 4, s.local_24[7], 6);
    s.local_24[7] = s.local_24[7] + 0x17;
    DAT_006dd4f8 = 0xdc;
    for (s.local_30 = 0; s.local_30 < 7; s.local_30 = s.local_30 + 1) {
        LoadStringA(DAT_006f7348, s.local_30 + 0x3b74, &DAT_006dace0, 0xff);
        s.ss = (int)&DAT_006dace0;
        FUN_004039a0(s.ss, s.local_24[s.local_30], s.local_24[7], 0);
    }
    s.local_28 = &DAT_005be7c0;
    DAT_006dd4f8 = 0xb;
    FUN_00403340(s_records_dat_0071abb0, &DAT_005be7c0, 0x3c2);
    s.local_34 = (int)DAT_005beb80;
    if (0xf < s.local_34) {
        s.local_34 = 0xf;
    }
    for (s.local_30 = 0; s.local_30 < s.local_34 + 0; s.local_30 = s.local_30 + 1) {
        s.local_24[7] = s.local_24[7] + 0x11;
        FUN_004037b0((int)*s.local_28, s.local_24[0], s.local_24[7], 0);
        FUN_004039a0(s.local_28 + 1, s.local_24[1], s.local_24[7], 0);
        FUN_004039a0(s.local_28 + 0xb, s.local_24[2], s.local_24[7], 0);
        FUN_004037b0(s.local_28[0x15] + 1, s.local_24[3], s.local_24[7], 0);
        FUN_004037b0((int)s.local_28[0x16], s.local_24[4], s.local_24[7], 0);
        FUN_004037b0((int)s.local_28[0x17], s.local_24[5], s.local_24[7], 0);
        FUN_004039a0(s.local_28 + 0x18, s.local_24[6], s.local_24[7], 0);
        s.local_28 = s.local_28 + 0x1e;
    }
}
