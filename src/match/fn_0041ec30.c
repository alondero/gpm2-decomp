// MATCH: exact
// Oracle function at virtual address 0x0041ec30.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069d240;
extern char DAT_0069d241;
extern char DAT_0069d250;
extern char DAT_0069dc50;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_0069eb3b;
extern char DAT_006ac4e0;
extern char DAT_006ac4e1;
extern char DAT_006ac4f0;
extern char DAT_006aceb0;
extern char DAT_006ad150;
extern char DAT_006ad151;
extern char DAT_006ad160;
extern char DAT_006b10e0;
extern char DAT_006b30e0;
extern char DAT_006b3d30;
extern char DAT_006b3d31;
extern char DAT_006b3d40;
extern int DAT_006be744;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006e8eec;
extern char DAT_006e9328;
extern int DAT_006f7348;
extern int DAT_006f734c;
extern char DAT_00715dfc;
extern unsigned char *PTR_s_Fair_0071cd30;
extern unsigned char *PTR_s_xxxxxxxxxx_007160f0;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_0041d4d0(int param_1, unsigned int param_2);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int strcpy();

void FUN_0041ec30(int param_1, int param_2)
{
    struct {
        int cache;
        int rowtext;
        int row;
        char text[52];
        int value;
        int y;
        int name;
        int color;
        int x;
        int dead8;
        int y2;
    } frame;

    frame.y = 0x49;
    frame.y2 = 0x99;
    frame.x = 0xe6;
    LoadStringA(DAT_006f7348, 0x25e4, &DAT_006dace0, 0xff);
    frame.cache = (int)&DAT_006dace0;
    strcpy(frame.text, (char *)frame.cache);
    frame.y = frame.y + (param_1 << 4);
    if ((param_1 == -1) && (DAT_0069c994 == 0)) {
        LoadStringA(DAT_006f7348, 0x1942, &DAT_006dace0, 0xff);
        frame.rowtext = (int)&DAT_006dace0;
        frame.name = &DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14;
        frame.value = -1;
        if (DAT_0069c998 == -1) {
            frame.color = 0xdc;
        }
        else {
            frame.color = 0xb;
        }
    }
    else {
        if (DAT_0069c994 == 0) {
            frame.dead8 = 0xf;
        }
        else {
            param_1 = param_1 + 0x10;
            frame.dead8 = 0x20;
        }
        frame.row = param_1;
        if (DAT_0069c998 + DAT_0069c994 == frame.row) {
            frame.color = 0xdc;
        }
        else {
            if (FUN_0041d4d0((int)DAT_006e9328, frame.row) != 0xe) {
                frame.color = 100;
            }
            else {
                frame.color = 0xb;
            }
        }
        switch(DAT_006e9328) {
        case 4:
            frame.rowtext = &DAT_006b10e0 + (char)(&DAT_006b3d30)[frame.row * 0x4c] * 0x14;
            frame.name = &DAT_0069e0f0 +
                (unsigned int)(unsigned char)(&DAT_0069eb30)[(char)(&DAT_006b3d31)[frame.row * 0x4c] * 0xe78] * 0x14;
            frame.value = (int)(char)(&DAT_006b3d40)[frame.row * 0x4c];
            if (((unsigned int)(unsigned char)(&DAT_0069eb3b)[(char)(&DAT_006b3d31)[frame.row * 0x4c] * 0xe78] == 2) ||
                ((&DAT_006b3d31)[frame.row * 0x4c] == '\r')) {
                frame.name = frame.text;
            }
            break;
        case 5:
            frame.rowtext = &DAT_006aceb0 + (char)(&DAT_006ac4e0)[frame.row * 0x4c] * 0x14;
            frame.name = &DAT_0069e0f0 +
                (unsigned int)(unsigned char)(&DAT_0069eb30)[(char)(&DAT_006ac4e1)[frame.row * 0x4c] * 0xe78] * 0x14;
            frame.value = (int)(char)(&DAT_006ac4f0)[frame.row * 0x4c];
            if (((unsigned int)(unsigned char)(&DAT_0069eb3b)[(char)(&DAT_006ac4e1)[frame.row * 0x4c] * 0xe78] == 2) ||
                ((&DAT_006ac4e1)[frame.row * 0x4c] == '\r')) {
                frame.name = frame.text;
            }
            break;
        case 6:
            frame.rowtext = &DAT_0069dc50 + (char)(&DAT_006ad150)[frame.row * 0x4c] * 0x14;
            frame.name = &DAT_0069e0f0 +
                (unsigned int)(unsigned char)(&DAT_0069eb30)[(char)(&DAT_006ad151)[frame.row * 0x4c] * 0xe78] * 0x14;
            frame.value = (int)(char)(&DAT_006ad160)[frame.row * 0x4c];
            if (((unsigned int)(unsigned char)(&DAT_0069eb3b)[(char)(&DAT_006ad151)[frame.row * 0x4c] * 0xe78] == 2) ||
                ((&DAT_006ad151)[frame.row * 0x4c] == '\r')) {
                frame.name = frame.text;
            }
            break;
        case 7:
            frame.rowtext = &DAT_006b30e0 + (char)(&DAT_0069d240)[frame.row * 0x4e] * 0x14;
            frame.name = &DAT_0069e0f0 +
                (unsigned int)(unsigned char)(&DAT_0069eb30)[(char)(&DAT_0069d241)[frame.row * 0x4e] * 0xe78] * 0x14;
            frame.value = (int)(char)(&DAT_0069d250)[frame.row * 0x4e];
            if (((unsigned int)(unsigned char)(&DAT_0069eb3b)[(char)(&DAT_0069d241)[frame.row * 0x4e] * 0xe78] == 2) ||
                ((&DAT_0069d241)[frame.row * 0x4e] == '\r')) {
                frame.name = frame.text;
            }
            break;
        }
    }
    FUN_00406de0(frame.rowtext, 0x14, frame.y, 0, frame.color);
    FUN_00406de0(frame.name, frame.y2, frame.y, 0, frame.color);
    if (frame.value < 0) {
        FUN_00406de0(&DAT_00715dfc, frame.x, frame.y, 0, frame.color);
    }
    else if (frame.color == 0xdc) {
        FUN_00406de0((&PTR_s_xxxxxxxxxx_007160f0)[frame.value], frame.x, frame.y, 0, frame.color);
    }
    else {
        FUN_00406de0((&PTR_s_Fair_0071cd30)[frame.value], frame.x, frame.y, 0, frame.color);
    }
    if (param_2 != 0) {
        FUN_0044d6a0(DAT_006e8eec, frame.y + DAT_006be744, DAT_006f734c, 0x10);
    }
}
