// MATCH: exact
// Oracle function at virtual address 0x004f5fd0.

extern int window_handle;
extern int current_window;
void FUN_004f60b0();
__declspec(dllimport) int __stdcall GetClientRect(int, int *);

void FUN_004f5fd0()
{
    int rect[4];

    GetClientRect(window_handle, rect);
    FUN_004f60b0(current_window, rect[0], rect[1], rect[2] - rect[0], rect[3] - rect[1], 0);
}
