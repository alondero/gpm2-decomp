// MATCH: exact
// Oracle function at virtual address 0x00456290.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0068040c;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069f16c;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006e5738;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f734c;
extern unsigned int DAT_00715088;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00456930(void);
int FUN_004569e0(void);
unsigned int FUN_00456dc0(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);

void FUN_00456290(int param_1)
{
    struct {
        int cccc;
        int cc;
        int ss;
        int ff;
        int row;
        int keys[16];
    } frame;

    frame.row = 0;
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
    DAT_0069c99c = param_1;
    LoadStringA(DAT_006f7348, 0x1a0e, &DAT_006dace0, 0xff);
    frame.ff = (int)&DAT_006dace0;
    FUN_00405b30(frame.ff, 0x140, 0x180, 0, FUN_00456930, FUN_004569e0);
    DAT_006be744 = DAT_006be744 - 8;
    LoadStringA(DAT_006f7348, 0x12f0, &DAT_006dace0, 0xff);
    frame.ss = (int)&DAT_006dace0;
    FUN_00405f00(0, frame.ss, 0, 0x156, 2, 0x6f, 1, 0, 0x100);
    LoadStringA(DAT_006f7348, 0x12f1, &DAT_006dace0, 0xff);
    frame.cc = (int)&DAT_006dace0;
    FUN_00405f00(0, frame.cc, 0, 0x156, 2, 99, 1, 0, 0x1000);
    LoadStringA(DAT_006f7348, 0x1a0f, &DAT_006dace0, 0xff);
    frame.cccc = (int)&DAT_006dace0;
    FUN_00405f00(0, frame.cccc, 0, 0x156, 2, 0x73, 1, 0, 0x2000);
    for (; frame.row < 0x10; frame.row = frame.row + 1) {
        if ((&DAT_0069f16c)[DAT_006dc7e0 * 0xe78 + frame.row + DAT_0069c99c * 0x10] != 16) {
            FUN_00406630((&DAT_0069f16c)[DAT_006dc7e0 * 0xe78 + frame.row + DAT_0069c99c * 0x10], 0x12,
                frame.row * 0x12 + 0x32, DAT_006f734c - 0x24, 0x12);
            *(unsigned int *)(&DAT_006e5738 + (DAT_00715088 - 1) * 0x40) = frame.keys[frame.row];
        }
    }
    DAT_0068040c = FUN_00456dc0(DAT_0069c994, DAT_0069c998, DAT_0069c99c, 0, 2);
    FUN_00406770(0);
}
