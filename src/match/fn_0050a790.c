// MATCH: exact
// Oracle function at virtual address 0x0050a790.

extern char DAT_0071be68[];
extern char DAT_0071be6c[];
int windows_has_new_shell();
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall CreateWindowExA(int, char *, int, int, int, int, int, int, int, int, int, int);

void create_chat_edit(int handle)
{
    int pp;

    pp = windows_has_new_shell();
    if (pp != 0) {
        CreateWindowExA(0, "myedit", 0, 0x50800084, 0, 0, 0x80000000, 0x80000000, handle, 0, GetWindowLongA(handle, -6), 0);
        return;
    } else {
        CreateWindowExA(0, DAT_0071be6c, DAT_0071be68, 0x50800080, 0, 0, 5, 5, handle, 0, GetWindowLongA(handle, -6), 0);
        return;
    }
}
