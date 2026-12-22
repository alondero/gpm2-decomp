// MATCH: exact
// Oracle function at virtual address 0x0041f930.

extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006dace0[];
extern char DAT_006e8a00[];
extern char DAT_006e9328;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int FUN_00406e20();
extern int FUN_00416f20();
extern int FUN_0041fd80();
extern int FUN_0044d6a0();
extern int FUN_0044d760();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_0041f930(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if (param_1 != 0) {
        if (DAT_006e9328 == 8) {
            FUN_00416f20();
        }
        else {
            DAT_0069c994 += DAT_0069c998;
            FUN_00406e20(4);
            FUN_0041fd80();
        }
    }
    else {
        FUN_0044d6a0(0, 0, 0x280, 0x1cc);
        LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006e8a00, 0xff);
        _f.local_4 = (int)DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x3aa3, (int)DAT_006dace0, 0xff);
        _f.local_8 = (int)DAT_006dace0;
        FUN_0044d760(DAT_006e932c, _f.local_8, _f.local_4, 0);
    }
}
