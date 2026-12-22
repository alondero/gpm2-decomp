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
extern unsigned int window_dc;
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
    int local_14[4];
    int i;
    int local_4;
    int local_1[2];
    int iVar1;

    i = FUN_004ee7d0(local_14, 0x10);
    if (i >= 0) {
        if ((local_14[1] & 0xffff) == 0xf1fa) {
            iVar1 = local_14[0] - 0x10;
            if ((0 < iVar1) && ((i = FUN_004ee700(local_1, iVar1)) >= 0)) {
                i = FUN_004ee820(local_1, iVar1);
                if (i >= 0) {
                    i = FUN_004edd70(local_14, local_1[0]);
                    if (DAT_005b03e8 != 0 && (DAT_005b04ac + 0 == DAT_005b08d8)) {
                        for (i = 0; (DAT_005b04a4[0] + 0x40000000 - 0x40000000) > i; i = i + 1) {
                        }
                    }
                }
                FUN_004ee750(local_1);
            }
            if (((DAT_005b04bc & 0x10) == 0x10) == 0) {
            }
            if ((DAT_005b04bc & 1) == 1) {
                WinGStretchBlt(window_dc, DAT_005b04b8, DAT_005b04c4, DAT_005b08d0 * 2, DAT_005b0a84 * 2,
                    DAT_005b03e0, 0, 0, DAT_005b08d0, DAT_005b0a84);
            }
            else {
                if ((DAT_005b04bc & 2) == 2) {
                    WinGStretchBlt(window_dc, 0, 0, 0x280, 0x1cc, DAT_005b03e0, 0, 0, DAT_005b08d0, DAT_005b0a84);
                }
                else {
                    WinGBitBlt(window_dc, DAT_005b04b8, DAT_005b04c4, DAT_005b08d0, DAT_005b0a84, DAT_005b03e0, 0, 0);
                }
            }
            local_4 = DAT_005b04ac;
            DAT_005b04ac++;
            if (local_4 == (DAT_005b08d8 + 0x40000000 - 0x40000000)) {
                FUN_004ee3d0();
            }
        }
        else {
            i = -3;
        }
    }
    return i;
}
