// MATCH: partial (masked 92.6%, 16 differ)
// Oracle function at virtual address 0x004f60b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0058abc8;
extern unsigned char DAT_0058abcc;
extern unsigned int DAT_006f7380;
extern unsigned int DAT_00713cf4;
extern unsigned int DAT_0071b33c;
UINT FUN_00408740(HDC param_1,HPALETTE param_2,BOOL param_3);
int FUN_004f86d0(int param_1);
int FUN_004f8830(void);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
int __stdcall WinGStretchBlt(int, int, int, int, int, int, int, int, int, int);

void FUN_004f60b0(int param_1,int param_2,int param_3,int param_4,int param_5,byte param_6)

{
  struct {
    int local_30;
    RECT local_2c;
    uint local_1c;
    HDC local_18;
    RECT rc;
  } s;
  
  s.local_30 = 0;
  s.local_1c = 1;
  if (((0 <= param_1) && (*(int *)((int)&DAT_0058abcc + param_1 * 0x555a) != 0)) &&
     (*(int *)(&DAT_0058abc8 + param_1 * 0x555a) != 0)) {
    if (param_1 + 0 == DAT_0071b33c) {
      s.local_1c = 0;
    }
    if (s.local_1c != 0) {
      FUN_004f86d0(param_1);
    }
    GetClientRect(*(HWND *)((int)&DAT_0058abcc + param_1 * 0x555a),&s.local_2c);
    s.rc = s.local_2c;
    s.local_18 = GetDC(*(HWND *)((int)&DAT_0058abcc + param_1 * 0x555a));
    if ((param_6 & 4) == 4) {
    }
    else {
      if (s.local_2c.left >= param_2 + 0) {
        s.local_2c.left = param_2;
      }
      if (s.local_2c.top >= param_3 + 0) {
        s.local_2c.top = param_3;
      }
      s.local_2c.right = s.local_2c.right - s.local_2c.left;
      s.local_2c.bottom = s.local_2c.bottom - s.local_2c.top;
      if (s.local_2c.right >= param_4 + 0) {
        s.local_2c.right = param_4;
      }
      if (s.local_2c.bottom >= param_5 + 0) {
        s.local_2c.bottom = param_5;
      }
    }
    if ((param_6 & 1) == 1) {
      s.local_30 = 0x1cc;
    }
    if (0x5af < s.local_2c.bottom + s.local_30) {
      s.local_2c.bottom = 0x5af - s.local_30;
    }
    FUN_00408740(s.local_18,DAT_00713cf4,0);
    if ((param_6 & 2) == 2) {
      WinGStretchBlt(s.local_18,s.local_2c.left,s.local_2c.top,s.local_2c.right,s.local_2c.bottom,DAT_006f7380
                     ,param_2,param_3,param_4,param_5);
    }
    else {
      WinGBitBlt(s.local_18,s.local_2c.left,s.local_2c.top,s.local_2c.right,s.local_2c.bottom,DAT_006f7380,
                 param_2,s.local_30 + param_3);
    }
    ReleaseDC(*(HWND *)((int)&DAT_0058abcc + param_1 * 0x555a),s.local_18);
    if (s.local_1c != 0) {
      FUN_004f8830();
    }
  }
}
