// MATCH: exact
// Oracle function at virtual address 0x004f38d0.

extern int DAT_0069c994;
extern char DAT_0069c998[];
extern char DAT_0069eb3c[];
extern char DAT_0069eb3e[];
extern char DAT_0069eb3f[];
extern char DAT_0069eb40[];
extern char DAT_0069f968[];
extern char DAT_006bec10[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006dd500[];
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_0071b304[];
extern int FUN_00406e20();
extern int FUN_00407a50();
extern int FUN_0044d760();
extern int FUN_0044ead0();
extern int FUN_004a6370();
extern int FUN_004de2e0();
extern int FUN_004f07e0();
extern int FUN_004f0f30();
extern int FUN_004f1dc0();
extern int FUN_00504890();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int atol();
extern int sprintf();
extern int strcat();
extern int strchr();

void FUN_004f38d0(void)
{
#pragma pack(push, 1)
    struct {
        int local_154;
        int local_150;
        int local_14c;
        int local_148;
        int local_144;
        int local_140;
        int local_13c;
        char local_138[300];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    _f.local_13c = atoi((int)(DAT_006dd500 + 0xc8));
    _f.local_c = FUN_004f07e0(DAT_006dc7e0, *(int *)DAT_0069c998, _f.local_13c);
    if (_f.local_c != 0) {
        if (*(unsigned char *)(DAT_0069eb3c + DAT_006dc7e0 * 0xe78) != 5) {
            _f.local_8 = *(unsigned char *)(DAT_0069eb3f + DAT_0069c994 * 0xe78) * *(int *)(DAT_0069eb40 + DAT_0069c994 * 0xe78);
        }
        _f.local_4 = FUN_004f0f30(*(int *)DAT_0069c998, _f.local_13c);
        _f.local_140 = atol((int)(DAT_006dd500 + 0xfa));
        LoadStringA(DAT_006f7348, 0x270d, (int)DAT_006dace0, 0xff);
        _f.local_144 = (int)DAT_006dace0;
        sprintf((int)_f.local_138, _f.local_144, _f.local_13c, FUN_004a6370(_f.local_140));
        if (*(unsigned char *)(DAT_0069eb3c + DAT_006dc7e0 * 0xe78) != 5 && _f.local_8 != 0 && *(unsigned char *)(DAT_0069eb3f + DAT_006dc7e0 * 0xe78) > 0) {
            strcat((int)_f.local_138, (int)DAT_0071b304);
            LoadStringA(DAT_006f7348, 0x2711, (int)DAT_006dace0, 0xff);
            _f.local_148 = (int)DAT_006dace0;
            sprintf(strchr((int)_f.local_138, 0), _f.local_148, FUN_004a6370(_f.local_8), (int)(DAT_006bec10 + *(unsigned char *)(DAT_0069eb3c + DAT_0069c994 * 0xe78) * 0x24));
        }
        _f.local_4 = FUN_004f1dc0(_f.local_4, *(short *)(DAT_0069f968 + DAT_006dc7e0 * 0xe78), 0x64);
        if ((unsigned int)_f.local_140 >= _f.local_4) {
            LoadStringA(DAT_006f7348, 0x2221, (int)DAT_006e8a00, 0xff);
            _f.local_14c = (int)DAT_006e8a00;
            if (FUN_0044d760(DAT_006e932c, (int)_f.local_138, _f.local_14c, 1) == 1) {
                if (_f.local_8 != 0) {
                    FUN_00407a50(DAT_006dc7e0, -_f.local_8);
                }
                *(char *)(DAT_0069eb3e + DAT_006dc7e0 * 0xe78) = (char)_f.local_13c;
                *(char *)(DAT_0069eb3f + DAT_006dc7e0 * 0xe78) = *(char *)(DAT_0069eb3e + DAT_006dc7e0 * 0xe78);
                *(char *)(DAT_0069eb3c + DAT_006dc7e0 * 0xe78) = *(char *)DAT_0069c998;
                *(int *)(DAT_0069eb40 + DAT_006dc7e0 * 0xe78) = _f.local_140;
                FUN_004de2e0(DAT_006dc7e0, 0, 0xe, 2, *(unsigned char *)(DAT_0069eb3c + DAT_006dc7e0 * 0xe78), -1);
                FUN_00504890(DAT_006dc7e0, 1, *(int *)DAT_0069c998, _f.local_13c);
                FUN_00406e20(0);
                FUN_0044ead0(0);
            }
        }
        else {
            LoadStringA(DAT_006f7348, 0x2221, (int)DAT_006e8a00, 0xff);
            _f.local_150 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x3aa8, (int)DAT_006dace0, 0xff);
            _f.local_154 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_154, _f.local_150, 0);
        }
    }
}
