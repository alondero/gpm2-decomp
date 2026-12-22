// MATCH: exact
// Oracle function at virtual address 0x004799b0.

extern char DAT_0069eb33[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_006f7350;
extern char DAT_00715080;
extern char DAT_007184e8[];
extern char DAT_007184f8[];
extern char DAT_0071850c[];
extern int FUN_004039a0();
extern int FUN_004091c0();
extern int FUN_0040bd30();
extern int FUN_0040d500();
extern int FUN_00411d80();
extern int FUN_004126e0();
extern int FUN_00412760();
extern int FUN_00427b70();
extern int FUN_00479d40();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004799b0(void)
{
#pragma pack(push, 1)
    struct {
        int local_44;
        int local_40;
        int local_3c;
        int local_38;
        int local_34;
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        char local_20[32];
    } _f;
#pragma pack(pop)

    _f.local_2c = 0;
    _f.local_28 = 0x154;
    _f.local_24 = 0xfa;
    FUN_00411d80((int)DAT_007184e8, 0x34);
    FUN_0040d500();
    sprintf((int)_f.local_20, (int)DAT_007184f8, *(unsigned char *)(DAT_0069eb33 + DAT_006dc7e0 * 0xe78));
    FUN_00411d80((int)_f.local_20, 0x34);
    sprintf((int)_f.local_20, (int)DAT_0071850c, *(unsigned char *)(DAT_0069eb33 + DAT_006dc7e0 * 0xe78));
    FUN_00411d80((int)_f.local_20, 0x74);
    FUN_00479d40(DAT_006dc7e0, 0, 1);
    FUN_004126e0();
    DAT_00715080 = 0xf;
    goto LAB_00479a92;
    FUN_00412760();
LAB_00479a92:
    ;
    FUN_0040bd30(0xf);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x1874, (int)DAT_006dace0, 0xff);
    _f.local_30 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_30, 0xeb, 0x13a, 0);
    FUN_004091c0(0x5f, _f.local_24, _f.local_28, 0x14, 0x14, DAT_006f7350);
    FUN_00427b70(_f.local_24 + 4, _f.local_28 + 4, 0xc, 0xc, 0xe2);
    FUN_004091c0(0x61, _f.local_24, _f.local_28 + 0x14, 0x14, 0x14, DAT_006f7350);
    FUN_00427b70(_f.local_24 + 4, _f.local_28 + 0x18, 0xc, 0xc, 0x64);
    FUN_004091c0(0x83, _f.local_24, _f.local_28 + 0x28, 0x14, 0x14, DAT_006f7350);
    FUN_00427b70(_f.local_24 + 4, _f.local_28 + 0x2c, 0xc, 0xc, 0xea);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x226c, (int)DAT_006dace0, 0xff);
    _f.local_34 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_34, _f.local_24 + 0x18, _f.local_28, 0);
    LoadStringA(DAT_006f7348, 0x226d, (int)DAT_006dace0, 0xff);
    _f.local_38 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_38, _f.local_24 + 0x18, _f.local_28 + 0x16, 0);
    LoadStringA(DAT_006f7348, 0x226e, (int)DAT_006dace0, 0xff);
    _f.local_3c = (int)DAT_006dace0;
    FUN_004039a0(_f.local_3c, _f.local_24 + 0x18, _f.local_28 + 0x2c, 0);
    FUN_004091c0(0x77, 0x162, _f.local_28, 0x14, 0x14, DAT_006f7350);
    FUN_00427b70(0x166, _f.local_28 + 4, 0xc, 0xc, 0xdf);
    FUN_004091c0(0x6b, 0x162, _f.local_28 + 0x14, 0x14, 0x14, DAT_006f7350);
    FUN_00427b70(0x166, _f.local_28 + 0x18, 0xc, 0xc, 0x27);
    LoadStringA(DAT_006f7348, 0x226f, (int)DAT_006dace0, 0xff);
    _f.local_40 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_40, 0x17a, _f.local_28, 0);
    LoadStringA(DAT_006f7348, 0x2270, (int)DAT_006dace0, 0xff);
    _f.local_44 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_44, 0x17a, _f.local_28 + 0x14, 0);
}
