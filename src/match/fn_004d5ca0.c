// MATCH: exact
// Oracle function at virtual address 0x004d5ca0.

extern int scratch_buffer;
int sprintf(char *, char *, ...);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

void FUN_004d5ca0(int dialog, int index)
{
    struct frame {
        int base;
        int control;
        char text[100];
        int list;
    } f;

    f.base = scratch_buffer;
    f.list = GetDlgItem(dialog, 0x3fe);
    SendMessageA(f.list, 0x186, *(short *)(f.base + index * 0x94 + 0x14), 0);

    f.control = GetDlgItem(dialog, 0x3e8);
    SendMessageA(f.control, 0xc, 0, f.base + index * 0x94);

    sprintf(f.text, "%d", *(short *)(f.base + index * 0x94 + 0x18));
    f.control = GetDlgItem(dialog, 0x3f7);
    SendMessageA(f.control, 0xc, 0, (int)f.text);

    sprintf(f.text, "%d", *(short *)(f.base + index * 0x94 + 0x1a));
    f.control = GetDlgItem(dialog, 0x3f8);
    SendMessageA(f.control, 0xc, 0, (int)f.text);

    sprintf(f.text, "%d", *(short *)(f.base + index * 0x94 + 0x1c));
    f.control = GetDlgItem(dialog, 0x3f9);
    SendMessageA(f.control, 0xc, 0, (int)f.text);

    f.control = GetDlgItem(dialog, 0x3f3);
    SendMessageA(f.control, 0xc, 0, f.base + index * 0x94 + 0x1e);

    f.control = GetDlgItem(dialog, 0x3f4);
    SendMessageA(f.control, 0xc, 0, f.base + index * 0x94 + 0x32);

    f.control = GetDlgItem(dialog, 0x3f5);
    SendMessageA(f.control, 0xc, 0, f.base + index * 0x94 + 0x46);

    f.control = GetDlgItem(dialog, 0x3f6);
    SendMessageA(f.control, 0xc, 0, (int)f.text);

    f.control = GetDlgItem(dialog, 0x3ff);
    SendMessageA(f.control, 0xc, 0, (int)f.text);
}
