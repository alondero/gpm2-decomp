// MATCH: exact
// Oracle function at virtual address 0x00538620.

__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
void free();

void free_session_list(int handle)
{
    int pp;
    int mm;
    int wparam;

    pp = SendMessageA(handle, 0x18b, 0, 0);
    for (wparam = 0; wparam < (pp + 0); wparam++) {
        mm = SendMessageA(handle, 0x199, wparam, 0);
        if (mm != 0) {
            free(mm);
        }
    }
}
