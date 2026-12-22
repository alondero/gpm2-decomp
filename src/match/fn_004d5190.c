// MATCH: exact
// Oracle function at virtual address 0x004d5190.

extern signed char DAT_006adb20[];
extern unsigned char DAT_006adb2a[];
extern unsigned char DAT_006adb40[];
extern unsigned char DAT_006adb46[];
extern unsigned char DAT_006adb42[];
extern unsigned char DAT_006adb4a[];
extern unsigned char DAT_006adb48[];
extern unsigned char DAT_006adb85[];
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
    if (DAT_006adb20[index * 0xae] < 0) {
        DAT_006b3940[f.length + (((int)(-(unsigned int)DAT_006adb20[index * 0xae]) - 1) * 20)] = 0;
    } else {
        DAT_006b1620[f.length + DAT_006adb20[index * 0xae] * 21] = 0;
    }

    f.control = GetDlgItem(dialog, 0x3e9);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    DAT_006adb2a[index * 0xae] = atoi(f.text);

    f.control = GetDlgItem(dialog, 0x3ef);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    *(short *)(DAT_006adb40 + index * 0xae) = atoi(f.text);

    f.control = GetDlgItem(dialog, 0x3f3);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    *(short *)(DAT_006adb46 + index * 0xae) = atoi(f.text);

    f.control = GetDlgItem(dialog, 0x3f4);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    *(short *)(DAT_006adb42 + index * 0xae) = atoi(f.text);

    f.control = GetDlgItem(dialog, 0x3f5);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    *(short *)(DAT_006adb4a + index * 0xae) = atoi(f.text);

    f.control = GetDlgItem(dialog, 0x3f6);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    *(short *)(DAT_006adb48 + index * 0xae) = atoi(f.text);

    f.control = GetDlgItem(dialog, 0x3ea);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    DAT_006adb85[index * 0xae] = atoi(f.text);
}
