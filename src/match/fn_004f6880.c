// MATCH: exact
// Oracle function at virtual address 0x004f6880.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0057b2e6;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
extern char s_racepan2_pcx_0071b358[];
extern char s_racepan2_pcx_0071b368[];
int FUN_00407550(void);
unsigned int FUN_00411de0(LPCSTR param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6);
int FUN_004126e0(void);
int FUN_0044ead0(unsigned int param_1);
int FUN_004a1450(void);
int FUN_004a1880(void);
int FUN_004f69f0(void);
int FUN_004f6ac0(void);
int FUN_004f6ce0(void);
unsigned int FUN_004f78a0(int param_1, unsigned int param_2, char *param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7);
int FUN_00532960(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_004f6880(void)
{
    struct {
        int cache_second;
        int cache_first;
        int first[4];
        int second[4];
    } f;

    f.first[0] = 0x80000000;
    f.first[1] = 0x80000000;
    f.first[2] = 0x13a;
    f.first[3] = 0xe2;
    f.second[0] = 0x80000000;
    f.second[1] = 0x80000000;
    f.second[2] = 0x13a;
    f.second[3] = 0xe2;
    LoadStringA(DAT_006f7348, 0x25ef, &DAT_006dace0, 0xff);
    f.cache_first = (int)&DAT_006dace0;
    if (FUN_004f78a0(3, f.first, f.cache_first, 0x24, FUN_004f69f0, FUN_00407550, 0) != 0) {
        FUN_00532960(0, 0, 0xc, 1, DAT_0057b2e6);
        FUN_00411de0(s_racepan2_pcx_0071b358, 0, 0, 0x280, 0x1cc, 0x14);
        FUN_004a1880();
        FUN_004126e0();
        FUN_0044ead0(0);
    }
    LoadStringA(DAT_006f7348, 0x25f0, &DAT_006dace0, 0xff);
    f.cache_second = (int)&DAT_006dace0;
    if (FUN_004f78a0(7, f.second, f.cache_second, 0x24, FUN_004f6ac0, FUN_00407550, 0) != 0) {
        FUN_00532960(0, 0, 0xc, 5, DAT_0057b2e6);
        FUN_00411de0(s_racepan2_pcx_0071b368, 0, 0, 0x280, 0x1cc, 0x14);
        FUN_004a1450();
        FUN_004f6ce0();
        FUN_004126e0();
        FUN_0044ead0(0);
    }
}
