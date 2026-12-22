// MATCH: exact
// Oracle function at virtual address 0x00403340.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcat
#undef strcpy

extern unsigned char DAT_00715008;
int strcat();
int strcpy();

unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3)
{
    char local_6c [100];
    HFILE local_8;

    local_8 = _lopen(param_1, 0);
    if (local_8 == -1) {
        strcpy(local_6c, &DAT_00715008);
        strcat(local_6c, param_1);
        local_8 = _lopen(local_6c, 0);
        if (local_8 == -1) {
            return 0;
        }
    }
    _lread(local_8, param_2, param_3);
    _lclose(local_8);
    return 1;
}
