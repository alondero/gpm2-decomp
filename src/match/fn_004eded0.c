// MATCH: partial (masked 86.9%, 21 differ)
// Oracle function at virtual address 0x004eded0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define WinGBitBlt WinGBitBlt_hidden
#define WinGStretchBlt WinGStretchBlt_hidden
#include <windows.h>
#undef WinGBitBlt
#undef WinGStretchBlt

typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined3;
typedef unsigned int undefined4;
typedef unsigned char byte;
typedef unsigned int uint3;
typedef int int3;
typedef double undefined8;
typedef double longlong;
typedef double ulonglong;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef double float10;
typedef char bool;
typedef int code();
#define true 1
#define false 0
#define CONCAT11(a, b) ((unsigned short)(((unsigned int)(unsigned char)(a) << 8) | (unsigned char)(b)))
#define CONCAT12(a, b) (((unsigned int)(unsigned char)(a) << 16) | (unsigned short)(b))
#define CONCAT13(a, b) (((unsigned int)(unsigned char)(a) << 24) | ((unsigned int)(b) & 0xffffff))
#define CONCAT21(a, b) (((unsigned int)(unsigned short)(a) << 8) | (unsigned char)(b))
#define CONCAT22(a, b) (((unsigned int)(unsigned short)(a) << 16) | (unsigned short)(b))
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
#define ZEXT14(x) ((unsigned int)(unsigned char)(x))
#define ZEXT24(x) ((unsigned int)(unsigned short)(x))
#define ZEXT12(x) ((unsigned short)(unsigned char)(x))
#define SEXT14(x) ((int)(char)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned int DAT_005b03e0;
extern int DAT_005b03e8;
extern int DAT_005b04a4;
extern int DAT_005b04ac;
extern int DAT_005b04b8;
extern char DAT_005b04bc;
extern int DAT_005b04c4;
extern int DAT_005b08d0;
extern int DAT_005b08d8;
extern int DAT_005b0a84;
extern unsigned int DAT_006dacd0;
undefined4 FUN_004edd70(int param_1,int *param_2);
int FUN_004ee3d0(void);
int FUN_004ee700(int *out,int size);
int FUN_004ee750(int *param_1);
undefined4 FUN_004ee7d0(LPVOID param_1,int param_2);
int FUN_004ee820(int *param_1,uint param_2);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
int __stdcall WinGStretchBlt(int, int, int, int, int, int, int, int, int, int);

int FUN_004eded0(void)

{
  int iVar1;
  int local_20;
  undefined4 local_1c [2];
  int local_14;
  uint local_10;
  
  local_20 = FUN_004ee7d0(&local_14,0x10);
  if (local_20 >= 0) {
    if ((local_10 & 0xffff) == 0xf1fa) {
      iVar1 = local_14 + -0x10;
      if ((0 < iVar1) && ((local_20 = FUN_004ee700(local_1c,iVar1), -1 + 0) < local_20)) {
        local_20 = FUN_004ee820(local_1c,iVar1);
        if ((-1 < local_20) &&
           ((local_20 = FUN_004edd70(&local_14,local_1c[0]), DAT_005b03e8 != 0 &&
            (DAT_005b04ac + 0 == DAT_005b08d8)))) {
          for (local_20 = 0; local_20 < DAT_005b04a4; local_20 = local_20 + 1) {
          }
        }
        FUN_004ee750(local_1c);
      }
      if ((DAT_005b04bc & 1) == 0) {
        if ((DAT_005b04bc & 2) == 0) {
          WinGBitBlt(DAT_006dacd0,DAT_005b04b8,DAT_005b04c4,DAT_005b08d0,DAT_005b0a84,DAT_005b03e0,0
                     ,0);
        }
        else {
          WinGStretchBlt(DAT_006dacd0,0,0,0x280,0x1cc,DAT_005b03e0,0,0,DAT_005b08d0,DAT_005b0a84);
        }
      }
      else {
        WinGStretchBlt(DAT_006dacd0,DAT_005b04b8,DAT_005b04c4,DAT_005b08d0 * 2,DAT_005b0a84 * 2,
                       DAT_005b03e0,0,0,DAT_005b08d0,DAT_005b0a84);
      }
      iVar1 = DAT_005b04ac;
      DAT_005b04ac = DAT_005b04ac + 1;
      if (DAT_005b08d8 == iVar1) {
        FUN_004ee3d0();
      }
    }
    else {
      local_20 = -3;
    }
  }
  return local_20;
}
