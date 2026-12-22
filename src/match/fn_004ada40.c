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

void FUN_004ada40(HFILE file, int param_2, int param_3)
{
    char this_text[52];
    short the_len[2];

    while (param_3-- > 0) {
        the_len[0] = (short)(strlen(*(char **)(param_2 + param_3 * 4)) + 1);
        _lread(file, the_len, 2);
        _lread(file, this_text, (int)the_len[0]);
        strcpy(*(char **)(param_2 + param_3 * 4), this_text);
    }
}
