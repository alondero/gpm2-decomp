// MATCH: exact
// Oracle function at virtual address 0x00414a10.

extern char DAT_00407550[];
extern char DAT_00414cd0[];
extern int DAT_0069c998;
extern char DAT_006dace0[];
extern int DAT_006e8b04;
extern int DAT_006f7348;
extern int FUN_00405b30();
extern int FUN_00405f00();
extern int FUN_00406770();
extern int FUN_0042ae40();
extern int FUN_004417d0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00414a10(void)
{
#pragma pack(push, 1)
    struct {
        int local_3c;
        int local_38;
        int local_34;
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_14 = 5;
    _f.local_8 = 0xe1;
    _f.local_4 = 0x1fd7;
    _f.local_10 = 0x25;
    _f.local_c = 0xdc;
    if (DAT_0069c998 == 2) {
        _f.local_c += 0x20;
    }
    if (FUN_0042ae40(DAT_006e8b04, DAT_0069c998) != 0) {
        _f.local_c += 0x20;
    }
    LoadStringA(DAT_006f7348, 0x79, (int)DAT_006dace0, 0xff);
    _f.local_18 = (int)DAT_006dace0;
    FUN_00405b30(_f.local_18, _f.local_8, _f.local_c, 0, (int)DAT_00407550, (int)DAT_00414cd0);
    LoadStringA(DAT_006f7348, 0x12f0, (int)DAT_006dace0, 0xff);
    _f.local_1c = (int)DAT_006dace0;
    FUN_00405f00(0, _f.local_1c, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    _f.local_24 = _f.local_4;
    _f.local_4++;
    LoadStringA(DAT_006f7348, _f.local_24, (int)DAT_006dace0, 0xff);
    _f.local_20 = (int)DAT_006dace0;
    FUN_00405f00(0, _f.local_20, 0, _f.local_10, _f.local_14, 0x65, 1, 0, 0x200);
    _f.local_10 += 0x22;
    _f.local_2c = _f.local_4;
    _f.local_4++;
    LoadStringA(DAT_006f7348, _f.local_2c, (int)DAT_006dace0, 0xff);
    _f.local_28 = (int)DAT_006dace0;
    FUN_00405f00(0, _f.local_28, 0, _f.local_10, _f.local_14, 0x6e, 1, 0, 0x200);
    _f.local_10 += 0x22;
    _f.local_34 = _f.local_4;
    _f.local_4++;
    LoadStringA(DAT_006f7348, _f.local_34, (int)DAT_006dace0, 0xff);
    _f.local_30 = (int)DAT_006dace0;
    FUN_00405f00(0, _f.local_30, 0, _f.local_10, _f.local_14, 0x73, 1, 0, 0x200);
    if (FUN_0042ae40(DAT_006e8b04, DAT_0069c998) != 0) {
        _f.local_10 += 0x22;
        LoadStringA(DAT_006f7348, 0x1fdc, (int)DAT_006dace0, 0xff);
        _f.local_38 = (int)DAT_006dace0;
        FUN_00405f00(1, _f.local_38, 0, _f.local_10, _f.local_14, 0x6e, 1, 0, 0x200);
    }
    if (DAT_0069c998 == 2 && FUN_004417d0(DAT_006e8b04, DAT_0069c998) > 0) {
        _f.local_10 += 0x22;
        LoadStringA(DAT_006f7348, 0x1fdd, (int)DAT_006dace0, 0xff);
        _f.local_3c = (int)DAT_006dace0;
        FUN_00405f00(2, _f.local_3c, 0, _f.local_10, _f.local_14, 0x73, 2, 0, 0x200);
    }
    FUN_00406770(0);
}
