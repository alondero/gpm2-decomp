// MATCH: exact
// Oracle function at virtual address 0x0044d950.

extern int message_box_window;
extern int message_box_proc;
extern int old_message_box_proc;
int message_box_message();
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall SetWindowLongA(int, int, int);

void hook_message_box(int param_1)
{
    message_box_window = param_1 & 0xffff;
    message_box_proc = (int)message_box_message;
    old_message_box_proc = GetWindowLongA(message_box_window, -4);
    SetWindowLongA(message_box_window, -4, message_box_proc);
}
