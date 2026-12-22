// MATCH: exact
// Oracle function at virtual address 0x0050a1d0.

extern int DAT_00541e70;
extern int DAT_00541e74;
extern int DAT_00541e78;
extern int DAT_00541e7c;
extern unsigned char DAT_0054e8d0[];
extern int DAT_0057b300;
extern int DAT_006e932c;
void FUN_00503930(int dialog, int parent);
void FUN_00509970();
int strlen(char *text);
__declspec(dllimport) int __stdcall SetWindowTextA(int window, int text);
__declspec(dllimport) int __stdcall ShowWindow(int window, int mode);
__declspec(dllimport) int __stdcall EndDialog(int dialog, int result);
__declspec(dllimport) int __stdcall BeginPaint(int window, int *paint);
__declspec(dllimport) int __stdcall GetClientRect(int window, int *rect);
__declspec(dllimport) int __stdcall SetTextColor(int dc, int color);
__declspec(dllimport) int __stdcall DrawTextA(int dc, char *text, int length, int *rect, int format);
__declspec(dllimport) int __stdcall EndPaint(int window, int *paint);

int __stdcall FUN_0050a1d0(int dialog, unsigned int message, int wparam, int lparam)
{
    struct frame {
        int hdc;
        int paint[16];
    } f;

    switch (message) {
    case 0x110:
        FUN_00503930(dialog, DAT_006e932c);
        SetWindowTextA(dialog, (int)&DAT_0057b300);
        ShowWindow(dialog, 5);
        return 1;
    case 0x111:
        switch (wparam & 0xffff) {
        case 0x403:
            EndDialog(dialog, 0);
            return 1;
        }
        break;
    case 0x44:
        FUN_00509970();
        break;
    case 0xf:
        f.hdc = BeginPaint(dialog, f.paint);
        GetClientRect(dialog, (int)&DAT_00541e70);
        DAT_00541e70 += 0xa;
        DAT_00541e78 -= 0x14;
        DAT_00541e74 += 0x14;
        DAT_00541e7c -= 0x28;
        SetTextColor(f.hdc, 0);
        DrawTextA(f.hdc, (char *)DAT_0054e8d0, strlen((char *)DAT_0054e8d0), (int)&DAT_00541e70, 0x110);
        EndPaint(dialog, f.paint);
        break;
    }
    return 0;
}
