// MATCH: exact
// Oracle function at virtual address 0x004f05b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_004f05b0(int param_1, unsigned int param_2, unsigned int param_3)
{
#pragma pack(push, 1)
    struct {
        char * pcache5;
        char * pcache4;
        char * pcache3;
        char * pcache2;
        char * pcache1;
        char * pcache0;
        unsigned int uVar1;
        char local_d4 [200];
        unsigned int local_c;
        int local_8;
    } _f;
#pragma pack(pop)

    _f.local_c = 0x1e;
    _f.local_8 = 0x148;
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x22e4, &DAT_006dace0, 0xff);
    _f.pcache0 = &DAT_006dace0;
    FUN_004039a0(_f.pcache0, _f.local_c, _f.local_8, 0);
    DAT_006dd4f8 = 0xdc;
    if (param_1 != -1) {
        _f.local_8 = _f.local_8 + 0x10;
        LoadStringA(DAT_006f7348, 0x22e6, &DAT_006dace0, 0xff);
        _f.pcache1 = &DAT_006dace0;
        _f.uVar1 = FUN_004039a0(_f.pcache1, _f.local_c, _f.local_8, 0);
        DAT_006dd4f8 = 0xb;
        FUN_004039a0(param_2, _f.uVar1, _f.local_8, 0);
        DAT_006dd4f8 = 0xdc;
        _f.local_8 = _f.local_8 + 0x10;
        LoadStringA(DAT_006f7348, 0x22e7, &DAT_006dace0, 0xff);
        _f.pcache2 = &DAT_006dace0;
        _f.uVar1 = FUN_004039a0(_f.pcache2, _f.local_c, _f.local_8, 0);
        DAT_006dd4f8 = 0xb;
        LoadStringA(DAT_006f7348, 0x22e8, &DAT_006dace0, 0xff);
        _f.pcache3 = &DAT_006dace0;
        sprintf(_f.local_d4, _f.pcache3, param_3);
        FUN_004039a0(_f.local_d4, _f.uVar1, _f.local_8, 0);
    }
    else {
        _f.local_8 = _f.local_8 + 0x10;
        LoadStringA(DAT_006f7348, 0x22e6, &DAT_006dace0, 0xff);
        _f.pcache4 = &DAT_006dace0;
        _f.uVar1 = FUN_004039a0(_f.pcache4, _f.local_c, _f.local_8, 0);
        DAT_006dd4f8 = 0xb;
        LoadStringA(DAT_006f7348, 0x22e9, &DAT_006dace0, 0xff);
        _f.pcache5 = &DAT_006dace0;
        FUN_004039a0(_f.pcache5, _f.uVar1, _f.local_8, 0);
    }
}
