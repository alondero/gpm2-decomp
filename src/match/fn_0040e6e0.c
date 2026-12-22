// MATCH: exact
// Oracle function at virtual address 0x0040e6e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned short DAT_006b4754;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
extern char s_per_grp_pcx_0071597c[];
extern char s_td_pman_pcx_00715988[];
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004112e0(void);
int FUN_00411d80(char *param_1, int param_2);

void FUN_0040e6e0(void)
{
    struct {
        char *slot3;
        char *slot4;
        char *slot2;
        char *slot1;
        char *slot0;
    } s;

    FUN_00411d80(s_per_grp_pcx_0071597c, 0x34);
    FUN_00411d80(s_td_pman_pcx_00715988, 0x34);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x12c3, &DAT_006dace0, 0xff);
    s.slot0 = &DAT_006dace0;
    FUN_004039a0(s.slot0, 0x127, 0x113, 0);
    LoadStringA(DAT_006f7348, 0x12c4, &DAT_006dace0, 0xff);
    s.slot1 = &DAT_006dace0;
    FUN_004039a0(s.slot1, 0x127, 0x122, 0);
    LoadStringA(DAT_006f7348, 0x12c5, &DAT_006dace0, 0xff);
    s.slot2 = &DAT_006dace0;
    FUN_004039a0(s.slot2, 0x127, 0x131, 0);
    if (FUN_004112e0() != 0) {
        DAT_006dd4f8 = 0x8e;
    }
    else {
        DAT_006dd4f8 = 100;
    }
    if ((DAT_006b4754 & 8) != 0) {
        LoadStringA(DAT_006f7348, 0x23fb, &DAT_006dace0, 0xff);
        s.slot4 = &DAT_006dace0;
        FUN_004039a0(s.slot4, 0x127, 0x145, 0);
    }
    else {
        LoadStringA(DAT_006f7348, 0x23fc, &DAT_006dace0, 0xff);
        s.slot3 = &DAT_006dace0;
        FUN_004039a0(s.slot3, 0x127, 0x145, 0);
    }
}
