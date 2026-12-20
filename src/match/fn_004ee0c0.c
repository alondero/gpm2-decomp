// MATCH: exact
// Oracle function at virtual address 0x004ee0c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_005b03e0;
extern int DAT_005b04b8;
extern char DAT_005b04bc;
extern int DAT_005b04c4;
extern int DAT_005b08d0;
extern int DAT_005b0a84;
extern int DAT_006dacd0;
extern int DAT_00713cf4;
UINT FUN_00408740(HDC param_1,HPALETTE param_2,BOOL param_3);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
int __stdcall WinGStretchBlt(int, int, int, int, int, int, int, int, int, int);

void FUN_004ee0c0(void)

{
  if (DAT_00713cf4 != 0) {
    FUN_00408740(DAT_005b03e0,DAT_00713cf4,0);
  }
  if ((DAT_005b04bc & 1) == 1) {
    WinGStretchBlt(DAT_006dacd0,DAT_005b04b8,DAT_005b04c4,DAT_005b08d0 * 2,DAT_005b0a84 * 2,
                   DAT_005b03e0,0,0,DAT_005b08d0,DAT_005b0a84);
  }
  else {
    if ((DAT_005b04bc & 2) == 2) {
      WinGStretchBlt(DAT_006dacd0,0,0,0x280,0x1cc,DAT_005b03e0,0,0,DAT_005b08d0,DAT_005b0a84);
    }
    else {
      WinGBitBlt(DAT_006dacd0,DAT_005b04b8,DAT_005b04c4,DAT_005b08d0,DAT_005b0a84,DAT_005b03e0,0,0);
    }
  }
}
