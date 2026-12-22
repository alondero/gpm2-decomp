// MATCH: exact
// Oracle function at virtual address 0x0045a3c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0068040c;
extern unsigned int DAT_006909e0;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069f16c;
extern unsigned char DAT_006b2250;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern int DAT_007176c8[];
extern unsigned char *PTR_s_Electrical_System_0071d330;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406770(unsigned char param_1);
int FUN_00407420(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00456dc0(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);
int FUN_0045a680(void);
int FUN_0045ad50(void);

void FUN_0045a3c0(void)
{
    struct {
        int cc;
        int ss;
        int ff;
        int scan;
        int second;
    } frame;

    frame.second = 0;
    FUN_00405b30((&PTR_s_Electrical_System_0071d330)[DAT_0069c99c], 0x140, 0x180, 0, FUN_0045a680,
        FUN_0045ad50);
    DAT_006be744 = DAT_006be744 - 8;
    LoadStringA(DAT_006f7348, 0x12f0, &DAT_006dace0, 0xff);
    frame.ff = (int)&DAT_006dace0;
    FUN_00405f00(0, frame.ff, 0, 0x156, 2, 0x6f, 1, 0, 0x100);
    LoadStringA(DAT_006f7348, 0x12f1, &DAT_006dace0, 0xff);
    frame.ss = (int)&DAT_006dace0;
    FUN_00405f00(0, frame.ss, 0, 0x156, 2, 99, 1, 0, 0x1000);
    LoadStringA(DAT_006f7348, 0x1ef3, &DAT_006dace0, 0xff);
    frame.cc = (int)&DAT_006dace0;
    FUN_00405f00(0, frame.cc, 0, 0x156, 2, 0x6c, 1, 0, 0x2000);
    DAT_006909e0 = FUN_00456dc0(DAT_0069c994, DAT_0069c998, DAT_0069c99c, 0, 2);
    for (frame.scan = 0; frame.scan < 0x10; frame.scan++) {
        if ((unsigned char)(&DAT_0069f16c)[DAT_0069c99c * 0x10 + DAT_0069c994 * 0xe78 + frame.scan] == DAT_006909e0) {
            break;
        }
    }
    DAT_006909e0 = frame.scan;
    for (; frame.second < 0x10; frame.second = frame.second + 1) {
        if ((*(int *)(&DAT_006b2250 + (DAT_0069c99c * 0x10 + frame.second) * 6) >= 0) &&
            ((&DAT_0069f16c)[((DAT_006dc7e0 * 0x39e) * 4 + frame.second) + DAT_0069c99c * 0x10] != '')) {
            FUN_00407420((&DAT_0069f16c)[((DAT_006dc7e0 * 0x39e) * 4 + frame.second) + DAT_0069c99c * 0x10],
                ((frame.second & 3) * 0x45 + 0xb6) - DAT_006e8eec,
                DAT_007176c8[frame.second >> 2] - DAT_006be744, 0x42, 0x44);
        }
        else {
        }
    }
    DAT_0068040c = FUN_00456dc0(DAT_0069c994, DAT_0069c998, DAT_0069c99c, 0, 2);
    FUN_00406770(0);
}
