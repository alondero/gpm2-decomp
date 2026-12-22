// MATCH: exact
// Oracle function at virtual address 0x0041ec30.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "staff.h"
#include "team.h"

extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069dc50;
extern char DAT_0069e0f0;
extern char DAT_006aceb0;
extern char DAT_006b10e0;
extern char DAT_006b30e0;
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
        frame.name = &DAT_0069e0f0 + (unsigned int)teams[DAT_006dc7e0].name * 0x14;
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
            frame.rowtext = &DAT_006b10e0 + (char)designers[frame.row].id * 0x14;
            frame.name = &DAT_0069e0f0 +
                (unsigned int)teams[(char)designers[frame.row].team].name * 0x14;
            frame.value = (int)(char)designers[frame.row].ability;
            if (((unsigned int)teams[(char)designers[frame.row].team].control == 2) ||
                ((char)designers[frame.row].team == '\r')) {
                frame.name = frame.text;
            }
            break;
        case 5:
            frame.rowtext = &DAT_006aceb0 + (char)engineers[frame.row].id * 0x14;
            frame.name = &DAT_0069e0f0 +
                (unsigned int)teams[(char)engineers[frame.row].team].name * 0x14;
            frame.value = (int)(char)engineers[frame.row].ability;
            if (((unsigned int)teams[(char)engineers[frame.row].team].control == 2) ||
                ((char)engineers[frame.row].team == '\r')) {
                frame.name = frame.text;
            }
            break;
        case 6:
            frame.rowtext = &DAT_0069dc50 + (char)mechanics[frame.row].id * 0x14;
            frame.name = &DAT_0069e0f0 +
                (unsigned int)teams[(char)mechanics[frame.row].team].name * 0x14;
            frame.value = (int)(char)mechanics[frame.row].ability;
            if (((unsigned int)teams[(char)mechanics[frame.row].team].control == 2) ||
                ((char)mechanics[frame.row].team == '\r')) {
                frame.name = frame.text;
            }
            break;
        case 7:
            frame.rowtext = &DAT_006b30e0 + (char)commercial_managers[frame.row].id * 0x14;
            frame.name = &DAT_0069e0f0 +
                (unsigned int)teams[(char)commercial_managers[frame.row].team].name * 0x14;
            frame.value = (int)(char)commercial_managers[frame.row].ability;
            if (((unsigned int)teams[(char)commercial_managers[frame.row].team].control == 2) ||
                ((char)commercial_managers[frame.row].team == '\r')) {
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
