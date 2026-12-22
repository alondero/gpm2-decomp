// MATCH: exact
// Oracle function at virtual address 0x00452980.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0068040c;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e5728;
extern unsigned char DAT_006e5738;
extern unsigned int DAT_006e5768;
extern unsigned int DAT_006e8b04;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f734c;
extern unsigned int DAT_00715088;
extern unsigned int _DAT_006e5730;
extern unsigned int _DAT_006e5770;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00452ae0(void);
int FUN_00452b70(void);

void FUN_00452980(void)
{
    int jj;

    int mm;
    unsigned int pp [16];

    mm = 0;
    pp[0] = 0x31;
    pp[1] = 0x32;
    pp[2] = 0x33;
    pp[3] = 0x34;
    pp[4] = 0x35;
    pp[5] = 0x36;
    pp[6] = 0x37;
    pp[7] = 0x38;
    pp[8] = 0x71;
    pp[9] = 0x77;
    pp[10] = 0x65;
    pp[0xb] = 0x72;
    pp[0xc] = 0x74;
    pp[0xd] = 0x79;
    pp[0xe] = 0x75;
    pp[0xf] = 0x69;
    DAT_0068040c = DAT_006e8b04;
    LoadStringA(DAT_006f7348, 0x17a2, &DAT_006dace0, 0xff);
    jj = (int)&DAT_006dace0;
    FUN_00405b30(jj, 0x140, 0x180, 0, (void *)FUN_00452ae0, (void *)FUN_00452b70);
    FUN_00405c90(2);
    DAT_006e5768 = DAT_006e5768 + 2;
    _DAT_006e5770 = _DAT_006e5770 + 2;
    DAT_006e5728 = DAT_006e5728 + 2;
    _DAT_006e5730 = _DAT_006e5730 + 2;
    for (mm = 0; mm < 0x10; mm = mm + 1) {
        FUN_00406630(mm, 0x12, mm * 0x12 + 0x32, DAT_006f734c - 0x24, 0x10);
        *(unsigned int *)(&DAT_006e5738 + (DAT_00715088 - 1) * 0x40) = pp[mm];
    }
    FUN_00406770(0);
}
