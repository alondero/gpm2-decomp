// MATCH: exact
// Oracle function at virtual address 0x004d5190.

#include "driver.h"

extern unsigned char DAT_006b3940[];
extern unsigned char DAT_006b1620[];
int FUN_004087b0(int);
int atoi(char *);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

void FUN_004d5190(int dialog, int index)
{
    struct frame {
        int control;
        int length;
        char text[100];
    } f;
    f.control = GetDlgItem(dialog, 0x3e8);
    f.length = SendMessageA(f.control, 0xc4, 0, FUN_004087b0(index));
    if ((char)drivers[index].id < 0) {
        DAT_006b3940[f.length + (((int)(-(unsigned int)(char)drivers[index].id) - 1) * 20)] = 0;
    } else {
        DAT_006b1620[f.length + (char)drivers[index].id * 21] = 0;
    }

    f.control = GetDlgItem(dialog, 0x3e9);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    drivers[index].age = atoi(f.text);

    f.control = GetDlgItem(dialog, 0x3ef);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    drivers[index].races = atoi(f.text);

    f.control = GetDlgItem(dialog, 0x3f3);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    drivers[index].poles = atoi(f.text);

    f.control = GetDlgItem(dialog, 0x3f4);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    drivers[index].wins = atoi(f.text);

    f.control = GetDlgItem(dialog, 0x3f5);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    drivers[index].points_finishes = atoi(f.text);

    f.control = GetDlgItem(dialog, 0x3f6);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    drivers[index].fastest_laps = atoi(f.text);

    f.control = GetDlgItem(dialog, 0x3ea);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    drivers[index].field_65 = atoi(f.text);
}
