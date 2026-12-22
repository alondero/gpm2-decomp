// MATCH: exact
// Oracle function at virtual address 0x004eded0.

#define WIN32_LEAN_AND_MEAN
#define WinGBitBlt WinGBitBlt_hidden
#define WinGStretchBlt WinGStretchBlt_hidden
#include <windows.h>
#undef WinGBitBlt
#undef WinGStretchBlt

extern unsigned int DAT_005b03e0;
extern int DAT_005b03e8;
extern int DAT_005b04a4[];
extern int DAT_005b04ac;
extern int DAT_005b04b8;
extern char DAT_005b04bc;
extern int DAT_005b04c4;
extern int DAT_005b08d0;
extern int DAT_005b08d8;
extern int DAT_005b0a84;
extern unsigned int DAT_006dacd0;
unsigned int FUN_004edd70(int param_1, int *param_2);
int FUN_004ee3d0(void);
int FUN_004ee700(int *out, int size);
int FUN_004ee750(int *param_1);
unsigned int FUN_004ee7d0(LPVOID param_1, int param_2);
int FUN_004ee820(int *param_1, unsigned int param_2);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
int __stdcall WinGStretchBlt(int, int, int, int, int, int, int, int, int, int);

int FUN_004eded0(void)
{
#pragma pack(push, 1)
    struct {
        int local_24;
        int iVar1;
        int local_20;
        int local_1c[2];
        int local_14[4];
    } _f;
#pragma pack(pop)

    _f.local_20 = FUN_004ee7d0(_f.local_14, 0x10);
    if (_f.local_20 >= 0) {
        if ((_f.local_14[1] & 0xffff) == 0xf1fa) {
            _f.iVar1 = _f.local_14[0] - 0x10;
            if ((0 < _f.iVar1) && ((_f.local_20 = FUN_004ee700(_f.local_1c, _f.iVar1)) >= 0)) {
                _f.local_20 = FUN_004ee820(_f.local_1c, _f.iVar1);
                if (_f.local_20 >= 0) {
                    _f.local_20 = FUN_004edd70(_f.local_14, _f.local_1c[0]);
                    if (DAT_005b03e8 != 0 && (DAT_005b04ac + 0 == DAT_005b08d8)) {
                        for (_f.local_20 = 0; (DAT_005b04a4[0] + 0x40000000 - 0x40000000) > _f.local_20; _f.local_20 = _f.local_20 + 1) {
                        }
                    }
                }
                FUN_004ee750(_f.local_1c);
            }
            if (((DAT_005b04bc & 0x10) == 0x10) == 0) {
            }
            if ((DAT_005b04bc & 1) == 1) {
                WinGStretchBlt(DAT_006dacd0, DAT_005b04b8, DAT_005b04c4, DAT_005b08d0 * 2, DAT_005b0a84 * 2,
                    DAT_005b03e0, 0, 0, DAT_005b08d0, DAT_005b0a84);
            }
            else {
                if ((DAT_005b04bc & 2) == 2) {
                    WinGStretchBlt(DAT_006dacd0, 0, 0, 0x280, 0x1cc, DAT_005b03e0, 0, 0, DAT_005b08d0, DAT_005b0a84);
                }
                else {
                    WinGBitBlt(DAT_006dacd0, DAT_005b04b8, DAT_005b04c4, DAT_005b08d0, DAT_005b0a84, DAT_005b03e0, 0, 0);
                }
            }
            _f.local_24 = DAT_005b04ac;
            DAT_005b04ac++;
            if (_f.local_24 == (DAT_005b08d8 + 0x40000000 - 0x40000000)) {
                FUN_004ee3d0();
            }
        }
        else {
            _f.local_20 = -3;
        }
    }
    return _f.local_20;
}
