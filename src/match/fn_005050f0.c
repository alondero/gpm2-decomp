// MATCH: exact
// Oracle function at virtual address 0x005050f0.

extern int DAT_0057b2c4;
extern int DAT_0057b2ce;
extern int DAT_0057b2d2;
extern int DAT_0057b2da;
extern char DAT_006dace0[];
extern int DAT_006f7348;
extern int DAT_0071ba20;
__declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall GetSystemMenu(int, int);
__declspec(dllimport) int __stdcall InsertMenuA(int, int, int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);
void __stdcall DragAcceptFiles(int, int);

int FUN_005050f0(void)
{
    struct frame {
        int text;
        int menu;
        int x;
        int y;
        int w;
        int h;
        int result;
    } f;

    f.x = 10;
    f.y = 10;
    f.w = 0x12c;
    f.h = 0xc8;
    DAT_0057b2d2 = CreateWindowExA(0, (int)"ChatClass", DAT_0057b2ce, 0xf0000, f.x, f.y, f.w, f.h, 0, 0, DAT_0057b2c4, 0);
    f.menu = GetSystemMenu(DAT_0057b2d2, 0);
    f.result = InsertMenuA(f.menu, 6, 0xc00, 0, (int)&DAT_0071ba20);
    LoadStringA(DAT_006f7348, 0x3b89, (int)DAT_006dace0, 0xff);
    f.text = (int)DAT_006dace0;
    f.result = InsertMenuA(f.menu, 6, 0x400, 1, f.text);
    ShowWindow(DAT_0057b2d2, 5);
    DragAcceptFiles(DAT_0057b2da, 1);
    return DAT_0057b2d2;
}
