// MATCH: exact
// Oracle function at virtual address 0x005066c0.

extern int chat_window;
__declspec(dllimport) int __stdcall DestroyWindow(int);

int close_chat_window()
{
    if (chat_window != 0) {
        DestroyWindow(chat_window);
        return 1;
    } else {
        return 0;
    }
}
