// MATCH: exact
// Oracle function at virtual address 0x0044b050. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_006f7380;
extern unsigned int DAT_00713cf4;

void FUN_0044b050(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  RECT uu;
  HBRUSH hh;
  HBITMAP xx;
  PALETTEENTRY kk [256];
  BITMAP nn;
  uint aa;
  undefined4 qq;
  undefined4 dd;
  undefined4 tt;
  undefined4 gg;
  undefined4 ww;
  undefined4 jj;
  undefined4 mm;
  undefined4 pp;
  
  qq = 0xff;
  dd = 0xf7;
  tt = 0xff;
  gg = 0xdd;
  ww = 0xff;
  jj = 0x7f;
  mm = 0xff;
  pp = 0xff;
  GetPaletteEntries(DAT_00713cf4,0,0x100,kk);
  aa = RGB(kk[param_6].peRed,kk[param_6].peGreen,kk[param_6].peBlue);
  SetTextColor(DAT_006f7380,aa);
  uu.left = param_1;
  uu.top = param_2;
  uu.right = param_3 + param_1;
  uu.bottom = param_4 + param_2;
  aa = RGB(kk[param_5].peRed,kk[param_5].peGreen,kk[param_5].peBlue);
  SetBkColor(DAT_006f7380,aa);
  SetBkMode(DAT_006f7380,2);
  nn.bmType = 0;
  nn.bmWidth = 8;
  nn.bmHeight = 8;
  nn.bmWidthBytes = 2;
  nn.bmPlanes = 1;
  nn.bmBitsPixel = 1;
  nn.bmBits = &qq;
  xx = CreateBitmapIndirect(&nn);
  hh = CreatePatternBrush(xx);
  FillRect(DAT_006f7380,&uu,hh);
  DeleteObject(hh);
  DeleteObject(xx);
}
