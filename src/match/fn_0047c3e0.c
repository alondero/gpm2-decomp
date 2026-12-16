// MATCH: exact
// Oracle function at virtual address 0x0047c3e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

void FUN_0047c3e0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
                 int param_7,int param_8,int param_9)

{
  struct frame {
    HBRUSH brush_second;
    HBRUSH brush_first;
    PALETTEENTRY local_430 [256];
    HGDIOBJ local_30;
    int local_2c;
    int coord [8];
    int local_8;
  } f;
  
  f.local_8 = param_3 + param_1;
  f.local_2c = param_2;
  GetPaletteEntries(DAT_00713cf4,0,0x100,f.local_430);
  f.brush_first = CreateSolidBrush(RGB(f.local_430[param_7].peRed,f.local_430[param_7].peGreen,f.local_430[param_7].peBlue));
  f.local_30 = SelectObject(DAT_006f7380,f.brush_first);
  SelectObject(DAT_006f7380,GetStockObject(7));
  param_2 = param_2 + param_4;
  param_4 = -param_4;
  f.coord[0] = param_1;
  f.coord[1] = param_2;
  f.coord[2] = param_5 + param_1;
  f.coord[3] = param_2 - param_6;
  f.coord[4] = param_5 + param_3 + param_1;
  f.coord[5] = param_2 - param_6;
  f.coord[6] = param_3 + param_1;
  f.coord[7] = param_2;
  Polygon(DAT_006f7380,(POINT *)f.coord,4);
  f.brush_second = CreateSolidBrush(RGB(f.local_430[param_9].peRed,f.local_430[param_9].peGreen,f.local_430[param_9].peBlue));
  DeleteObject(SelectObject(DAT_006f7380,f.brush_second));
  f.coord[0] = param_3 + param_1;
  f.coord[1] = f.local_2c;
  f.coord[2] = param_5 + param_3 + param_1;
  f.coord[3] = f.local_2c - param_6;
  Polygon(DAT_006f7380,(POINT *)f.coord,4);
  if (param_4 == 0) {
  }
  else {
    f.brush_first = CreateSolidBrush(RGB(f.local_430[param_8].peRed,f.local_430[param_8].peGreen,f.local_430[param_8].peBlue));
    DeleteObject(SelectObject(DAT_006f7380,f.brush_first));
    f.coord[2] = param_1;
    f.coord[3] = f.local_2c;
    f.coord[4] = param_1;
    f.coord[5] = param_2;
    Polygon(DAT_006f7380,(POINT *)f.coord,4);
    DeleteObject(SelectObject(DAT_006f7380,f.local_30));
  }
}
