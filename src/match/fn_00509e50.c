// MATCH: exact
// Oracle function at virtual address 0x00509e50.

union wordhandle { int h; short w; };
extern int main_window;
__declspec(dllimport) int __stdcall ShowCursor(int);
__declspec(dllimport) int __stdcall GetClassLongA(int, int);
__declspec(dllimport) int __stdcall DestroyCursor(int);
__declspec(dllimport) int __stdcall LoadCursorA(int, int);
__declspec(dllimport) int __stdcall SetClassLongA(int, int, int);
__declspec(dllimport) int __stdcall SetCursor(int);

int FUN_00509e50(int param_1)
{
    union wordhandle pp;
    int mm;

    ShowCursor(0);
    mm = GetClassLongA(main_window, -0xc);
    DestroyCursor(mm);
    pp.w = LoadCursorA(0, param_1);
    SetClassLongA(main_window, -0xc, pp.h & 0xffff);
    mm = SetCursor(pp.h);
    ShowCursor(1);
    return mm;
}
