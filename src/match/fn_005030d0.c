// MATCH: exact
// Oracle function at virtual address 0x005030d0.

extern char DAT_0054e6c0[];
extern int DAT_0054e6c4;
extern int DAT_0057b2c0;
extern int DAT_0057b2ce;
extern int DAT_0069c994;
extern char DAT_0069e0f0[];
extern char DAT_006dace0[];
extern int DAT_006f7348;
extern char DAT_0071b824;
struct block_314 { char bytes[314]; };
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern int FUN_004fce80();
extern int FUN_005050f0();
extern int FUN_00506790();
extern int FUN_005072c0();
extern int FUN_00507f70();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
extern int strcpy();

int FUN_005030d0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_168;
        int local_164;
        int local_160;
        char pad_1[20];
        int local_148;
        char pad_2[284];
        int local_28;
        char local_24;
        char pad_3[1];
        short local_22;
        char local_20;
        char local_1f[19];
        short local_c;
        short local_a;
        char local_8[8];
    } _f;
#pragma pack(pop)

    *(struct block_314 *)&_f.local_164 = *(struct block_314 *)DAT_0054e6c0;
    _f.local_24 = 1;
    _f.local_22 = 0;
    _f.local_20 = DAT_0071b824;
    memset(_f.local_1f, 0, 0x13);
    _f.local_c = 0x4b00;
    _f.local_a = 2;
    memset(_f.local_8, 0, 6);
    _f.local_160 = DAT_0054e6c4;
    _f.local_148 = 5;
    _f.local_148 = 0;
    _f.local_164 = DAT_0069c994;
    strcpy((int)&_f.local_20, (int)DAT_0069e0f0);
    if (param_1 == 0) {
        _f.local_24 = 0;
        _f.local_22 = 1;
        strcpy((int)&_f.local_20, (int)(DAT_0069e0f0 + 0x14));
    }
    else {
        if (_f.local_28 == 2) {
            return 0;
        }
    }
    if (FUN_00506790((int)&_f.local_24) == -1) {
        return 0;
    }
    if (FUN_00507f70((int)&_f.local_164) == 0) {
        LoadStringA(DAT_006f7348, 0x3b5c, (int)DAT_006dace0, 0xff);
        _f.local_168 = (int)DAT_006dace0;
        MessageBoxA(DAT_0057b2c0, _f.local_168, DAT_0057b2ce, 0x30);
        return 0;
    }
    else {
        if (DAT_0069c994 != 0x63 && FUN_00506790((int)&_f.local_24) == -1) {
            return 0;
        }
        *(int *)DAT_0054e6c0 = _f.local_164;
        FUN_005072c0();
        FUN_004fce80();
        FUN_005050f0();
    }
    return 1;
}
