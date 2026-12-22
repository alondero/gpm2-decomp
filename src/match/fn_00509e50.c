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

int set_cursor(int cursor_id)
{
    union wordhandle pp;
    int result;

    ShowCursor(0);
    result = GetClassLongA(main_window, -0xc);
    DestroyCursor(result);
    pp.w = LoadCursorA(0, cursor_id);
    SetClassLongA(main_window, -0xc, pp.h & 0xffff);
    result = SetCursor(pp.h);
    ShowCursor(1);
    return result;
}
