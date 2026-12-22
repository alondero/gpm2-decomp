// MATCH: exact
// Oracle function at virtual address 0x004b2f80.

extern char DAT_005cafd4;
extern char DAT_005cafe0[];
extern int DAT_005cb0dc;
extern char DAT_005cb0e0[];
extern char DAT_005f3190[];
extern int DAT_0061b234;
extern int DAT_0061b248;
extern int DAT_0061b24c;
extern char FUN_004b3280();
extern int FUN_004b3f80();
__declspec(dllimport) int __stdcall _hread(int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _lopen(int, int);
extern int strchr();
extern int strcpy();

char FUN_004b2f80(int param_1, int param_2, int param_3)
{
#pragma pack(push, 1)
    struct {
        int local_200;
        int local_1fc;
        char local_1f8[228];
        int local_114;
        char local_110[252];
        unsigned int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    strcpy((int)_f.local_110, param_2);
    strcpy((int)_f.local_1f8, param_2);
    _f.local_10 = strchr((int)_f.local_1f8, 0x21);
    if (_f.local_10 != 0) {
        *(char *)(_f.local_10) = 0;
        _f.local_c = _f.local_10 + 1;
    }
    FUN_004b3f80((int)_f.local_1f8);
    _f.local_1fc = _lopen((int)DAT_005cafe0, 0);
    if (_f.local_1fc == -1) {
        return 0;
    }
    _hread(_f.local_1fc, (int)DAT_005cb0e0, 0x38);
    DAT_005cb0dc = (int)DAT_005cb0e0;
    DAT_0061b24c = *(int *)(DAT_005cb0dc + 0x2c);
    DAT_005cafd4 = 0;
    if (DAT_0061b24c > 0x27100 || DAT_0061b24c < 1) {
        DAT_005cafd4 = 1;
        DAT_0061b24c = *(int *)(DAT_005cb0dc + 0x28);
    }
    DAT_0061b234 = *(int *)(DAT_005cb0dc + 4);
    if (DAT_0061b24c > 0x27100 || DAT_0061b24c < 1) {
        _lclose(_f.local_1fc);
        return 0;
    }
    _hread(_f.local_1fc, (int)(DAT_005cb0e0 + 0x38), DAT_0061b24c);
    _lclose(_f.local_1fc);
    if (_f.local_c != 0) {
        _f.local_114 = 0;
        while (_f.local_114 == 0) {
            param_2 = strchr(_f.local_c, 0x21);
            if (param_2 != 0 && *(char *)(param_2) != 0) {
                strcpy((int)_f.local_1f8, _f.local_c);
                _f.local_10 = strchr((int)_f.local_1f8, 0x21);
                if (_f.local_10 != 0) {
                    *(char *)(_f.local_10) = 0;
                }
                _f.local_c = _f.local_10 + 1;
                FUN_004b3f80((int)_f.local_1f8);
                if ((char)FUN_004b3280(param_1, (int)DAT_005cafe0, param_3) == 0) {
                    return 0;
                }
            }
            else {
                _f.local_114 = 1;
            }
        }
    }
    if (DAT_0061b234 > 0x27100 || DAT_0061b234 < 1) {
        return 0;
    }
    _f.local_8 = (int)DAT_005cb0e0;
    _f.local_8 += 0x38;
    _f.local_4 = (int)DAT_005f3190;
    for (_f.local_200 = 0; _f.local_200 < DAT_0061b234; _f.local_200++) {
        _f.local_14 = ((&*(unsigned char *)(_f.local_4))[0] + 0) + *(unsigned char *)(_f.local_8);
        *(unsigned int *)&_f.local_14 >>= 1;
        *(char *)(_f.local_8) = (char)_f.local_14;
        _f.local_8++;
        _f.local_4++;
    }
    FUN_004b3280(param_1, "fade.wav", param_3);
    DAT_0061b248 = (unsigned int)((DAT_0061b234 - 0x38) * 0xa) / 0x2b11;
    return 1;
}
