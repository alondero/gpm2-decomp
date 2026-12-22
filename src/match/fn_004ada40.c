// MATCH: exact
// Oracle function at virtual address 0x004ada40.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef strcpy
#undef strlen

int strcpy();
int strlen();

void FUN_004ada40(HFILE param_1, int param_2, int param_3)
{
    struct {
        short len[2];
        char text[52];
    } frame;

    while (param_3-- > 0) {
        frame.len[0] = (short)(strlen(*(char **)(param_2 + param_3 * 4)) + 1);
        _lread(param_1, frame.len, 2);
        _lread(param_1, frame.text, (int)frame.len[0]);
        strcpy(*(char **)(param_2 + param_3 * 4), frame.text);
    }
}
