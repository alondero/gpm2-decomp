// MATCH: exact
// Oracle function at virtual address 0x004ad4e0.

extern unsigned char DAT_0066dc37;
extern int DAT_0069c998;
extern char DAT_0069eb30[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_00719118[];
extern int FUN_0044d760();
extern int FUN_004adb60();
extern int FUN_004af1d0();
extern int FUN_004af9c0();
extern int FUN_004b05b0();
extern int FUN_004b1810();
extern int FUN_004b20e0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _llseek(int, int, int);
__declspec(dllimport) int __stdcall _lopen(int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);
extern int strcmp();
extern int strcpy();
extern int strlen();
extern int strncmp();
struct block_63 { char bytes[63]; };

int FUN_004ad4e0(int param_1, int param_2, int param_3)
{
#pragma pack(push, 1)
    struct {
        int local_b4;
        int local_b0;
        int local_ac;
        char local_a8[64];
        int local_68;
        char local_64[100];
    } _f;
#pragma pack(pop)

    *(struct block_63 *)_f.local_a8 = *(struct block_63 *)DAT_00719118;
    _f.local_68 = 0;
    _f.local_ac = _lopen(param_1, 0x10);
    if (_f.local_ac == -1) {
        return 1;
    }
    if (param_2 == 8) {
        _f.local_68 = FUN_004af1d0(_f.local_ac);
        if (_f.local_68 == 1) {
            FUN_004af9c0(_f.local_ac);
            _lread(_f.local_ac, (int)_f.local_64, 3);
            if (strncmp((int)_f.local_64, (int)_f.local_a8, 3) == 0) {
                DAT_0066dc37 = 0;
            }
            _llseek(_f.local_ac, -3, 1);
            if (DAT_0066dc37 != 0) {
                FUN_004b1810(_f.local_ac);
            }
            if (param_3 != 0) {
                strcpy("none", param_1);
            }
        }
    }
    else {
        if (param_2 == 0x10) {
            _f.local_68 = FUN_004adb60(_f.local_ac);
            if (_f.local_68 != 0 && param_3 != 0) {
                strcpy("*.gcf", param_1);
            }
        }
        else {
            if (param_2 == 0x20) {
                _f.local_68 = FUN_004b05b0(_f.local_ac);
            }
            else {
                if (param_2 == 0x200) {
                    _f.local_68 = FUN_004b20e0(_f.local_ac);
                    if (_f.local_68 != 0) {
                        strcpy((int)(DAT_0069eb30 + DAT_0069c998 * 0x42 + DAT_006dc7e0 * 0xe78 + 0xafe), param_1);
                    }
                }
            }
        }
    }
    if (_f.local_68 == 0) {
        _lclose(_f.local_ac);
        return 2;
    }
    if (param_2 != 0x20 && param_2 != 0x200) {
        _lread(_f.local_ac, (int)_f.local_64, strlen((int)_f.local_a8) + 1);
        if (strcmp((int)_f.local_64, (int)_f.local_a8) != 0) {
            LoadStringA(DAT_006f7348, 0x17b2, (int)DAT_006e8a00, 0xff);
            _f.local_b0 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x17b1, (int)DAT_006dace0, 0xff);
            _f.local_b4 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_b4, _f.local_b0, 0);
            _lclose(_f.local_ac);
            return 2;
        }
    }
    if (_lclose(_f.local_ac) == -1) {
        return 2;
    }
    return 0;
}
