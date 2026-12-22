// MATCH: exact
// Oracle function at virtual address 0x004f9090.

extern int DAT_0058aa3c;
extern int DAT_0058aa40;
__declspec(dllimport) int __stdcall UnhookWindowsHook(int, int);

int unhook_debug_mouse()
{
    if (DAT_0058aa3c != 0) {
        UnhookWindowsHook(7, DAT_0058aa3c);
    }
    if (DAT_0058aa40 != 0) {
    }
    return 1;
}
