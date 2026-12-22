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

unsigned int FUN_004adac0(HFILE file, int param_2, int param_3)
{
    short the_len;
    char the_text[52];

    while (param_3-- > 0) {
        the_len = (short)(strlen(*(char **)(param_2 + param_3 * 4)) + 1);
        if (_lwrite(file, (LPCCH)&the_len, 2) == 0xffffffff) {
            return 0;
        }
        strcpy(the_text, *(char **)(param_2 + param_3 * 4));
        if (_lwrite(file, the_text, (int)the_len) == 0xffffffff) {
            return 0;
        }
    }
    return 1;
}
