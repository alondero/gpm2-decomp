// MATCH: exact
// Oracle function at virtual address 0x004641b0.

extern char DAT_0069eb6d[];
extern char DAT_0069eb80[];
extern char DAT_0069ebcc[];
extern char DAT_0069ee7a[];
extern char DAT_0069ee92[];
extern char DAT_0069eeaa[];
extern char DAT_0069f05a[];
extern char DAT_0069f05e[];
extern char DAT_0069f062[];
extern char DAT_006dace0[];
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int FUN_0044d760();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_004641b0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if (param_2 >= 0x13) {
        if (*(short *)(DAT_0069ee7a + param_1 * 0xe78 + param_2 * 2) != 0 || *(short *)(DAT_0069ee92 + param_1 * 0xe78 + param_2 * 2) != 0 || *(short *)(DAT_0069eeaa + param_1 * 0xe78 + param_2 * 2) != 0) {
            *(short *)(DAT_0069ee7a + param_1 * 0xe78 + param_2 * 2) = 0;
            *(short *)(DAT_0069ee92 + param_1 * 0xe78 + param_2 * 2) = 0;
            *(short *)(DAT_0069eeaa + param_1 * 0xe78 + param_2 * 2) = 0;
            *(int *)(DAT_0069f05a + param_1 * 0xe78 + (param_2 - 0x13) * 0xc) = 0;
            *(int *)(DAT_0069f05e + param_1 * 0xe78 + (param_2 - 0x13) * 0xc) = 0;
            *(int *)(DAT_0069f062 + param_1 * 0xe78 + (param_2 - 0x13) * 0xc) = 0;
            LoadStringA(DAT_006f7348, 0x12d, (int)DAT_006e8a00, 0xff);
            _f.local_4 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2412, (int)DAT_006dace0, 0xff);
            _f.local_8 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_8, _f.local_4, 0);
        }
    }
    else {
        if (*(unsigned char *)(DAT_0069ebcc + param_2 + param_1 * 0xe78) != 0) {
            *(char *)(DAT_0069eb6d + param_2 + param_1 * 0xe78) = 0;
            *(short *)(DAT_0069eb80 + param_2 * 2 + (param_1 + 0) * 0xe78) = 0;
            *(char *)(DAT_0069ebcc + param_2 + param_1 * 0xe78) = 0;
            LoadStringA(DAT_006f7348, 0x12d, (int)DAT_006e8a00, 0xff);
            _f.local_c = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2412, (int)DAT_006dace0, 0xff);
            _f.local_10 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_10, _f.local_c, 0);
        }
    }
}
