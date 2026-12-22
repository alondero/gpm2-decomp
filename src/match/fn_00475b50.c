// MATCH: exact
// Oracle function at virtual address 0x00475b50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_00692fd4;
extern int DAT_00693014;
extern int DAT_0069c994;
extern char DAT_0069ee9e;
extern char DAT_0069f050;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern unsigned char *PTR_s_Active_Suspension_0071e6f8;
extern int _DAT_00692fd0;
extern int _DAT_00693010;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00475ec0(int param_1, int param_2, unsigned char param_3);
int FUN_00476520(int param_1);

void FUN_00475b50(void)
{
#pragma pack(push, 1)
    struct {
        char * slot7;
        char * slot6;
        char * slot3;
        char * slot2;
        char * slot5;
        char * slot4;
        char * slot1;
        char * slot0;
        int local_c;
        int iVar1;
    } _f;
#pragma pack(pop)

    DAT_006dd4f8 = 0xb;
    switch (DAT_0069c994) {
    case 0:
        FUN_0040bd30(0x14);
        LoadStringA(DAT_006f7348, 0x17f2, &DAT_006dace0, 0xff);
        _f.slot0 = &DAT_006dace0;
        FUN_004039a0(_f.slot0, 0x1e, 0x40, 6);
        DAT_006dd4f8 = 0xdc;
        LoadStringA(DAT_006f7348, 0x17f3, &DAT_006dace0, 0xff);
        _f.slot1 = &DAT_006dace0;
        _f.iVar1 = FUN_004039a0(_f.slot1, 0x1e, 0x5a, 0);
        DAT_00692fd4 = 0xf;
        DAT_00693014 = 0x13;
        break;
    case 2:
        FUN_0040bd30(0x15);
        LoadStringA(DAT_006f7348, 0x17f4, &DAT_006dace0, 0xff);
        _f.slot4 = &DAT_006dace0;
        FUN_004039a0(_f.slot4, 0x1e, 0x40, 6);
        DAT_006dd4f8 = 0xdc;
        LoadStringA(DAT_006f7348, 0x17f5, &DAT_006dace0, 0xff);
        _f.slot5 = &DAT_006dace0;
        _f.iVar1 = FUN_004039a0(_f.slot5, 0x1e, 0x5a, 0);
        DAT_00692fd4 = 0x13;
        DAT_00693014 = 0x11;
        break;
    case 1:
        FUN_0040bd30(0x16);
        LoadStringA(DAT_006f7348, 0x17f6, &DAT_006dace0, 0xff);
        _f.slot2 = &DAT_006dace0;
        FUN_004039a0(_f.slot2, 0x1e, 0x40, 6);
        DAT_006dd4f8 = 0xdc;
        LoadStringA(DAT_006f7348, 0x17f7, &DAT_006dace0, 0xff);
        _f.slot3 = &DAT_006dace0;
        _f.iVar1 = FUN_004039a0(_f.slot3, 0x1e, 0x5a, 0);
        DAT_00692fd4 = 0x11;
        DAT_00693014 = 0xf;
        break;
    }
    _DAT_00692fd0 = DAT_00692fd4 - 1;
    _DAT_00693010 = DAT_00693014 - 1;
    LoadStringA(DAT_006f7348, 0x17f8, &DAT_006dace0, 0xff);
    _f.slot6 = &DAT_006dace0;
    FUN_004039a0(_f.slot6, 0x1e, 0x6a, 0);
    LoadStringA(DAT_006f7348, 0x17f9, &DAT_006dace0, 0xff);
    _f.slot7 = &DAT_006dace0;
    FUN_004039a0(_f.slot7, 0x1e, 0x7a, 0);
    for (_f.local_c = 0; _f.local_c < *(short *)(&DAT_0069ee9e + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x18)
        ; _f.local_c = _f.local_c + 1) {
        FUN_00475ec0(_f.local_c, 0, 0);
        DAT_006dd4f8 = 100;
        FUN_004039a0((&PTR_s_Active_Suspension_0071e6f8)[_f.local_c], 0x32, _f.local_c * 0x14 + 0x82, 0);
        FUN_004091c0((unsigned char)(&DAT_0069f050)[DAT_006dc7e0 * 0xe78 + _f.local_c] / 0xb, 0x1e,
            _f.local_c * 0x14 + 0x7e, 0x10, 0x10, DAT_006f7344);
    }
    FUN_00476520(0);
}
