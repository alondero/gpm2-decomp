// MATCH: exact
// Oracle function at virtual address 0x004a9d50.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_0066d110;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);
int FUN_004e7f30(char *param_1, unsigned int param_2, int param_3, unsigned char param_4, int param_5, int param_6);
int sprintf();

void FUN_004a9d50(void)
{
    struct {
        char *second_optional;
        char *first_optional;
        char *right_third;
        char *left_third;
        char *right_second;
        char *left_second;
        char *right_first;
        char *left_first;
        char *title_format;
        int y;
        char text[200];
    } frame;

    FUN_0040bd30(0x21);
    LoadStringA(DAT_006f7348, 0x1c84, &DAT_006dace0, 0xff);
    frame.title_format = &DAT_006dace0;
    sprintf(frame.text, frame.title_format, &DAT_0066d110);
    frame.y = 0x3e;
    DAT_006dd4f8 = 10;
    FUN_004e7f30(frame.text, 0x13e, frame.y + 2, 10, 9, 400);
    DAT_006dd4f8 = 0xe0;
    FUN_004e7f30(frame.text, 0x140, frame.y, 0xe0, 9, 400);
    DAT_006dd4f8 = 0xdc;
    frame.y = 0x8a;
    LoadStringA(DAT_006f7348, 0x1b99, &DAT_006dace0, 0xff);
    frame.left_first = &DAT_006dace0;
    FUN_004039a0(frame.left_first, 6, frame.y, 0);
    LoadStringA(DAT_006f7348, 0x1b99, &DAT_006dace0, 0xff);
    frame.right_first = &DAT_006dace0;
    FUN_004039a0(frame.right_first, 0x144, frame.y, 0);
    LoadStringA(DAT_006f7348, 0x1b9a, &DAT_006dace0, 0xff);
    frame.left_second = &DAT_006dace0;
    FUN_004039a0(frame.left_second, 0x8e, frame.y, 0);
    LoadStringA(DAT_006f7348, 0x1b9a, &DAT_006dace0, 0xff);
    frame.right_second = &DAT_006dace0;
    FUN_004039a0(frame.right_second, 0x1cb, frame.y, 0);
    LoadStringA(DAT_006f7348, 0x1b9b, &DAT_006dace0, 0xff);
    frame.left_third = &DAT_006dace0;
    FUN_004039a0(frame.left_third, 0xe4, frame.y, 0);
    LoadStringA(DAT_006f7348, 0x1b9b, &DAT_006dace0, 0xff);
    frame.right_third = &DAT_006dace0;
    FUN_004039a0(frame.right_third, 0x223, frame.y, 0);
    if ((unsigned char)DAT_0066dc37 == 5) {
        LoadStringA(DAT_006f7348, 0x1b9c, &DAT_006dace0, 0xff);
        frame.first_optional = &DAT_006dace0;
        FUN_004039a0(frame.first_optional, 0x124, frame.y, 0);
        LoadStringA(DAT_006f7348, 0x1b9c, &DAT_006dace0, 0xff);
        frame.second_optional = &DAT_006dace0;
        FUN_004039a0(frame.second_optional, 0x263, frame.y, 0);
    }
    if ((unsigned char)DAT_0066dc37 < 5) {
    }
}
