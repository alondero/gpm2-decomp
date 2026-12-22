// MATCH: exact
// Oracle function at virtual address 0x004de2e0.

extern char DAT_005beb90[];
extern char DAT_005beb92[];
extern char DAT_005c80e0[];
extern char DAT_0069eb3b[];
extern char DAT_006dace0[];
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int FUN_0044d760();
extern int FUN_004de6b0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

int FUN_004de2e0(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = 0;
    if (*(short *)(DAT_005c80e0 + param_1 * 2) == 0x46) {
        return 1;
    }
    if (*(unsigned char *)(DAT_0069eb3b + param_1 * 0xe78) != 1 && *(unsigned char *)(DAT_0069eb3b + param_1 * 0xe78) != 5) {
        return 0;
    }
    _f.local_8 = (int)&param_4;
    do {
        _f.local_8 += 4;
        _f.local_4 = *(int *)(_f.local_8 - 4);
        ((int *)(DAT_005beb92 + param_1 * 0xb7c + *(short *)(DAT_005c80e0 + param_1 * 2) * 0x2a))[_f.local_c] = _f.local_4;
        _f.local_c++;
    } while (_f.local_4 != -1 && (unsigned int)_f.local_c < 0xa);
LAB_004de3c6:
    ;
    _f.local_8 = 0;
    *(short *)(DAT_005beb90 + param_1 * 0xb7c + *(short *)(DAT_005c80e0 + param_1 * 2) * 0x2a) = param_3;
    (*(short *)(DAT_005c80e0 + param_1 * 2))++;
    if (*(short *)(DAT_005c80e0 + param_1 * 2) == 0x46) {
        LoadStringA(DAT_006f7348, 0x101e, (int)DAT_006e8a00, 0xff);
        _f.local_14 = (int)DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x101d, (int)DAT_006dace0, 0xff);
        _f.local_18 = (int)DAT_006dace0;
        if (FUN_0044d760(DAT_006e932c, _f.local_18, _f.local_14, 0x34) == 6) {
            _f.local_10 = 0;
            goto LAB_004de4bb;
        LAB_004de48f:
            ;
            ((short (*)[21])(DAT_005beb90 + param_1 * 0xb7c))[_f.local_10][0] = 0xffff;
            _f.local_10++;
        LAB_004de4bb:
            ;
            if (_f.local_10 < 0x14) {
                goto LAB_004de48f;
            }
            FUN_004de6b0(param_1);
        }
        else {
            return 1;
        }
    }
    return 0;
}
