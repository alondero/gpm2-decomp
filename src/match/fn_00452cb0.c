// MATCH: exact
// Oracle function at virtual address 0x00452cb0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e5728;
extern unsigned char DAT_006e5738;
extern unsigned int DAT_006e5768;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f734c;
extern unsigned int DAT_00715088;
extern unsigned int _DAT_006e5730;
extern unsigned int _DAT_006e5770;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00452e80(void);
int FUN_00453250(void);

void FUN_00452cb0(void)
{
    struct {
        char *thirdtext;
        char *secondtext;
        char *firsttext;
        int loop;
        int keys[16];
    } frame;

    frame.loop = 0;
    frame.keys[0] = 0x31;
    frame.keys[1] = 0x32;
    frame.keys[2] = 0x33;
    frame.keys[3] = 0x34;
    frame.keys[4] = 0x35;
    frame.keys[5] = 0x36;
    frame.keys[6] = 0x37;
    frame.keys[7] = 0x38;
    frame.keys[8] = 0x71;
    frame.keys[9] = 0x77;
    frame.keys[10] = 0x65;
    frame.keys[0xb] = 0x72;
    frame.keys[0xc] = 0x74;
    frame.keys[0xd] = 0x79;
    frame.keys[0xe] = 0x75;
    frame.keys[0xf] = 0x69;
    LoadStringA(DAT_006f7348, 0x221f, &DAT_006dace0, 0xff);
    frame.firsttext = &DAT_006dace0;
    FUN_00405b30(frame.firsttext, 0x140, 0x180, 0, FUN_00452e80, FUN_00453250);
    LoadStringA(DAT_006f7348, 0x12f0, &DAT_006dace0, 0xff);
    frame.secondtext = &DAT_006dace0;
    FUN_00405f00(0, frame.secondtext, 0x50, 0x1a9, 2, 0x6f, 1, 0, 0x4100);
    LoadStringA(DAT_006f7348, 0x1ef1, &DAT_006dace0, 0xff);
    frame.thirdtext = &DAT_006dace0;
    FUN_00405f00(0, frame.thirdtext, 0x9a, 0x1a9, 4, 100, 7, 0, 0x5000);
    DAT_006e5768 = DAT_006e5768 + 2;
    _DAT_006e5770 = _DAT_006e5770 + 2;
    DAT_006e5728 = DAT_006e5728 + 2;
    _DAT_006e5730 = _DAT_006e5730 + 2;
    for (; frame.loop < 0x10; frame.loop = frame.loop + 1) {
        FUN_00406630(frame.loop, 0x12, frame.loop * 0x12 + 0x32, DAT_006f734c - 0x24, 0x10);
        *(unsigned int *)(&DAT_006e5738 + (DAT_00715088 - 1) * 0x40) = frame.keys[frame.loop];
    }
    FUN_00406770(0);
}
