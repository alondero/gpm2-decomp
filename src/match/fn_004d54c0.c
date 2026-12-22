// MATCH: exact
// Oracle function at virtual address 0x004d54c0.

int FUN_004087b0(int);
int sprintf(char *, char *, ...);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
extern unsigned char DAT_006adb2a[];
extern unsigned char DAT_006adb40[];
extern unsigned char DAT_006adb46[];
extern unsigned char DAT_006adb42[];
extern unsigned char DAT_006adb4a[];
extern unsigned char DAT_006adb48[];
extern unsigned char DAT_006adb85[];

void FUN_004d54c0(int dialog, int index)
{
    struct frame {
        int control;
        char text[100];
    } f;

    f.control = GetDlgItem(dialog, 0x3e8);
    SendMessageA(f.control, 0xc, 0, FUN_004087b0(index));

    sprintf(f.text, "%d", DAT_006adb2a[index * 0xae]);
    f.control = GetDlgItem(dialog, 0x3e9);
    SendMessageA(f.control, 0xc, 0, (int)f.text);

    sprintf(f.text, "%d", *(unsigned short *)(DAT_006adb40 + index * 0xae));
    f.control = GetDlgItem(dialog, 0x3ef);
    SendMessageA(f.control, 0xc, 0, (int)f.text);

    sprintf(f.text, "%d", *(unsigned short *)(DAT_006adb46 + index * 0xae));
    f.control = GetDlgItem(dialog, 0x3f3);
    SendMessageA(f.control, 0xc, 0, (int)f.text);

    sprintf(f.text, "%d", *(unsigned short *)(DAT_006adb42 + index * 0xae));
    f.control = GetDlgItem(dialog, 0x3f4);
    SendMessageA(f.control, 0xc, 0, (int)f.text);

    sprintf(f.text, "%d", *(unsigned short *)(DAT_006adb4a + index * 0xae));
    f.control = GetDlgItem(dialog, 0x3f5);
    SendMessageA(f.control, 0xc, 0, (int)f.text);

    sprintf(f.text, "%d", *(unsigned short *)(DAT_006adb48 + index * 0xae));
    f.control = GetDlgItem(dialog, 0x3f6);
    SendMessageA(f.control, 0xc, 0, (int)f.text);

    sprintf(f.text, "%d", DAT_006adb85[index * 0xae]);
    f.control = GetDlgItem(dialog, 0x3ea);
    SendMessageA(f.control, 0xc, 0, (int)f.text);
}
