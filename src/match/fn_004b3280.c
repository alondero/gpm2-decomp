// MATCH: exact
// Oracle function at virtual address 0x004b3280.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_005cafd4;
extern int DAT_005cb0dc;
extern char DAT_005cb0e0;
extern int DAT_005f3180;
extern int DAT_0061b234;
extern int DAT_0061b24c;

char FUN_004b3280(unsigned int param_1, LPCSTR param_2)
{
    HFILE hFile;

    if ((0x27100 < DAT_0061b234) || (DAT_0061b234 < 1)) {
        return 0;
    }
    hFile = _lopen(param_2, 0);
    if (hFile == -1) {
        return 0;
    }
    _hread(hFile, &DAT_005cb0e0 + DAT_0061b234, 0x38);
    DAT_005f3180 = &DAT_005cb0e0 + DAT_0061b234;
    DAT_0061b24c = *(int *)(DAT_005f3180 + 0x2c);
    if ((160000 < DAT_0061b24c) || (DAT_0061b24c < 1)) {
        DAT_0061b24c = *(int *)(DAT_005f3180 + 0x28);
    }
    if ((0x27100 < DAT_0061b24c) || (DAT_0061b24c < 1)) {
        _lclose(hFile);
        return 0;
    }
    if (DAT_005cafd4 == 0) {
        *(int *)(DAT_005cb0dc + 4) = *(int *)(DAT_005cb0dc + 4) + DAT_0061b24c;
        *(int *)(DAT_005cb0dc + 0x2c) = *(int *)(DAT_005cb0dc + 0x2c) + DAT_0061b24c;
        *(int *)(DAT_005cb0dc + 0x34) = *(int *)(DAT_005cb0dc + 0x34) + DAT_0061b24c;
    }
    else {
        *(int *)(DAT_005cb0dc + 0x28) = *(int *)(DAT_005cb0dc + 0x28) + DAT_0061b24c;
    }
    _hread(hFile, &DAT_005cb0e0 + DAT_0061b234, DAT_0061b24c);
    _lclose(hFile);
    DAT_0061b234 = DAT_0061b234 + DAT_0061b24c;
    return 1;
}
