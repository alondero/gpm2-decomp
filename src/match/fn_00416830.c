// MATCH: exact
// Oracle function at virtual address 0x00416830.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006b756c;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8b04;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00713cf0;
extern unsigned int DAT_006f734c;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_004066f0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00416930(void);
int FUN_00416ce0(void);

void FUN_00416830(void)
{
    struct {
        int pp;
        int local_10;
        int local_c;
        int dead;
    } s;

    s.local_c = 0;
    s.local_10 = 0;
    s.dead = DAT_00713cf0;
    DAT_006b756c = (unsigned char)DAT_006e8b04;
    LoadStringA(DAT_006f7348, 0x1914, &DAT_006dace0, 0xff);
    s.pp = (int)&DAT_006dace0;
    FUN_00405b30(s.pp, 0, 0, 1, FUN_00416930, FUN_00416ce0);
    FUN_00405c90(2);
    for (; s.local_c < 0xd; s.local_c = s.local_c + 1) {
        if ((&DAT_0069eb3b)[s.local_c * 0xe78] != 2) {
            FUN_004066f0(s.local_c, DAT_006e8eec + 0x10, s.local_10 * 0x10 + 0x60,
                DAT_006f734c + DAT_006e8eec - 0x10, s.local_10 * 0x10 + 0x71);
            s.local_10 = s.local_10 + 1;
        }
    }
    FUN_00406770(0);
}
