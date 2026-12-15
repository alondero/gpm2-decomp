// MATCH: exact
// Oracle function at virtual address 0x004127b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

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
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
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

extern unsigned int DAT_006dacd0;
extern unsigned int DAT_006dd4f4;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_00713cf4;
UINT FUN_00408740(HDC param_1,HPALETTE param_2,BOOL param_3);
int FUN_0044d670(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0044dae0(int param_1,int param_2);

void FUN_004127b0(int param_1)

{
  byte ww [1024];
  uint gg;
  int jj;
  HDC mm;
  undefined4 pp;
  
  pp = DAT_006dd4f4;
  for (gg = 0; gg < 0x100; gg = gg + 1) {
    ww[gg * 4 + 2] = 0;
    ww[gg * 4 + 1] = 0;
    ww[gg * 4] = 0;
    ww[gg * 4 + 3] = 0;
  }
  mm = GetDC(DAT_006e932c);
  for (gg = 0; gg < 0x3c; gg = gg + 1) {
    if (DAT_00713cf4 != (HGDIOBJ)0x0) {
      DeleteObject(DAT_00713cf4);
    }
    DAT_00713cf4 = (HGDIOBJ)FUN_0044dae0(ww,0x100);
    FUN_00408740(DAT_006dacd0,DAT_00713cf4,0);
    for (jj = 0; jj < 0x100; jj = jj + 1) {
      ww[jj * 4 + 2] = ww[jj * 4 + 2] + 5;
      if (*(byte *)(param_1 + 2 + jj * 4) < ww[jj * 4 + 2]) {
        ww[jj * 4 + 2] = *(byte *)(param_1 + 2 + jj * 4);
      }
      ww[jj * 4] = ww[jj * 4] + 5;
      if (*(byte *)(param_1 + jj * 4) < ww[jj * 4]) {
        ww[jj * 4] = *(byte *)(param_1 + jj * 4);
      }
      ww[jj * 4 + 1] = ww[jj * 4 + 1] + 5;
      if (*(byte *)(param_1 + 1 + jj * 4) < ww[jj * 4 + 1]) {
        ww[jj * 4 + 1] = *(byte *)(param_1 + 1 + jj * 4);
      }
      ww[jj * 4 + 3] = 0;
    }
  }
  ReleaseDC(DAT_006e932c,mm);
  FUN_0044d670(0,0,0x280,0x1cc);
}
