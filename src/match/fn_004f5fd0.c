// MATCH: exact
// Oracle function at virtual address 0x004f5fd0.

extern int window_handle;
extern int current_window;
void FUN_004f60b0();
__declspec(dllimport) int __stdcall GetClientRect(int, int *);

void FUN_004f5fd0()
{
    int aa[4];

    GetClientRect(window_handle, aa);
    FUN_004f60b0(current_window, aa[0], aa[1], aa[2] - aa[0], aa[3] - aa[1], 0);
}
