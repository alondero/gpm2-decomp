// MATCH: exact
// Oracle function at virtual address 0x0040e580.

extern char DAT_0040e6e0[];
extern char DAT_0040e870[];
extern unsigned short DAT_006b4754;
extern char DAT_006dace0[];
extern int DAT_006f7348;
extern int DAT_00716122;
extern int DAT_00716126;
extern int DAT_0071612a;
extern int DAT_0071612e;
extern int FUN_00405b30();
extern int FUN_00405f00();
extern int FUN_00406770();
extern int FUN_005232f0();
extern int FUN_00527040();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_0040e580(void)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if ((DAT_006b4754 & 8) != 0) {
        DAT_006b4754 = DAT_006b4754 & 0xfff7;
    }
    else {
        DAT_006b4754 = DAT_006b4754 | 8;
        DAT_00716122 = 0;
        DAT_00716126 = 0;
        DAT_0071612a = 0;
        DAT_0071612e = 0;
    }
    return;
    FUN_005232f0();
    FUN_00527040();
    LoadStringA(DAT_006f7348, 0x12c0, (int)DAT_006dace0, 0xff);
    _f.local_4 = (int)DAT_006dace0;
    FUN_00405b30(_f.local_4, 0x184, 0x164, 0, (int)DAT_0040e6e0, (int)DAT_0040e870);
    LoadStringA(DAT_006f7348, 0x12c1, (int)DAT_006dace0, 0xff);
    _f.local_8 = (int)DAT_006dace0;
    FUN_00405f00(0, _f.local_8, 0xbe, 0x12c, 2, 0x79, 1, 0, 0);
    LoadStringA(DAT_006f7348, 0x12c2, (int)DAT_006dace0, 0xff);
    _f.local_c = (int)DAT_006dace0;
    FUN_00405f00(0, _f.local_c, 0x118, 0x12c, 2, 0x6e, 1, 0, 0);
    FUN_00406770(0);
}
