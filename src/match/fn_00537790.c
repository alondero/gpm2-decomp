// MATCH: exact
// Oracle function at virtual address 0x00537790. Workflow: docs/MATCHING.md

extern int DAT_005498b0;
extern int DAT_005498b4;
extern int DAT_005498b8;
void __stdcall FUN_00537870(int,int,int,int);
__declspec(dllimport) int __stdcall SetTimer(int,int,int,int);
__declspec(dllimport) int __stdcall KillTimer(int,int);
__declspec(dllimport) int __stdcall PeekMessageA(int,int,int,int,int);
__declspec(dllimport) int __stdcall TranslateMessage(int);
__declspec(dllimport) int __stdcall DispatchMessageA(int);

int FUN_00537790(int timeout)
{
    struct {
        int callback;
        struct {
            int hwnd;
            int message;
            int wparam;
            int lparam;
            int time;
            int x;
            int y;
        } msg;
        int pp;
        int timer;
    } s;

    s.pp = 0;
    s.callback = (int)FUN_00537870;
    s.timer = SetTimer(0,0,timeout & 0xffff,s.callback);
    DAT_005498b0 = 1;
    DAT_005498b8 = 0;
    while (DAT_005498b4 != 0) {
        if (DAT_005498b8 != 0) {
            break;
        }
        if (PeekMessageA((int)&s.msg,0,0,0,1) != 0) {
            if (s.msg.message == 0x10 || s.msg.message == 0x400) {
                continue;
            }
            TranslateMessage((int)&s.msg);
            DispatchMessageA((int)&s.msg);
        } else {
        }
    }
    KillTimer(0,s.timer);
    return DAT_005498b0;
}
