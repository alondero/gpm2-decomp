// MATCH: exact
// Oracle function at virtual address 0x004d59a0.

extern int scratch_buffer;
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
int atoi(char *);

void FUN_004d59a0(int dialog, int index)
{
    struct frame {
        int base;
        int control;
        int length;
        char text[100];
        int list;
    } f;

    f.base = scratch_buffer;
    f.control = GetDlgItem(dialog, 0x3e8);
    f.length = SendMessageA(f.control, 0xc4, 0, f.base + index * 0x94);
    *(char *)(f.base + index * 0x94 + f.length) = 0;
    f.list = GetDlgItem(dialog, 0x3fe);
    *(short *)(f.base + index * 0x94 + 0x14) = SendMessageA(f.list, 0x188, 0, 0);

    f.control = GetDlgItem(dialog, 0x3f7);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    *(short *)(f.base + index * 0x94 + 0x18) = atoi(f.text);

    f.control = GetDlgItem(dialog, 0x3f8);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    *(short *)(f.base + index * 0x94 + 0x1a) = atoi(f.text);

    f.control = GetDlgItem(dialog, 0x3f9);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
    *(short *)(f.base + index * 0x94 + 0x1c) = atoi(f.text);

    f.control = GetDlgItem(dialog, 0x3f3);
    f.length = SendMessageA(f.control, 0xc4, 0, f.base + index * 0x94 + 0x1e);
    *(char *)(f.base + index * 0x94 + f.length + 0x1e) = 0;

    f.control = GetDlgItem(dialog, 0x3f4);
    f.length = SendMessageA(f.control, 0xc4, 0, f.base + index * 0x94 + 0x32);
    *(char *)(f.base + index * 0x94 + f.length + 0x32) = 0;

    f.control = GetDlgItem(dialog, 0x3f5);
    f.length = SendMessageA(f.control, 0xc4, 0, f.base + index * 0x94 + 0x46);
    *(char *)(f.base + index * 0x94 + f.length + 0x46) = 0;

    f.control = GetDlgItem(dialog, 0x3f6);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;

    f.control = GetDlgItem(dialog, 0x3ff);
    f.length = SendMessageA(f.control, 0xc4, 0, (int)f.text);
    f.text[f.length] = 0;
}
