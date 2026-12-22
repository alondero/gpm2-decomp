// MATCH: exact
// Oracle function at virtual address 0x00410640.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
extern short DAT_00716120;
int FUN_00403d00(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0040bd30(char param_1);
char * FUN_0040f7c0();
int FUN_004108b0();
int sprintf();

void FUN_00410640(void)
{
#pragma pack(push, 1)
    struct {
        int ii;
        int vv;
        int ff;
        unsigned char local_12c [12];
        unsigned int local_120;
        char local_11c [280];
    } _f;
#pragma pack(pop)

    _f.local_120 = 0;
    FUN_0040bd30(0x5a);
    DAT_006dd4f8 = 10;
    LoadStringA(DAT_006f7348, 0x241b, &DAT_006dace0, 0xff);
    _f.ff = (int)&DAT_006dace0;
    sprintf(_f.local_11c, _f.ff,
        &DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14, (int)DAT_00716120
        );
    FUN_00403d00(_f.local_11c, 0x140, 0x191, 8);
    if (FUN_004108b0((int)DAT_006dc7e0) >= 9) {
        LoadStringA(DAT_006f7348, 0x241d, &DAT_006dace0, 0xff);
        _f.vv = (int)&DAT_006dace0;
        sprintf(_f.local_11c, _f.vv,
            &DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14);
    }
    else {
        LoadStringA(DAT_006f7348, 0x241c, &DAT_006dace0, 0xff);
        _f.ii = (int)&DAT_006dace0;
        sprintf(_f.local_11c, _f.ii,
            &DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14,
            FUN_0040f7c0(10 - FUN_004108b0((int)DAT_006dc7e0), _f.local_12c));
    }
    FUN_00403d00(_f.local_11c, 0x140, 0x1b2, 8);
}
