// MATCH: exact
// Oracle function at virtual address 0x00445730.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8ed0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00713cf0;
extern unsigned int DAT_0071508c;
extern unsigned char DAT_007172c4;
extern unsigned char DAT_007172c8;
extern unsigned char DAT_007172cc;
extern char s_abort_edy_007172b8[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_004066f0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00445980(void);
int FUN_00445e60(void);
int FUN_00450010(int param_1);

void FUN_00445730(void)
{
    struct {
        char *title_format;
        int loop;
        int top;
        int saved_type;
        int saved_control;
        int right;
        unsigned char *out;
    } frame;

    frame.loop = 0;
    frame.top = 0x7d;
    frame.right = frame.top + 0xd2;
    frame.out = (unsigned char *)DAT_00713cf0;
    DAT_0069c994 = 0;
    DAT_0069c998 = 0xffffffff;
    DAT_0069c99c = 0xffffffff;
    for (; frame.loop < 0x4e; frame.loop = frame.loop + 1) {
        *frame.out = (unsigned char)(&DAT_006adb21)[frame.loop * 0xae];
        frame.out = frame.out + 1;
        *frame.out = (unsigned char)(&DAT_006adb22)[frame.loop * 0xae];
        frame.out = frame.out + 1;
    }
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_abort_edy_007172b8, DAT_006dc704, 0x3de0);
    LoadStringA(DAT_006f7348, 0x1249, &DAT_006dace0, 0xff);
    frame.title_format = &DAT_006dace0;
    FUN_00405b30(frame.title_format, 0x260, 0x168, 0, FUN_00445980, FUN_00445e60);
    DAT_006e8eec = 0xf;
    DAT_006be744 = 0x22;
    DAT_0071508c = DAT_0071508c | 0x20;
    frame.saved_control = DAT_006e8eec;
    frame.saved_type = DAT_006be744;
    DAT_006be744 = 0;
    DAT_006e8eec = DAT_006be744;
    FUN_00405f00(0, &DAT_007172c4, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    FUN_00405f00(0, &DAT_007172c8, 500, 0x199, 2, 0x401b, 1, 3, 0);
    FUN_00405f00(0, &DAT_007172cc, 0x1ae, 0x199, 2, 0x61, 1, 5, 0);
    DAT_006e8eec = frame.saved_control;
    DAT_006be744 = frame.saved_type;
    DAT_0069c998 = 0;
    DAT_0069c99c = 0;
    FUN_004066f0(1, 0xbe, frame.top, 0x145, frame.right);
    FUN_004066f0(2, 0x14a, frame.top, 0x1d1, frame.right);
    FUN_004066f0(3, 0x1d6, frame.top, 0x24a, frame.right);
    FUN_00450010(2);
    FUN_00406770(0);
}
