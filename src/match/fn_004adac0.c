// MATCH: exact
// Oracle function at virtual address 0x004adac0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef strcpy
#undef strlen

int strcpy();
int strlen();

unsigned int FUN_004adac0(HFILE param_1, int param_2, int param_3)
{
    struct {
        char text[52];
        short len;
    } frame;

    while (param_3-- > 0) {
        frame.len = (short)(strlen(*(char **)(param_2 + param_3 * 4)) + 1);
        if (_lwrite(param_1, (LPCCH)&frame.len, 2) == 0xffffffff) {
            return 0;
        }
        strcpy(frame.text, *(char **)(param_2 + param_3 * 4));
        if (_lwrite(param_1, frame.text, (int)frame.len) == 0xffffffff) {
            return 0;
        }
    }
    return 1;
}
