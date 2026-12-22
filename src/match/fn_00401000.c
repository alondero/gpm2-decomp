// MATCH: exact
// Oracle function at virtual address 0x00401000.

#define WIN32_LEAN_AND_MEAN
#define WinGGetDIBPointer WinGGetDIBPointer_hidden
#define srand srand_hidden
#define strcpy strcpy_hidden
#define time time_hidden
#include <windows.h>
#include <time.h>
#undef WinGGetDIBPointer
#undef srand
#undef strcpy
#undef time

extern unsigned int DAT_0058aa10;
extern unsigned char DAT_0067db2a;
extern unsigned int DAT_006be6fc;
extern unsigned int DAT_006dacd0;
extern unsigned int DAT_006dc714;
extern unsigned int DAT_006dd4f4;
extern unsigned int DAT_006dfa20;
extern unsigned char DAT_006e8f00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7380;
extern unsigned char DAT_00715004;
extern unsigned int DAT_00717604;
extern unsigned int _DAT_006dc710;
extern char s_APPICON_007150f8[];
extern char s_Grand_Prix_Manager_2_00715030[];
extern char s_This_program_will_not_run_at_the_007150a0[];
int FUN_004013c0(void);
LRESULT FUN_00401710();
int FUN_00402e20(void);
int FUN_00403110(void);
int FUN_004056c0(void);
unsigned int FUN_00407f50(void);
int FUN_00408400(void);
int FUN_00408990(void);
int FUN_0040fba0(void);
int FUN_0042b4e0(void);
int FUN_0042bf70(void);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044ddc0(void);
HDC FUN_0044dfc0(void);
int FUN_004ac130(void);
int FUN_004f4a50(void);
int FUN_004f7d80(int param_1, unsigned int param_2);
int FUN_004f81f0(int param_1);
int FUN_004f8990(void);
char FUN_005048f0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int __stdcall WinGGetDIBPointer(int, int);
int srand();
int strcpy();
int time();

unsigned int FUN_00401000(HINSTANCE param_1, int param_2, int param_3, char *param_4)
{
    struct {
        int caps;
        int dib_copy;
        int caption_height;
        int window_height;
        int half_height;
        int dib_address;
        int half_width;
        WNDCLASSA window_class;
        HGDIOBJ object;
        HDC dc;
        int border_height;
    } f;

    DAT_00715004 = 1;
    _DAT_006dc710 = 0;
    if (*param_4 != 0) {
        DAT_006dc714 = 1;
        strcpy((char *)((int *)&_DAT_006dc710 + 2), param_4);
    }
    else {
        DAT_006dc714 = 0;
    }
    DAT_006be6fc = param_1;
    f.dc = GetDC((HWND)0x0);
    if (f.dc != (HDC)0x0) {
        f.caps = GetDeviceCaps(f.dc, 0x26) & 0x100;
        ReleaseDC((HWND)0x0, f.dc);
        if (f.caps == 0) {
            MessageBoxA((HWND)0x0, s_This_program_will_not_run_at_the_007150a0,
                s_Grand_Prix_Manager_2_00715030, 0);
            return 0;
        }
    }
    if (param_2 == 0) {
        f.window_class.hCursor = LoadCursorA((HINSTANCE)0x0, (LPCSTR)0x7f00);
        f.window_class.hIcon = LoadIconA(param_1, s_APPICON_007150f8);
        f.window_class.lpszMenuName = (LPCSTR)0x0;
        f.window_class.lpszClassName = s_Grand_Prix_Manager_2_00715030;
        f.window_class.hbrBackground = (HBRUSH)0x6;
        f.window_class.hInstance = param_1;
        f.window_class.style = 0x1003;
        f.window_class.lpfnWndProc = (void *)FUN_00401710;
        f.window_class.cbWndExtra = 0;
        f.window_class.cbClsExtra = 0;
        if ((unsigned int)RegisterClassA(&f.window_class) == 0) {
            return 0;
        }
    }
    f.half_width = GetSystemMetrics(0) / 2;
    f.half_height = GetSystemMetrics(1) / 2;
    if (FUN_00407f50() == 0) {
        return 0;
    }
    f.border_height = GetSystemMetrics(6);
    f.caption_height = GetSystemMetrics(4);
    f.window_height = f.border_height * 2 + f.caption_height + 0x1ca;
    DAT_006e932c = CreateWindowExA(0, s_Grand_Prix_Manager_2_00715030, s_Grand_Prix_Manager_2_00715030
        , 0xa0000, -0x80000000, -0x80000000, 0x280,
        f.window_height, (HWND)0x0, (HMENU)0x0, param_1,
        (LPVOID)0x0);
    DAT_006dacd0 = GetDC(DAT_006e932c);
    ShowWindow(DAT_006e932c, param_3);
    DAT_006f7380 = FUN_0044dfc0();
    DAT_006dfa20 = DAT_006f7380;
    f.object = SelectObject(DAT_006f7380, DAT_00717604);
    SelectObject(DAT_006f7380, f.object);
    DAT_006dd4f4 = WinGGetDIBPointer(f.object, &DAT_006e8f00);
    DAT_0058aa10 = DAT_006dd4f4;
    f.dib_copy = DAT_0058aa10;
    f.dib_address = (int)&DAT_0058aa10;
    FUN_0040fba0(10);
    FUN_0044ddc0();
    FUN_00402e20();
    FUN_004013c0();
    FUN_0040fba0(10);
    if (FUN_00408400() == 0) {
        return 0;
    }
    FUN_004f7d80(0, DAT_006e932c);
    FUN_004056c0();
    FUN_004ac130();
    FUN_00403110();
    FUN_0042b4e0();
    DAT_0067db2a = 1;
    srand(time((time_t *)0x0));
    FUN_004f4a50();
    FUN_004f7d80(0, DAT_006e932c);
    FUN_004f81f0(0);
    FUN_004f8990();
    FUN_0044d6a0(0, 0, 0x280, 0x1cc);
    FUN_0042bf70();
    FUN_00408990();
    DAT_00715004 = 0;
    FUN_005048f0(param_1, DAT_006e932c, s_Grand_Prix_Manager_2_00715030);
    SetFocus(DAT_006e932c);
    return 1;
}
