// MATCH: exact
// Oracle function at virtual address 0x00403510.

#define WIN32_LEAN_AND_MEAN
#define _chmod _chmod_hidden
#include <windows.h>
#undef _chmod

int _chmod();

unsigned int FUN_00403510(LPCSTR param_1, LPCCH param_2, UINT param_3)
{
    HFILE local_8;

    local_8 = _lcreat(param_1, 0);
    if (local_8 == -1) {
        if (_chmod(param_1, 0x180) != 0) {
            MessageBeep(0);
        }
        local_8 = _lcreat(param_1, 0);
        if (local_8 == -1) {
            return 0;
        }
    }
    _lwrite(local_8, param_2, param_3);
    _lclose(local_8);
    return 1;
}
