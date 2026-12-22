// MATCH: exact
// Oracle function at virtual address 0x004efa60.

extern short DAT_00645d02;
extern char DAT_00692f9c[];
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069eb44[];
extern char DAT_0069eb45[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e574c[];
extern char DAT_006e8a00[];
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
extern int FUN_00409dc0();
extern int FUN_0044d760();
extern int FUN_0044ead0();
extern int FUN_00450ad0();
extern int FUN_00472f60();
extern int FUN_00473050();
extern int FUN_00473090();
extern int FUN_004731c0();
extern int FUN_004c3df0();
extern int FUN_004de2e0();
extern int FUN_004ef350();
extern int FUN_004efe60();
extern int FUN_004f2e30();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_004efa60(void)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (DAT_00717610) {
    case 0:
        if (DAT_00645d02 != 0xa) {
            FUN_00409dc0(0);
        }
        return;
    case 1:
        if (*(unsigned char *)(DAT_0069eb44 + DAT_006dc7e0 * 0xe78) == 5) {
            LoadStringA(DAT_006f7348, 0x2221, (int)DAT_006e8a00, 0xff);
            _f.local_8 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x22e3, (int)DAT_006dace0, 0xff);
            _f.local_c = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_c, _f.local_8, 0);
        }
        else {
            if (DAT_00645d02 == 0xa) {
                FUN_004c3df0();
            }
            else {
                FUN_004ef350();
            }
        }
        return;
    default:
        if (DAT_006e8ef0 == 0xa) {
            _f.local_10 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_10 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        if (_f.local_10 > 0x64) {
            FUN_00450ad0();
        }
        else {
            DAT_0069c998 = DAT_00717610 - 2;
            FUN_004f2e30(3);
        }
        return;
        if (DAT_00717610 >= 7 && DAT_00717610 <= 0xb) {
            _f.local_4 = DAT_00717610 - 7;
            if (FUN_004731c0(DAT_00717610, 0) != 0) {
                FUN_00472f60(DAT_00717610, 0);
                *(char *)(DAT_0069eb45 + DAT_0069c994 * 0xe78) = 0xa;
            }
            else {
                if (FUN_004efe60(DAT_0069c994, _f.local_4) != 0) {
                    FUN_00473050(7, 0xb, DAT_00717610, 0);
                    *(char *)(DAT_0069eb44 + DAT_0069c994 * 0xe78) = (char)_f.local_4;
                    *(char *)(DAT_0069eb45 + DAT_0069c994 * 0xe78) = *(char *)(DAT_0069eb44 + DAT_0069c994 * 0xe78);
                }
                else {
                    return;
                }
            }
            FUN_0044ead0(0);
            return;
        }
        if (DAT_006e8ef0 == 0xa) {
            _f.local_14 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_14 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        if (_f.local_14 < 0x64) {
            _f.local_4 = DAT_00717610 - 2;
            if (FUN_004efe60(DAT_0069c994, _f.local_4) != 0) {
                *(char *)(DAT_0069eb44 + DAT_0069c994 * 0xe78) = (char)_f.local_4;
                FUN_00473090(7, 0xb, 0, 0);
                if (*(unsigned char *)(DAT_0069eb45 + DAT_0069c994 * 0xe78) < 6) {
                    *(char *)(DAT_0069eb45 + DAT_0069c994 * 0xe78) = *(char *)(DAT_0069eb44 + DAT_0069c994 * 0xe78);
                    FUN_00472f60(*(unsigned char *)(DAT_0069eb44 + DAT_0069c994 * 0xe78) + 7, 0);
                }
                FUN_004de2e0(DAT_0069c994, 0, 0xe, 5, *(unsigned char *)(DAT_0069eb44 + DAT_0069c994 * 0xe78), -1);
                FUN_0044ead0(0);
            }
        }
        else {
            FUN_00450ad0();
        }
        return;
    }
}
