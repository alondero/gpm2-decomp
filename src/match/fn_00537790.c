// MATCH: exact
// Oracle function at virtual address 0x00537790.

extern int dde_answer_was_empty;
extern int dde_waiting;
extern int dde_wait_is_over;
void __stdcall message_wait_is_over(int, int, int, int);
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);
__declspec(dllimport) int __stdcall KillTimer(int, int);
__declspec(dllimport) int __stdcall PeekMessageA(int, int, int, int, int);
__declspec(dllimport) int __stdcall TranslateMessage(int);
__declspec(dllimport) int __stdcall DispatchMessageA(int);

int wait_for_messages(int timeout)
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
    s.callback = (int)message_wait_is_over;
    s.timer = SetTimer(0, 0, timeout & 0xffff, s.callback);
    dde_answer_was_empty = 1;
    dde_wait_is_over = 0;
    while (dde_waiting != 0) {
        if (dde_wait_is_over != 0) {
            break;
        }
        if (PeekMessageA((int)&s.msg, 0, 0, 0, 1) != 0) {
            if (s.msg.message == 0x10 || s.msg.message == 0x400) {
                continue;
            }
            TranslateMessage((int)&s.msg);
            DispatchMessageA((int)&s.msg);
        } else {
        }
    }
    KillTimer(0, s.timer);
    return dde_answer_was_empty;
}
