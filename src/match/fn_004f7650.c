// MATCH: exact
// Oracle function at virtual address 0x004f7650.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0057b2e6;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
extern char s_racepan_pcx_0071b388[];
int FUN_00407550(void);
unsigned int FUN_00411de0(LPCSTR param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6);
int FUN_004126e0(void);
int FUN_0044ead0(unsigned int param_1);
int FUN_004f7710(void);
unsigned int FUN_004f78a0(int param_1, unsigned int param_2, char *param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7);
int FUN_00532960(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_004f7650(void)
{
    struct {
        unsigned int text;
        unsigned int local_14;
        unsigned int local_10;
        unsigned int local_c;
        unsigned int local_8;
    } s;

    s.local_14 = 0x80000000;
    s.local_10 = 0x80000000;
    s.local_c = 0x13a;
    s.local_8 = 0xe2;
    LoadStringA(DAT_006f7348, 0x25f2, &DAT_006dace0, 0xff);
    s.text = (unsigned int)&DAT_006dace0;
    if (FUN_004f78a0(6, &s.local_14, s.text, 0x24, FUN_004f7710, FUN_00407550, 0) != 0) {
        FUN_00532960(0, 0, 0xc, 2, DAT_0057b2e6);
        FUN_00411de0(s_racepan_pcx_0071b388, 0, 0, 0x280, 0x1cc, 0x14);
        FUN_004126e0();
        FUN_0044ead0(0);
    }
}
