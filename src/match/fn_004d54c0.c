// MATCH: exact
// Oracle function at virtual address 0x004d54c0.

#include "driver.h"

int FUN_004087b0(int);
int sprintf(char *, char *, ...);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

void FUN_004d54c0(int dialog, int index)
{
    struct frame {
        int control;
        char text[100];
    } f;

    f.control = GetDlgItem(dialog, 0x3e8);
    SendMessageA(f.control, 0xc, 0, FUN_004087b0(index));

    sprintf(f.text, "%d", drivers[index].age);
    f.control = GetDlgItem(dialog, 0x3e9);
    SendMessageA(f.control, 0xc, 0, (int)f.text);

    sprintf(f.text, "%d", drivers[index].races);
    f.control = GetDlgItem(dialog, 0x3ef);
    SendMessageA(f.control, 0xc, 0, (int)f.text);

    sprintf(f.text, "%d", drivers[index].poles);
    f.control = GetDlgItem(dialog, 0x3f3);
    SendMessageA(f.control, 0xc, 0, (int)f.text);

    sprintf(f.text, "%d", drivers[index].wins);
    f.control = GetDlgItem(dialog, 0x3f4);
    SendMessageA(f.control, 0xc, 0, (int)f.text);

    sprintf(f.text, "%d", drivers[index].points_finishes);
    f.control = GetDlgItem(dialog, 0x3f5);
    SendMessageA(f.control, 0xc, 0, (int)f.text);

    sprintf(f.text, "%d", drivers[index].fastest_laps);
    f.control = GetDlgItem(dialog, 0x3f6);
    SendMessageA(f.control, 0xc, 0, (int)f.text);

    sprintf(f.text, "%d", drivers[index].field_65);
    f.control = GetDlgItem(dialog, 0x3ea);
    SendMessageA(f.control, 0xc, 0, (int)f.text);
}
