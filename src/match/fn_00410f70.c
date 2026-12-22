// MATCH: exact
// Oracle function at virtual address 0x00410f70.

extern int DAT_005b022c;
extern int DAT_005b0234;
extern char DAT_005b0240[];
extern char DAT_005b0310[];
extern int DAT_006be744;
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int FUN_00403d00();
extern int FUN_00406770();
extern int FUN_00407470();
extern int FUN_004110d0();
extern int FUN_004112e0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00410f70(int param_1)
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

    _f.local_c = 0x1388;
    if ((param_1 & 4) != 0) {
    }
    else {
        FUN_00406770(4);
    }
    _f.local_c += *(int *)(DAT_005b0310 + DAT_005b022c * 4);
    _f.local_8 = DAT_006be744 + 0x28;
    _f.local_8 += (0xc - *(int *)(DAT_005b0240 + DAT_005b022c * 4)) / 2 << 4;
    _f.local_10 = 0;
    for (; *(int *)(DAT_005b0240 + DAT_005b022c * 4) > _f.local_10; _f.local_10++, _f.local_c++) {
        LoadStringA(DAT_006f7348, _f.local_c, (int)DAT_006dace0, 0xff);
        _f.local_4 = (int)DAT_006dace0;
        if (*(char *)(_f.local_4) == 0x2a) {
            if (FUN_004112e0() != 0) {
                DAT_006dd4f8 = 0x8e;
            }
            else {
                DAT_006dd4f8 = 0x64;
            }
            _f.local_4++;
        }
        else {
            DAT_006dd4f8 = 0xdc;
        }
        FUN_004110d0(_f.local_4);
        FUN_00403d00(_f.local_4, 0x140, _f.local_8, 0);
        _f.local_8 += 0x10;
    }
    _f.local_14 = DAT_005b022c;
    DAT_005b022c++;
    if (((&DAT_005b0234)[0] + 0) < _f.local_14) {
        DAT_005b022c = 0;
    }
    if ((param_1 & 4) != 0) {
    }
    else {
        FUN_00407470();
    }
}
