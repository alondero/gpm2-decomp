// MATCH: exact
// Oracle function at virtual address 0x00452f10.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069e890;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a6;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern unsigned int DAT_006e8b04;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern char s________0071766c[];
extern char s_________00717664[];
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int sprintf();
int strcpy();

void FUN_00452f10(unsigned int param_1, int param_2)
{
    struct {
        int vv;
        int ff;
        int selected;
        int row_y;
        char text[200];
        int row;
    } frame;

    frame.row_y = param_1 * 0x12 + 0x32;
    if (param_2 != 0) {
        FUN_00409ad0(DAT_006e8eec + 0x14, frame.row_y * 1 + DAT_006be744, 100, 0x10, 0x700);
    }
    if (param_1 == DAT_006e8b04) {
        DAT_006dd4f8 = -0x24;
    }
    else {
        DAT_006dd4f8 = 11;
    }
    frame.selected = -1;
    FUN_00406de0(&DAT_0069e890 + param_1 * 0x14, 0x14, param_1 * 0x12 + 0x32, 0, DAT_006dd4f8);
    if ((unsigned char)(&DAT_0069eb35)[DAT_006dc7e0 * 0xe78] == param_1) {
        frame.selected = (int)DAT_006dc7e0;
    }
    else {
        for (frame.row = 0; frame.row < 0xd; frame.row = frame.row + 1) {
            if (((unsigned char)(&DAT_0069eb35)[frame.row * 0xe78] == param_1) &&
                ((&DAT_0069eb3b)[frame.row * 0xe78] != 2)) {
                frame.selected = frame.row;
                break;
            }
        }
    }
    if (frame.selected == -1) {
        FUN_00406de0(s_________00717664, 0x87, param_1 * 0x12 + 0x32, 0, DAT_006dd4f8);
    }
    else {
        FUN_00406de0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[frame.selected * 0xe78] * 0x14, 0x87,
            param_1 * 0x12 + 0x32, 0, DAT_006dd4f8);
    }
    if (frame.selected == -1) {
        strcpy(frame.text, s________0071766c);
    }
    else {
        if ((&DAT_0069eb3b)[frame.selected * 0xe78] != 2) {
            LoadStringA(DAT_006f7348, 0x17a4, &DAT_006dace0, 0xff);
            frame.ff = (int)&DAT_006dace0;
            sprintf(frame.text, frame.ff, (unsigned char)(&DAT_0069f2a6)[frame.selected * 0xe78] + 1);
        }
        else {
            LoadStringA(DAT_006f7348, 0x17a5, &DAT_006dace0, 0xff);
            frame.vv = (int)&DAT_006dace0;
            strcpy(frame.text, frame.vv);
        }
    }
    FUN_00406de0(frame.text, 0xf5, param_1 * 0x12 + 0x32, 0, DAT_006dd4f8);
    if (param_2 != 0) {
        FUN_0044d6a0(DAT_006e8eec + 0x14, frame.row_y * 1 + DAT_006be744, 0x11d, 0x10);
    }
}
