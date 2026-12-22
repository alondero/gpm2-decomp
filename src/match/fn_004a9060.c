// MATCH: exact
// Oracle function at virtual address 0x004a9060.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#pragma pack(push, 1)
typedef struct { unsigned char b[26]; } _copy_26;
#pragma pack(pop)
extern int DAT_00638ba8;
extern char DAT_0067db30;
extern char DAT_006b1ca8;
extern char DAT_006b1caa;
extern short DAT_006b1cac;
extern short DAT_006b1cb2;
extern short DAT_006b1fac;
unsigned int * FUN_004aad90(unsigned int *param_1);
unsigned int FUN_004c32f0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
int FUN_0051ef20(int car);

void FUN_004a9060(void)
{
#pragma pack(push, 1)
    struct {
        unsigned char local_48 [28];
        int local_2c;
        unsigned int local_28 [2];
        short local_20;
        short local_1e;
        short local_1c;
        unsigned char _pad1[14];
        unsigned int local_c;
        int local_8;
    } _f;
#pragma pack(pop)

    _f.local_2c = 0;
    _f.local_c = 0;
    if (DAT_006b1fac != 0) {
        *(_copy_26 *)(_f.local_28) = *(_copy_26 *)((unsigned int *)FUN_004aad90(_f.local_48));
    }
    for (_f.local_2c = 0; _f.local_2c < 0x1a; _f.local_2c = _f.local_2c + 1) {
        for (_f.local_8 = 0; _f.local_8 < 0x27; _f.local_8 = _f.local_8 + 1) {
            *(unsigned int *)(&DAT_0067db30 + _f.local_8 * 4) = 0;
        }
    }
    for (_f.local_2c = 0; _f.local_2c < 0x1a; _f.local_2c = _f.local_2c + 1) {
        for (_f.local_8 = 0; _f.local_8 < 0x27; _f.local_8 = _f.local_8 + 1) {
            if (((*(short *)(_f.local_8 * 0x606 + 0x502 + DAT_00638ba8) == _f.local_2c) &&
                (*(int *)(&DAT_0067db30 + _f.local_8 * 4) == 0)) &&
                (*(unsigned char *)(_f.local_8 * 0x606 + 0x514 + DAT_00638ba8) < 8)) {
                *(unsigned int *)(&DAT_0067db30 + _f.local_8 * 4) = 1;
                break;
            }
        }
        if (_f.local_8 >= 39) {
            for (_f.local_8 = 0; _f.local_8 < 0x27; _f.local_8 = _f.local_8 + 1) {
                if (((*(int *)(&DAT_0067db30 + _f.local_8 * 4) == 0) &&
                    FUN_0051ef20(_f.local_8) != 0) &&
                    (*(unsigned char *)(_f.local_8 * 0x606 + 0x514 + DAT_00638ba8) < 8)) {
                    *(unsigned int *)(&DAT_0067db30 + _f.local_8 * 4) = 1;
                    break;
                }
            }
        }
        if (_f.local_8 < 0x27) {
            if (*(short *)(_f.local_8 * 0x606 + 0x4fc + DAT_00638ba8) != 9999) {
                if (FUN_004c32f0(0, (int)*(short *)(&DAT_006b1ca8 + _f.local_2c * 0x1a),
                    (int)*(short *)(&DAT_006b1caa + _f.local_2c * 0x1a),
                    (int)(short)(&DAT_006b1cac)[_f.local_2c * 0xd], 0, (int)_f.local_20,
                    (int)_f.local_1e, (int)_f.local_1c) != 0) {
                    (&DAT_006b1cb2)[_f.local_2c * 0xd] = 2;
                }
                else {
                    (&DAT_006b1cb2)[_f.local_2c * 0xd] = 1;
                }
            }
            else {
                (&DAT_006b1cb2)[_f.local_2c * 0xd] = 0;
            }
        }
    }
}
